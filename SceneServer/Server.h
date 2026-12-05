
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
    void SendSceneData();
    void SendObjectData();

private:
    SOCKET serverSocket = INVALID_SOCKET;
    SOCKET clientSocket = INVALID_SOCKET;
    std::vector<NetworkSceneData> scenes;
    //std::vector<NetworkModelObjectData> models;
    bool winsockInitialized = false;
    SceneInitializer sceneInitializer;
};
