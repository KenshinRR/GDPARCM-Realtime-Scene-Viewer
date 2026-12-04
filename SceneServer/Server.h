
#pragma once

#include <winsock2.h>
#include "../Common/NetworkSceneData.h"
#include "SceneInitializer.h"
#include <vector>
class Server
{
public:
    bool Initialize();
    bool Start();
    bool AcceptClient();
    void HandleClient();
    void Shutdown();
    void CloseClientConnection();

private:
    SOCKET serverSocket = INVALID_SOCKET;
    SOCKET clientSocket = INVALID_SOCKET;
    std::vector<NetworkSceneData> scenes;
    bool winsockInitialized = false;
    SceneInitializer sceneInitializer;
};
