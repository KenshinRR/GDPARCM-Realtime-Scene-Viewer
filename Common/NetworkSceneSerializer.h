#pragma once

#include "NetworkSceneData.h"

#include <string>
#include <vector>
#include <cstdint>

class NetworkSceneSerializer
{
public:
    static std::vector<char> Serialize(
        const std::vector<NetworkSceneData>& scenes
    );

    static bool Deserialize(
        const std::vector<char>& data,
        std::vector<NetworkSceneData>& scenes
    );
};