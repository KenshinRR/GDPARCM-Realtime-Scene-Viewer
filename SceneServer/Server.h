
#pragma once

#include <winsock2.h>
#include "../Common/NetworkSceneData.h"
#include <vector>
class Server
{
public:
    bool Initialize();
    bool Start();
    void AcceptClient();
    void HandleClient();
    void Shutdown();

private:
    SOCKET serverSocket = INVALID_SOCKET;
    SOCKET clientSocket = INVALID_SOCKET;
    std::vector<NetworkSceneData> scenes;
    bool winsockInitialized = false;
};
