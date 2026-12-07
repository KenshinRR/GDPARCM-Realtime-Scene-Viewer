#include "SceneInitializer.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <string>
#include <cmath>
#include <vector>

#include <mutex>
#include <thread>

#include "Model3D.h"

#include "Shader.h"

#include "ModelLoader.h"

void SceneInitializer::InitializeContext()
{
    if (!glfwInit())
        return;

    GLFWwindow* window =
        glfwCreateWindow(400, 400, "OpenGL", nullptr, nullptr);

    if (!window)
    {
        glfwTerminate();
        return;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(window);
    gladLoadGL();


}

void SceneInitializer::InitializeScene_1()
{
    std::cout << "Loading Scene 1!\n";
    //      LOADING THE OBJECTS
    std::vector<NetworkModelData> networkModels;

    for (int i = 0; i < 3; i++)
    {
        std::vector<NetworkModelObjectData> _models = ModelLoader::getInstance().getModels();
        NetworkModelData networkModel;
        networkModel.modelPath = _models[i].modelName;
        networkModel.texturePath = _models[i].texturePath;
        networkModel.fullVertexData = _models[i].fullVertexData;
        networkModels.push_back(networkModel);
    }
    
    // Loading in the heavier models
    for (int i = 7; i < 11; i++)
    {
        std::vector<NetworkModelObjectData> _models = ModelLoader::getInstance().getModels();
        NetworkModelData networkModel;
        networkModel.modelPath = _models[i].modelName;
        networkModel.texturePath = _models[i].texturePath;
        networkModel.fullVertexData = _models[i].fullVertexData;

        networkModels.push_back(networkModel);

        networkModels[i - 4].positionX = -3 + (i - 6) / 2;
        networkModels[i - 4].positionY = 0 + (i - 6) / 2;
        networkModels[i - 4].positionZ = -1 + (i - 6) / 2;
    }

    std::cout << "Setting Positions of Scene 1!\n";
    //new stuff
    networkModels[0].positionX = 0;
    networkModels[0].positionY = 0;
    networkModels[0].positionZ = -1;

    networkModels[1].positionX = -1;
    networkModels[1].positionY = -1;
    networkModels[1].positionZ = -2.5;

    networkModels[2].positionX = -2;
    networkModels[2].positionY = -1;
    networkModels[2].positionZ = -2.5;

    //      LIGHT
    float brightness = 0.5f;

    loadBarrier.arrive_and_wait();

    {
        std::lock_guard<std::mutex> lock(mtx);

        // Scene Data to be sent
        NetworkSceneData networkScene;
        networkScene.sceneID = 1;
        networkScene.brightness = brightness;
        networkScene.models = networkModels;

        networkSceneDatas.push_back(networkScene);

        ////////////

        std::cout << "Loaded Scene 1\n";
    }
}

void SceneInitializer::InitializeScene_2()
{
    std::cout << "Loading Scene 2!\n";
    //      LOADING THE OBJECTS
    std::vector<NetworkModelData> networkModels;

    for (int i = 0; i < 7; i++)
    {
        std::vector<NetworkModelObjectData> _models = ModelLoader::getInstance().getModels();
        NetworkModelData networkModel;
        networkModel.modelPath = _models[i + 3].modelName;
        networkModel.texturePath = _models[i + 3].texturePath;
        networkModel.fullVertexData = _models[i].fullVertexData;
        networkModels.push_back(networkModel);
    }

    // Loading in the 6 armadillos
    for (int i = 0; i < 6; i++)
    {
        std::vector<NetworkModelObjectData> _models = ModelLoader::getInstance().getModels();
        NetworkModelData networkModel;
        networkModel.modelPath = _models[7].modelName;
        networkModel.texturePath = _models[7].texturePath;
        networkModel.fullVertexData = _models[7].fullVertexData;

        networkModels.push_back(networkModel);

        networkModels[networkModels.size() - 1].positionX = -3 + (i + 1) / 2;
    }

    std::cout << "Setting Positions of Scene 2!\n";
	// Setting position
    networkModels[0].positionX = 1.5;
    networkModels[0].positionY = -1;
    networkModels[0].positionZ = 2;

    networkModels[1].positionX = 1;
    networkModels[1].positionY = 0;
    networkModels[1].positionZ = 1.5;

    networkModels[2].positionX = -1;
    networkModels[2].positionY = 0.5;
    networkModels[2].positionZ = -0.5;

    networkModels[3].positionX = 1;
    networkModels[3].positionY = -1;
    networkModels[3].positionZ = -3;

    networkModels[4].positionX = 1;
    networkModels[4].positionY = 1;
    networkModels[4].positionZ = -1.5;

    networkModels[5].positionX = 1;
    networkModels[5].positionY = 0.5;
    networkModels[5].positionZ = 1.5;

    networkModels[6].positionX = 1;
    networkModels[6].positionY = -0.5;
    networkModels[6].positionZ = -1.5;

    //      LIGHT
    float brightness = 0.5f;

    loadBarrier.arrive_and_wait();

    {
        std::lock_guard<std::mutex> lock(mtx);

		// Scene Data to be Sent to client
        NetworkSceneData networkScene;
        networkScene.sceneID = 2;
        networkScene.brightness = brightness;
        networkScene.models = networkModels;

        networkSceneDatas.push_back(networkScene);
		///////////
        std::cout << "Loaded Scene 2\n";
    }
}

void SceneInitializer::InitializeScene_3()
{
    std::cout << "Loading Scene 3!\n";
    //      LOADING THE OBJECTS
    std::vector<NetworkModelData> networkModels;

    for (int i = 0; i < 9; i++)
    {
        int indexReseter = 0;
        std::vector<NetworkModelObjectData> _models = ModelLoader::getInstance().getModels();
        NetworkModelData networkModel;
        networkModel.modelPath = _models[i].modelName;
        networkModel.texturePath = _models[i].texturePath;
        networkModel.fullVertexData = _models[i].fullVertexData;
        networkModels.push_back(networkModel);
    }

    // Loading in the multiple teapots
    for (int i = 0; i < 10; i++)
    {
        std::vector<NetworkModelObjectData> _models = ModelLoader::getInstance().getModels();
        NetworkModelData networkModel;
        networkModel.modelPath = _models[8].modelName;
        networkModel.texturePath = _models[8].texturePath;
        networkModel.fullVertexData = _models[8].fullVertexData;

        networkModels.push_back(networkModel);

        networkModels[networkModels.size() - 1].positionX = -6 + (i + 1) / 2;
    }

    // Setting Positions
    std::cout << "Setting Positions of Scene 3!\n";
    networkModels[0].positionX = 0;
    networkModels[0].positionY = 0;
    networkModels[0].positionZ = -1;

    networkModels[1].positionX = -1.5;
    networkModels[1].positionY = -2;
    networkModels[1].positionZ = -2.5;

    networkModels[2].positionX = -1;
    networkModels[2].positionY = -1.5;
    networkModels[2].positionZ = -1.5;

    networkModels[3].positionX = 1;
    networkModels[3].positionY = -2.5;
    networkModels[3].positionZ = -2.5;

    networkModels[4].positionX = -1;
    networkModels[4].positionY = -3;
    networkModels[4].positionZ = -6;

    networkModels[5].positionX = 1;
    networkModels[5].positionY = 0;
    networkModels[5].positionZ = -1.5;

    // Models 6–9 retain their constructor positions.
    networkModels[6].positionX = 0;
    networkModels[6].positionY = -1.5;
    networkModels[6].positionZ = -2;

    networkModels[7].positionX = -1.75;
    networkModels[7].positionY = -2.5;
    networkModels[7].positionZ = -1.5;

    networkModels[8].positionX = -1.5;
    networkModels[8].positionY = 0;
    networkModels[8].positionZ = -2.5;

    //      LIGHT
    float brightness = 0.5f;

    loadBarrier.arrive_and_wait();

    {
        std::lock_guard<std::mutex> lock(mtx);

        NetworkSceneData networkScene;
        networkScene.sceneID = 3;
        networkScene.brightness = brightness;
        networkScene.models = networkModels;

        networkSceneDatas.push_back(networkScene);
        std::cout << "Loaded Scene 3\n";
    }
}

void SceneInitializer::InitializeScene_4()
{
    std::cout << "Loading Scene 4!\n";
    //      LOADING THE OBJECTS
    std::vector<NetworkModelData> networkModels;

    for (int i = 0; i < 11; i++)
    {
        int indexReseter = 0;
        if (i > 10) indexReseter = 11;
        std::vector<NetworkModelObjectData> _models = ModelLoader::getInstance().getModels();
        NetworkModelData networkModel;
        networkModel.modelPath = _models[i - indexReseter].modelName;
        networkModel.texturePath = _models[i - indexReseter].texturePath;
        networkModel.fullVertexData = _models[i].fullVertexData;
        networkModels.push_back(networkModel);
    }

    // Loading in the multiple statues
    for (int i = 0; i < 8; i++)
    {
        std::vector<NetworkModelObjectData> _models = ModelLoader::getInstance().getModels();
        NetworkModelData networkModel;
        networkModel.modelPath = _models[9].modelName;
        networkModel.texturePath = _models[9].texturePath;
        networkModel.fullVertexData = _models[9].fullVertexData;

        networkModels.push_back(networkModel);

        networkModels[networkModels.size() - 1].positionY = -4 + (i + 1) / 8;
        networkModels[networkModels.size() - 1].positionX = -3 + (i + 1) / 8;
    }

    // Setting positions
    std::cout << "Setting Positions of Scene 4!\n";
    networkModels[0].positionX = 0;
    networkModels[0].positionY = 0;
    networkModels[0].positionZ = -1.5;

    networkModels[1].positionX = -1.5;
    networkModels[1].positionY = -2;
    networkModels[1].positionZ = -2.5;

    networkModels[2].positionX = -2.5;
    networkModels[2].positionY = -1;
    networkModels[2].positionZ = -1.5;

    networkModels[3].positionX = 2.5;
    networkModels[3].positionY = -1.5;
    networkModels[3].positionZ = -2.5;

    networkModels[4].positionX = -1;
    networkModels[4].positionY = -2.5;
    networkModels[4].positionZ = -2.5;

    networkModels[5].positionX = 2;
    networkModels[5].positionY = 0;
    networkModels[5].positionZ = -2.5;

    networkModels[6].positionX = -2.5;
    networkModels[6].positionY = -2.5;
    networkModels[6].positionZ = 0;

    networkModels[7].positionX = -1.5;
    networkModels[7].positionY = -2;
    networkModels[7].positionZ = -2.5;

    networkModels[8].positionX = 5;
    networkModels[8].positionY = -1.5;
    networkModels[8].positionZ = -2.5;

    networkModels[9].positionX = -3;
    networkModels[9].positionY = -2;
    networkModels[9].positionZ = -2.5;

    networkModels[10].positionX = 3;
    networkModels[10].positionY = 0;
    networkModels[10].positionZ = -3;

    /////////

    //      OBJ CREATION
    //      OBJECTS VAO
    /*std::cout << "Initializing object VAO!\n";
    for (Model3D* model : vecModels)
    {
        model->initVAO();
    };*/

    //      LIGHT
    float brightness = 0.5f;

    //SceneData* sceneData = new SceneData("Scene 1", vecModels, brightness);

    loadBarrier.arrive_and_wait();

    {
        std::lock_guard<std::mutex> lock(mtx);


        NetworkSceneData networkScene;
        networkScene.sceneID = 4;
        networkScene.brightness = brightness;
        networkScene.models = networkModels;

        networkSceneDatas.push_back(networkScene);

        std::cout << "Loaded Scene 4\n";
    }
}

void SceneInitializer::InitializeScene_5()
{
    std::cout << "Loading Scene 5!\n";
    //      LOADING THE OBJECTS
    std::vector<NetworkModelData> networkModels;

    for (int i = 0; i < 7; i++)
    {
        std::vector<NetworkModelObjectData> _models = ModelLoader::getInstance().getModels();
        NetworkModelData networkModel;
        networkModel.modelPath = _models[i].modelName;
        networkModel.texturePath = _models[i].texturePath;
        networkModel.fullVertexData = _models[i].fullVertexData;
        networkModels.push_back(networkModel);
    }

    for (int i = 0; i < 8; i++)
    {
        int indexReseter = 0;
        if (i > 3) indexReseter = 4;
        std::vector<NetworkModelObjectData> _models = ModelLoader::getInstance().getModels();
        NetworkModelData networkModel;
        networkModel.modelPath = _models[i + 7 - indexReseter].modelName;
        networkModel.texturePath = _models[i + 7 - indexReseter].texturePath;
        networkModel.fullVertexData = _models[i + 7 - indexReseter].fullVertexData;

        networkModels.push_back(networkModel);

        networkModels[networkModels.size() - 1].positionX = -6 + (i + 1) / 2;
    }

    // Setting positions
    std::cout << "Setting Positions of Scene 5!\n";
    networkModels[0].positionX = 0;
    networkModels[0].positionY = 0;
    networkModels[0].positionZ = -2;

    networkModels[1].positionX = -2;
    networkModels[1].positionY = -2;
    networkModels[1].positionZ = -0;

    networkModels[2].positionX = -0;
    networkModels[2].positionY = -2.5;
    networkModels[2].positionZ = -0;

    networkModels[3].positionX = 2.5;
    networkModels[3].positionY = 0;
    networkModels[3].positionZ = 1.5;

    networkModels[4].positionX = -3;
    networkModels[4].positionY = -1.5;
    networkModels[4].positionZ = -2;

    networkModels[5].positionX = 1.5;
    networkModels[5].positionY = 0;
    networkModels[5].positionZ = -2;

    networkModels[6].positionX = -2.5;
    networkModels[6].positionY = 0;
    networkModels[6].positionZ = -1.5;

    ///////////

    //      OBJ CREATION
    //      OBJECTS VAO
    /*std::cout << "Initializing object VAO!\n";
    for (Model3D* model : vecModels)
    {
        model->initVAO();
    };*/

    //      LIGHT
    float brightness = 0.5f;

    //SceneData* sceneData = new SceneData("Scene 1", vecModels, brightness);

    loadBarrier.arrive_and_wait();

    {
        std::lock_guard<std::mutex> lock(mtx);

        NetworkSceneData networkScene;
        networkScene.sceneID = 5;
        networkScene.brightness = brightness;
        networkScene.models = networkModels;

        networkSceneDatas.push_back(networkScene);
        //////

        std::cout << "Loaded Scene 5\n";
    }
}

void SceneInitializer::RunInialization()
{
    InitializeContext();

    std::vector<std::thread> workers;

    ModelLoader::getInstance().LoadModels();

    workers.emplace_back(
        &SceneInitializer::InitializeScene_1,
        this);

    workers.emplace_back(
        &SceneInitializer::InitializeScene_2,
        this);

    workers.emplace_back(
        &SceneInitializer::InitializeScene_3,
        this);

    workers.emplace_back(
        &SceneInitializer::InitializeScene_4,
        this);

    workers.emplace_back(
        &SceneInitializer::InitializeScene_5,
        this);

    // Main thread waits here until all scene threads arrive.
    loadBarrier.arrive_and_wait();

    std::cout << "All scenes initialized.\n";

    for (auto& worker : workers)
    {
        if (worker.joinable())
        {
            worker.join();
        }
    }
}

void SceneInitializer::Stop()
{
    running = false;
}

std::vector<SceneData> SceneInitializer::getSceneData()
{
    return sceneDatas;
}
