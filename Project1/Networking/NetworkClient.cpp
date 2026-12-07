#include "NetworkClient.h"
#include <iostream>
#include <cstdint>  
#include <ws2tcpip.h>

// added for download delay
#include <thread>
#include <chrono>
#include <algorithm>

#include "../../Common/NetworkProtocol.h"
#include "../../Common/NetworkSceneSerializer.h"

using namespace std;

namespace
{
    bool SendAll(SOCKET socket, const char* data, int length)
    {
        int totalSent = 0;

        while (totalSent < length)
        {
            int bytesSent = send(
                socket,
                data + totalSent,
                length - totalSent,
                0
            );

            if (bytesSent == SOCKET_ERROR || bytesSent == 0)
            {
                return false;
            }

            totalSent += bytesSent;
        }

        return true;
    }

    bool ReceiveAll(SOCKET socket, char* data, int length, const std::function<void(int, int)>& onProgress = {})
    {
        int totalReceived = 0;

        while (totalReceived < length)
        {
            // added for download delay
            int chunkSize = (std::min)(100000, length - totalReceived);

            int bytesReceived = recv(
                socket,
                data + totalReceived,
                /*length - totalReceived */chunkSize,
                0
            );

            if (bytesReceived == SOCKET_ERROR || bytesReceived == 0)
            {
                return false;
            }

            totalReceived += bytesReceived;


            if (onProgress)
            {
                onProgress(totalReceived, length);

                // added for download delay
                //if (totalReceived < length)
                //{
                //    std::this_thread::sleep_for(
                //        std::chrono::milliseconds(30)
                //    );
                //}
            }

       
            std::this_thread::sleep_for(
                std::chrono::milliseconds(10)
            );
        }

        return true;
    }

}


bool NetworkClient::Initialize()
{
    WSADATA wsaData;

    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);

    if (result != 0)
    {
        cout << "Client Winsock initialization failed!\n";
        return false;
    }

    // Only mark Winsock initialized after success
    winsockInitialized = true;

    cout << "Client Winsock initialized successfully!\n";

    return true;
}



bool NetworkClient::ConnectToServer(
    const std::string& ipAddress,
    unsigned short port)
{
    // Create client socket
    clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (clientSocket == INVALID_SOCKET)
    {
        cout << "Client socket creation failed!\n";
        return false;
    }

    // Configure server address
    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(port);

    // Convert IP address
    int result = inet_pton(
        AF_INET,
        ipAddress.c_str(),
        &serverAddress.sin_addr
    );

    // Check IP conversion
    if (result != 1)
    {
        cout << "Invalid IP address!\n";
        cout << "Closing program...\n";
        closesocket(clientSocket);
        clientSocket = INVALID_SOCKET;
        return false;
    }

    // Connect to the server
    result = connect(
        clientSocket,
        (sockaddr*)&serverAddress,
        sizeof(serverAddress)
    );

    // Check connection
    if (result == SOCKET_ERROR)
    {
        cout << "Connection failed! Error: "
            << WSAGetLastError() << endl;

        cout << "Closing program...\n";
        closesocket(clientSocket);
        clientSocket = INVALID_SOCKET;
        return false;
    }

    cout << "Connected to server successfully!\n";

    return true;
}


bool NetworkClient::SendMessage(
    MessageType type,
    const std::string& message)
{
    // Check maximum message size
    if (message.size() > MAX_MESSAGE_SIZE)
    {
        cout << "Message is too large!\n";
        return false;
    }

    // Convert message type to network byte order
    uint32_t networkType = htonl(
        static_cast<uint32_t>(type)
    );

    // Send the message type
    if (!SendAll(
        clientSocket,
        reinterpret_cast<const char*>(&networkType),
        sizeof(networkType)))
    {
        cout << "Failed to send message type!\n";
        return false;
    }

    // Calculate payload size
    uint32_t payloadSize = static_cast<uint32_t>(message.size());

    // Convert payload size to network byte order
    uint32_t networkSize = htonl(payloadSize);

    // Send payload size
    if (!SendAll(
        clientSocket,
        reinterpret_cast<const char*>(&networkSize),
        sizeof(networkSize)))
    {
        cout << "Failed to send message header!\n";
        return false;
    }

    // Send actual message
    if (payloadSize > 0 &&
        !SendAll(
            clientSocket,
            message.data(),
            static_cast<int>(payloadSize)))
    {
        cout << "Failed to send message payload!\n";
        return false;
    }

    cout << "Message sent successfully!\n";

    return true;
}



