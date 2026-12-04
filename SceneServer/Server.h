
#pragma once

#include <winsock2.h>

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
    bool winsockInitialized = false;
};
