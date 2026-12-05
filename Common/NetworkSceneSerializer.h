#pragma once

#include "NetworkSceneData.h"

#include <string>
#include <vector>
#include <cstdint>

#include <glad/glad.h>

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

    static std::vector<char> SerializeModels(
        const std::vector<NetworkModelObjectData>& models
    );

    static bool DeserializeModels(
        const std::vector<char>& data,
        std::vector<NetworkModelObjectData>& models
    );
};