bool NetworkClient::ReceiveMessage(
    MessageType& type,
    std::string& message)
{
    // Receive the 4-byte message type
    uint32_t networkType = 0;

    if (!ReceiveAll(
        clientSocket,
        reinterpret_cast<char*>(&networkType),
        static_cast<int>(sizeof(networkType))))
    {
        cout << "Failed to receive message type!\n";
        return false;
    }

    // Convert message type to host byte order
    uint32_t typeValue = ntohl(networkType);

    // Validate message type
    switch (typeValue)
    {
    case static_cast<uint32_t>(MessageType::REQUEST_SCENE):
    case static_cast<uint32_t>(MessageType::SCENE_INFO):
    case static_cast<uint32_t>(MessageType::MODEL_DATA):
    case static_cast<uint32_t>(MessageType::SCENE_COMPLETE):
    case static_cast<uint32_t>(MessageType::ERROR_MESSAGE):
        break;

    default:
        cout << "Unknown message type!\n";
        return false;
    }

    type = static_cast<MessageType>(typeValue);

    // Receive the 4-byte payload size
    uint32_t networkSize = 0;

    if (!ReceiveAll(
        clientSocket,
        reinterpret_cast<char*>(&networkSize),
        static_cast<int>(sizeof(networkSize))))
    {
        cout << "Failed to receive message size!\n";
        return false;
    }

    // Convert payload size to host byte order
    uint32_t payloadSize = ntohl(networkSize);

    // Check maximum message size
    if (payloadSize > MAX_MESSAGE_SIZE)
    {
        cout << "Received message is too large!\n";
        return false;
    }

    // Allocate space for incoming message
    message.resize(payloadSize);

    // Check if payload is empty
    if (payloadSize == 0)
    {
        cout << "Received an empty message.\n";
        return true;
    }

    // Receive the entire payload
    if (!ReceiveAll(
        clientSocket,
        message.data(),
        static_cast<int>(payloadSize)))
    {
        cout << "Failed to receive message payload!\n";
        message.clear();
        return false;
    }

    cout << "Message received successfully!\n";

    return true;
}


bool NetworkClient::ReceiveSceneData(std::vector<NetworkSceneData>& scenes,
    std::function<void(uint32_t, uint32_t)> onProgress)
{
    // Receive message type
    uint32_t networkType = 0;

    if (!ReceiveAll(
        clientSocket,
        reinterpret_cast<char*>(&networkType),
        sizeof(networkType)))
    {
        cout << "Failed to receive scene message type!\n";
        return false;
    }

    uint32_t typeValue = ntohl(networkType);

    // Validate response type
    if (typeValue != static_cast<uint32_t>(MessageType::SCENE_INFO))
    {
        cout << "Expected SCENE_INFO response!\n";
        return false;
    }

    // Receive payload size
    uint32_t networkSize = 0;

    if (!ReceiveAll(
        clientSocket,
        reinterpret_cast<char*>(&networkSize),
        sizeof(networkSize)))
    {
        cout << "Failed to receive scene data size!\n";
        return false;
    }

    uint32_t payloadSize = ntohl(networkSize);

    // Validate payload size
    if (payloadSize == 0 || payloadSize > MAX_MESSAGE_SIZE)
    {
        cout << "Invalid scene data size!\n";
        return false;
    }

    cout << "Expected scene data size: "
        << payloadSize << " bytes\n";

    // Receive serialized scene data
    std::vector<char> serializedData(payloadSize);

    //if (!ReceiveAll(
    //    clientSocket,
    //    serializedData.data(),
    //    static_cast<int>(payloadSize)))
    //{
    //    cout << "Failed to receive serialized scene data!\n";
    //    return false;
    //}

    if (!ReceiveAll(
        clientSocket,
        serializedData.data(),
        static_cast<int>(payloadSize),
        [&](int received, int total)
        {
            if (onProgress) {
                onProgress(static_cast<uint32_t>(received),
                           static_cast<uint32_t>(total)
                );
            }
            float progress = (static_cast<float>(received) / total) * 100.0f;

            cout << "\rReceiving scene data: "
                << static_cast<int>(progress) << "%"
                << " (" << received << " / " << total << " bytes)"
                << std::flush;
        }))
    {
        cout << "Failed to receive serialized scene data!\n";
        return false;
    }

    cout << "Serialized scene data received!\n";

    // Convert received bytes back into scene data
    if (!NetworkSceneSerializer::Deserialize(
        serializedData,
        scenes))
    {
        cout << "Failed to deserialize scene data!\n";
        return false;
    }

    cout << "Scene data deserialized successfully!\n";
    cout << "Scene ID: " << scenes[0].sceneID << "\n";
    cout << "Number of scenes received: " << scenes.size() << "\n";

    return true;
}

