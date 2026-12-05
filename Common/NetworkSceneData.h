
#pragma once

#include <string>
#include <vector>

struct NetworkModelData
{
    std::string modelPath;
    std::string texturePath;

    float positionX = 0.0f;
    float positionY = 0.0f;
    float positionZ = 0.0f;

    float rotationX = 0.0f;
    float rotationY = 0.0f;
    float rotationZ = 0.0f;

    float scaleX = 0.1f;
    float scaleY = 0.1f;
    float scaleZ = 0.1f;
};

struct NetworkSceneData
{
    int sceneID = 0;
    float brightness = 0.0f;

    std::vector<NetworkModelData> models;
};
