#pragma once

#include "Model3D.h"
#include "SceneData.hpp"

#include <barrier>
#include <mutex>
#include <thread>
#include <vector>
#include "../Common/NetworkSceneData.h"

class SceneInitializer
{
public:
    std::vector<SceneData> sceneDatas;
    std::vector<NetworkSceneData> networkSceneDatas;

    std::mutex mtx;

    bool running = true;

private:
    // 5 worker threads + main thread
    std::barrier<> loadBarrier{ 6 };

    GLuint createTexture(const char* fileName);
    GLuint createTextureJPG(const char* fileName);
    GLuint createNormTexture(const char* fileName);

    std::vector<GLfloat> getFullVertexData(std::string fileName);
    std::vector<GLuint> createVAOandVBO(
        std::vector<GLfloat> fullVertexData);

    void InitializeContext();

    void InitializeScene_1();
    void InitializeScene_2();
    void InitializeScene_3();
    void InitializeScene_4();
    void InitializeScene_5();

public:
    void RunInialization();
    void Stop();

    std::vector<SceneData> getSceneData();
};