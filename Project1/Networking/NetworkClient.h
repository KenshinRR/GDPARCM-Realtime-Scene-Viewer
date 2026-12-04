
#pragma once

#include <winsock2.h>
#include <string>
#include "../../Common/NetworkProtocol.h"

class NetworkClient
{
public:
    bool Initialize();
    bool ConnectToServer(const std::string& ipAddress, unsigned short port);
    bool SendMessage(MessageType type, const std::string& message);
    bool ReceiveMessage(MessageType& type, std::string& message);
    void Shutdown();

private:
    SOCKET clientSocket = INVALID_SOCKET;
    bool winsockInitialized = false;
};
