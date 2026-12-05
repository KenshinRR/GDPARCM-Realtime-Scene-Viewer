
#include "Server.h"
#include <iostream>
#include <string>
#include <cstdint>
#include <ws2tcpip.h>
#include "../Common/NetworkSceneSerializer.h"
#include "../Common/NetworkProtocol.h"

#include "SceneInitializer.h"
#include "ModelLoader.h"

#include <fstream>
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
                return false;

            totalSent += bytesSent;
        }

        return true;
    }

    bool ReceiveAll(SOCKET socket, char* data, int length)
    {
        int totalReceived = 0;

        while (totalReceived < length)
        {
            int bytesReceived = recv(
                socket,
                data + totalReceived,
                length - totalReceived,
                0
            );

            if (bytesReceived == SOCKET_ERROR || bytesReceived == 0)
                return false;

            totalReceived += bytesReceived;
        }

        return true;
    }
}



bool Server::Initialize()
{
    WSADATA wsaData;

    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);

    if (result != 0)
    {
        cout << "Startup failed\n";
        return false;
    }

    // Only mark Winsock initialized after success
    winsockInitialized = true;

    cout << "Winsock initialized successfully!\n";
    return true;
}




bool Server::Start()
{
    // Create the server socket
    serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    // Check if socket creation failed
    if (serverSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed!\n";
        return false;
    }

    cout << "Server socket created successfully!\n";




    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;


    // Bind the socket to the configured address
    int result = bind(
        serverSocket,
        (sockaddr*)&serverAddress,
        sizeof(serverAddress)
    );

    // Check if binding failed
    if (result == SOCKET_ERROR)
    {
        cout << "Binding failed!\n";
        return false;
    }

    cout << "Server successfully bound to port 8080!\n";

    // Load the models

    // Initialize test scene data
    scenes.clear();

    // Initialize all scenes
    cout << "Initializing the scenes!\n";

    sceneInitializer.RunInialization();

    // Copy the initialized network scene data
    scenes = sceneInitializer.networkSceneDatas;

    // models = ModelLoader::getInstance().getModels();

    cout << "Scene metadata initialized!\n";
    cout << "Number of scenes: " << scenes.size() << "\n";


    // Start listening for incoming connections
    result = listen(serverSocket, SOMAXCONN);

    if (result == SOCKET_ERROR)
    {
        cout << "Listening failed!\n";
        return false;
    }

    cout << "Server is now listening for clients!\n";



    return true;

}




bool Server::AcceptClient()
{
    // Display waiting message
    cout << "Waiting for client connection...\n";

    // Accept the incoming connection
    clientSocket = accept(serverSocket, nullptr, nullptr);

    // Check if accepting the client failed
    if (clientSocket == INVALID_SOCKET)
    {
        cout << "Client connection failed!\n";
        return false;
    }

    // Display successful connection message
    cout << "Client connected successfully!\n";
    return true;
}


void Server::HandleClient()
{
    // Receive the 4-byte message type
   
    while (true)
    {
        uint32_t networkType = 0;
        if (!ReceiveAll(
            clientSocket,
            reinterpret_cast<char*>(&networkType),
            static_cast<int>(sizeof(networkType))))
        {
            cout << "Client disconnected or failed to send request.\n";
            CloseClientConnection();
            return;
        }

        // Convert message type to host byte order
        uint32_t typeValue = ntohl(networkType);

        // Validate the incoming message type
        if (typeValue == static_cast<uint32_t>(MessageType::REQUEST_SCENE))
        {
            cout << "Received scene request!\n";
            SendSceneData();
        }
        /*else if (typeValue == static_cast<uint32_t>(MessageType::REQUEST_OBJECTS))
        {
            cout << "Received objects request!\n";
            SendObjectData();
        }*/
        else
        {
            cout << "Unsupported message type!\n";
            CloseClientConnection();
            return;
        }
    }
}


void Server::Shutdown()
{
    // Close client socket
    if (clientSocket != INVALID_SOCKET)
    {
        closesocket(clientSocket);
        clientSocket = INVALID_SOCKET;
    }

    // Close server socket
    if (serverSocket != INVALID_SOCKET)
    {
        closesocket(serverSocket);
        serverSocket = INVALID_SOCKET;
    }

    // Clean up Winsock
    if (winsockInitialized)
    {
        WSACleanup();
        winsockInitialized = false;
    }

    cout << "Server shutdown successfully!\n";
}

//HELPER ONLY
void Server::CloseClientConnection()
{
    if (clientSocket != INVALID_SOCKET)
    {
        closesocket(clientSocket);
        clientSocket = INVALID_SOCKET;
    }

    cout << "Client connection closed.\n";
}