bool NetworkClient::ReceiveModelObjectData(std::vector<NetworkModelObjectData>& models, std::function<void(uint32_t, uint32_t)> onProgress)
{
    // Receive message type
    uint32_t networkType = 0;

    if (!ReceiveAll(
        clientSocket,
        reinterpret_cast<char*>(&networkType),
        sizeof(networkType)))
    {
        cout << "Failed to receive scene message type!\n";
        return false;
    }

    uint32_t typeValue = ntohl(networkType);

    // Validate response type
    if (typeValue != static_cast<uint32_t>(MessageType::MODEL_OBJECT_DATA))
    {
        cout << "Expected MODEL_OBJECT_DATA response!\n";
        return false;
    }

    // Receive payload size
    uint32_t networkSize = 0;

    if (!ReceiveAll(
        clientSocket,
        reinterpret_cast<char*>(&networkSize),
        sizeof(networkSize)))
    {
        cout << "Failed to receive model object data size!\n";
        return false;
    }

    uint32_t payloadSize = ntohl(networkSize);

    // Validate payload size
    if (payloadSize == 0 || payloadSize > MAX_MESSAGE_SIZE)
    {
        cout << "Invalid model object data size!\n";
        return false;
    }

    cout << "Expected model object data size: "
        << payloadSize << " bytes\n";

    // Receive serialized scene data
    std::vector<char> serializedData(payloadSize);

    //if (!ReceiveAll(
    //    clientSocket,
    //    serializedData.data(),
    //    static_cast<int>(payloadSize)))
    //{
    //    cout << "Failed to receive serialized scene data!\n";
    //    return false;
    //}

    if (!ReceiveAll(
        clientSocket,
        serializedData.data(),
        static_cast<int>(payloadSize),
        [&](int received, int total)
        {
            if (onProgress) {
                onProgress(static_cast<uint32_t>(received),
                    static_cast<uint32_t>(total)
                );
            }
            float progress = (static_cast<float>(received) / total) * 100.0f;

            cout << "\rReceiving model object data: "
                << static_cast<int>(progress) << "%"
                << " (" << received << " / " << total << " bytes)"
                << std::flush;
        }))
    {
        cout << "Failed to receive serialized model object data!\n";
        return false;
    }

    cout << "Serialized model object data received!\n";

    // Convert received bytes back into scene data
    if (!NetworkSceneSerializer::DeserializeModels(
        serializedData,
        models))
    {
        cout << "Failed to deserialize scene data!\n";
        return false;
    }

    cout << "Scene data deserialized successfully!\n";
    cout << "Number of scenes received: " << models.size() << "\n";

    return true;
}


void NetworkClient::Shutdown()
{
    // Close client socket
    if (clientSocket != INVALID_SOCKET)
    {
        closesocket(clientSocket);
        clientSocket = INVALID_SOCKET;
    }

    // Clean up Winsock
    if (winsockInitialized)
    {
        WSACleanup();
        winsockInitialized = false;
    }

    cout << "Client shutdown successfully!\n";
}
