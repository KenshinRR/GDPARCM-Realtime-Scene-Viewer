#pragma once

#include "Model3D.h"

#include <barrier>
#include <mutex>
#include <thread>
#include <vector>

#include "../Common/NetworkSceneData.h"

class ModelLoader
{
public:
    static ModelLoader& getInstance() {
        static ModelLoader obj;
        return obj;
    }

private:
    GLuint createTexture(const char* fileName);
    GLuint createTextureJPG(const char* fileName);
    GLuint createNormTexture(const char* fileName);

    std::vector<GLfloat> getFullVertexData(std::string fileName);

public:
    std::vector<NetworkModelObjectData> models;

public:
    void LoadModels();
    std::vector<NetworkModelObjectData> getModels() { return models; };
};