void Server::SendSceneData()
{
    // Receive the 4-byte payload size
    uint32_t networkSize = 0;

    if (!ReceiveAll(
        clientSocket,
        reinterpret_cast<char*>(&networkSize),
        static_cast<int>(sizeof(networkSize))))
    {
        cout << "Failed to receive message size!\n";
        CloseClientConnection();
        return;
    }

    // Convert payload size to host byte order
    uint32_t payloadSize = ntohl(networkSize);

    // Validate payload size
    if (payloadSize > MAX_MESSAGE_SIZE)
    {
        cout << "Received message is too large!\n";
        CloseClientConnection();
        return;
    }

    // Receive the scene request
    string message;
    message.resize(payloadSize);

    if (payloadSize > 0 &&
        !ReceiveAll(
            clientSocket,
            message.data(),
            static_cast<int>(payloadSize)))
    {
        cout << "Failed to receive request payload!\n";
        CloseClientConnection();
        return;
    }

    cout << "Requested scene: " << message << endl;

    // test scene data//
    // Serialize the server's scene list
   // Select the requested scenes
    std::vector<NetworkSceneData> selectedScenes;

    if (message == "ALL")
    {
        selectedScenes = scenes;
    }
    else
    {
        for (const NetworkSceneData& scene : scenes)
        {
            if (message == std::to_string(scene.sceneID))
            {
                selectedScenes.push_back(scene);
                break;
            }
        }
    }

    // Check whether the requested scene exists
    if (selectedScenes.empty())
    {
        cout << "Requested scene does not exist!\n";
        CloseClientConnection();

        return;
    }

    // Serialize only the selected scenes
    std::vector<char> serializedData =
        NetworkSceneSerializer::Serialize(selectedScenes);
    if (serializedData.empty())
    {
        cout << "Failed to serialize scene data!\n";
        CloseClientConnection();

        return;
    }
    // Prepare SCENE_INFO response
    MessageType responseType = MessageType::SCENE_INFO;

    uint32_t networkResponseType = htonl(
        static_cast<uint32_t>(responseType)
    );

    // Send response type
    if (!SendAll(
        clientSocket,
        reinterpret_cast<const char*>(&networkResponseType),
        sizeof(networkResponseType)))
    {
        cout << "Failed to send response type!\n";
        CloseClientConnection();

        return;
    }

    cout << "Preparing Payload!\n";
    // Prepare payload size
    uint32_t responseSize =
        static_cast<uint32_t>(serializedData.size());

    uint32_t networkResponseSize = htonl(responseSize);

    // Send payload size
    if (!SendAll(
        clientSocket,
        reinterpret_cast<const char*>(&networkResponseSize),
        sizeof(networkResponseSize)))
    {
        cout << "Failed to send response size!\n";
        CloseClientConnection();

        return;
    }

    // Send serialized scene data
    if (!SendAll(
        clientSocket,
        serializedData.data(),
        static_cast<int>(responseSize)))
    {
        cout << "Failed to send scene data!\n";
        CloseClientConnection();

        return;
    }

    cout << "Scene data sent successfully!\n";
    cout << "Transferred bytes: " << responseSize << endl;
    ///////
}

//void Server::SendObjectData()
//{
//    // Receive the 4-byte payload size
//    uint32_t networkSize = 0;
//
//    if (!ReceiveAll(
//        clientSocket,
//        reinterpret_cast<char*>(&networkSize),
//        static_cast<int>(sizeof(networkSize))))
//    {
//        cout << "Failed to receive message size!\n";
//        CloseClientConnection();
//        return;
//    }
//
//    // Convert payload size to host byte order
//    uint32_t payloadSize = ntohl(networkSize);
//
//    // Validate payload size
//    if (payloadSize > MAX_MESSAGE_SIZE)
//    {
//        cout << "Received message is too large!\n";
//        CloseClientConnection();
//        return;
//    }
//
//    // Receive the scene request
//    string message;
//    message.resize(payloadSize);
//
//    if (payloadSize > 0 &&
//        !ReceiveAll(
//            clientSocket,
//            message.data(),
//            static_cast<int>(payloadSize)))
//    {
//        cout << "Failed to receive request payload!\n";
//        CloseClientConnection();
//        return;
//    }
//
//    cout << "Requested object: " << message << endl;
//    //////
//            /* SENDING OF OBJECT DATA */
//    std::vector<NetworkModelObjectData> selectedModels;
//    if (message == "ALL")
//    {
//        selectedModels = models;
//    }
//    else
//    {
//        for (const NetworkModelObjectData& model : models)
//        {
//            if (message == model.modelName)
//            {
//                selectedModels.push_back(model);
//                break;
//            }
//        }
//    }
//
//    // Check whether the requested object exists
//    if (selectedModels.empty())
//    {
//        cout << "Requested model does not exist:" << message << "\n";
//        CloseClientConnection();
//
//        return;
//    }
//
//    // Serialize only the selected scenes
//    std::vector<char> serializedData =
//        NetworkSceneSerializer::SerializeModels(selectedModels);
//    if (serializedData.empty())
//    {
//        cout << "Failed to serialize scene data!\n";
//        CloseClientConnection();
//
//        return;
//    }
//    // Prepare SCENE_INFO response
//    MessageType responseType = MessageType::MODEL_OBJECT_DATA;
//
//    uint32_t networkResponseType = htonl(
//        static_cast<uint32_t>(responseType)
//    );
//
//    // Send response type
//    if (!SendAll(
//        clientSocket,
//        reinterpret_cast<const char*>(&networkResponseType),
//        sizeof(networkResponseType)))
//    {
//        cout << "Failed to send response type!\n";
//        CloseClientConnection();
//
//        return;
//    }
//
//    // Prepare payload size
//    uint32_t responseSize =
//        static_cast<uint32_t>(serializedData.size());
//
//    uint32_t networkResponseSize = htonl(responseSize);
//
//    // Send payload size
//    if (!SendAll(
//        clientSocket,
//        reinterpret_cast<const char*>(&networkResponseSize),
//        sizeof(networkResponseSize)))
//    {
//        cout << "Failed to send response size!\n";
//        CloseClientConnection();
//
//        return;
//    }
//
//    // Send serialized scene data
//    if (!SendAll(
//        clientSocket,
//        serializedData.data(),
//        static_cast<int>(responseSize)))
//    {
//        cout << "Failed to send scene data!\n";
//        CloseClientConnection();
//
//        return;
//    }
//
//    cout << "Model Object data sent successfully!\n";
//    cout << "Transferred bytes: " << responseSize << endl;
//    ///////
//}
