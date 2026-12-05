#pragma once

#include <winsock2.h>
#include <string>
#include <vector>
#include <functional>

#include "../../Common/NetworkProtocol.h"
#include "../../Common/NetworkSceneData.h"

class NetworkClient
{
public:
    bool Initialize();
    bool ConnectToServer(const std::string& ipAddress, unsigned short port);

    bool SendMessage(MessageType type, const std::string& message);
    bool ReceiveMessage(MessageType& type, std::string& message);

    bool ReceiveSceneData(std::vector<NetworkSceneData>& scenes,
        std::function<void(uint32_t, uint32_t)> onProgress = {});

    bool ReceiveModelObjectData(std::vector<NetworkModelObjectData>& models,
        std::function<void(uint32_t, uint32_t)> onProgress = {});

    void Shutdown();

private:
    SOCKET clientSocket = INVALID_SOCKET;
    bool winsockInitialized = false;
};