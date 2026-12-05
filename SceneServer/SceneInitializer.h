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

    std::vector<GLfloat> getFullVertexData(std::string fileName);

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