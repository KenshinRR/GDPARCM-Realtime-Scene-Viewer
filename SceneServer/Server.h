#pragma once

#include <winsock2.h>

#include <vector>

#include "../Common/NetworkSceneData.h"
#include "SceneInitializer.h"

class Server
{
public:
    Server();
    ~Server();

    bool Initialize();
    bool Start();
    void Shutdown();

    SOCKET AcceptClient();

    void HandleClient(SOCKET clientSocket);
    void SendSceneData(SOCKET clientSocket);

private:
    void CloseClientConnection(SOCKET clientSocket);

private:
    SOCKET serverSocket = INVALID_SOCKET;
    bool winsockInitialized = false;

    std::vector<NetworkSceneData> scenes;
    SceneInitializer sceneInitializer;
};