
#include "Server.h"
#include <iostream>
#include <string>
#include <cstdint>
#include <ws2tcpip.h>
#include "../Common/NetworkProtocol.h"
#include "SceneInitializer.h"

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


    // Start listening for incoming connections
    result = listen(serverSocket, SOMAXCONN);

    if (result == SOCKET_ERROR)
    {
        cout << "Listening failed!\n";
        return false;
    }

    cout << "Server is now listening for clients!\n";

    cout << "Initializing the models!\n";
    SceneInitializer sceneIni;
    sceneIni.InitializeContext();
    sceneIni.InitializeScene();


    return true;

}




void Server::AcceptClient()
{
    // Display waiting message
    cout << "Waiting for client connection...\n";

    // Accept the incoming connection
    clientSocket = accept(serverSocket, nullptr, nullptr);

    // Check if accepting the client failed
    if (clientSocket == INVALID_SOCKET)
    {
        cout << "Client connection failed!\n";
        return;
    }

    // Display successful connection message
    cout << "Client connected successfully!\n";
}


void Server::HandleClient()
{
    // Receive the 4-byte message type
    uint32_t networkType = 0;

    if (!ReceiveAll(
        clientSocket,
        reinterpret_cast<char*>(&networkType),
        static_cast<int>(sizeof(networkType))))
    {
        cout << "Failed to receive message type!\n";
        return;
    }

    // Convert message type to host byte order
    uint32_t typeValue = ntohl(networkType);

    // Validate the incoming message type
    if (typeValue != static_cast<uint32_t>(MessageType::REQUEST_SCENE))
    {
        cout << "Unsupported message type!\n";
        return;
    }

    MessageType receivedType = static_cast<MessageType>(typeValue);

    cout << "Received message type: "
        << static_cast<uint32_t>(receivedType) << endl;

    // Receive the 4-byte payload size
    uint32_t networkSize = 0;

    if (!ReceiveAll(
        clientSocket,
        reinterpret_cast<char*>(&networkSize),
        static_cast<int>(sizeof(networkSize))))
    {
        cout << "Failed to receive message size!\n";
        return;
    }

    // Convert payload size to host byte order
    uint32_t payloadSize = ntohl(networkSize);

    // Validate payload size
    if (payloadSize > MAX_MESSAGE_SIZE)
    {
        cout << "Received message is too large!\n";
        return;
    }

    // Allocate space for the incoming message
    string message;
    message.resize(payloadSize);

    // Receive the actual payload
    if (payloadSize > 0 &&
        !ReceiveAll(
            clientSocket,
            message.data(),
            static_cast<int>(payloadSize)))
    {
        cout << "Failed to receive message payload!\n";
        return;
    }

    cout << "Client says: " << message << endl;

    // Prepare temporary server response
    MessageType responseType = MessageType::SCENE_INFO;
    string response = "Hello from the server!";

    // Convert response type to network byte order
    uint32_t networkResponseType = htonl(
        static_cast<uint32_t>(responseType)
    );

    // Send response type
    if (!SendAll(
        clientSocket,
        reinterpret_cast<const char*>(&networkResponseType),
        static_cast<int>(sizeof(networkResponseType))))
    {
        cout << "Failed to send response type!\n";
        return;
    }

    // Calculate response payload size
    uint32_t responseSize = static_cast<uint32_t>(response.size());

    // Convert response size to network byte order
    uint32_t networkResponseSize = htonl(responseSize);

    // Send response payload size
    if (!SendAll(
        clientSocket,
        reinterpret_cast<const char*>(&networkResponseSize),
        static_cast<int>(sizeof(networkResponseSize))))
    {
        cout << "Failed to send response size!\n";
        return;
    }

    // Send response payload
    if (responseSize > 0 &&
        !SendAll(
            clientSocket,
            response.data(),
            static_cast<int>(responseSize)))
    {
        cout << "Failed to send response payload!\n";
        return;
    }

    cout << "Response sent successfully!\n";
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
