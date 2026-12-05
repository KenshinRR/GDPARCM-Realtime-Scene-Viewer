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

    std::cout << "Setting Positions of Scene 1!\n";
    //new stuff
    networkModels[0].positionX = 0;
    networkModels[0].positionY = 0;
    networkModels[0].positionZ = -1;

    networkModels[1].positionX = -1;
    networkModels[1].positionY = -1;
    networkModels[1].positionZ = -5;

    networkModels[2].positionX = -2;
    networkModels[2].positionY = -1;
    networkModels[2].positionZ = -5;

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

    for (int i = 0; i < 4; i++)
    {
        std::vector<NetworkModelObjectData> _models = ModelLoader::getInstance().getModels();
        NetworkModelData networkModel;
        networkModel.modelPath = _models[i + 3].modelName;
        networkModel.texturePath = _models[i + 3].texturePath;
        networkModel.fullVertexData = _models[i].fullVertexData;
        networkModels.push_back(networkModel);
    }

    std::cout << "Setting Positions of Scene 2!\n";
	// Setting position
    networkModels[0].positionX = 0;
    networkModels[0].positionY = 0;
    networkModels[0].positionZ = -1;

    networkModels[1].positionX = -1;
    networkModels[1].positionY = -1;
    networkModels[1].positionZ = -5;

    networkModels[2].positionX = -2;
    networkModels[2].positionY = -1;
    networkModels[2].positionZ = -5;

    networkModels[3].positionX = 1;
    networkModels[3].positionY = -2;
    networkModels[3].positionZ = -8;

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

    // Setting Positions
    std::cout << "Setting Positions of Scene 3!\n";
    networkModels[0].positionX = 0;
    networkModels[0].positionY = 0;
    networkModels[0].positionZ = -1;

    networkModels[1].positionX = -3;
    networkModels[1].positionY = -2;
    networkModels[1].positionZ = -5;

    networkModels[2].positionX = -1;
    networkModels[2].positionY = -5;
    networkModels[2].positionZ = -3;

    networkModels[3].positionX = 1;
    networkModels[3].positionY = -4;
    networkModels[3].positionZ = -7;

    networkModels[4].positionX = -1;
    networkModels[4].positionY = -3;
    networkModels[4].positionZ = -6;

    networkModels[5].positionX = 1;
    networkModels[5].positionY = 0;
    networkModels[5].positionZ = -3;

    // Models 6–9 retain their constructor positions.
    networkModels[6].positionX = 0;
    networkModels[6].positionY = -3;
    networkModels[6].positionZ = -6;

    networkModels[7].positionX = -4;
    networkModels[7].positionY = -7;
    networkModels[7].positionZ = -2;

    networkModels[8].positionX = -5;
    networkModels[8].positionY = 0;
    networkModels[8].positionZ = -10;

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

    // Setting positions
    std::cout << "Setting Positions of Scene 4!\n";
    networkModels[0].positionX = 0;
    networkModels[0].positionY = 0;
    networkModels[0].positionZ = -3;

    networkModels[1].positionX = -2;
    networkModels[1].positionY = -3;
    networkModels[1].positionZ = -7;

    networkModels[2].positionX = -8;
    networkModels[2].positionY = -1;
    networkModels[2].positionZ = -3;

    networkModels[3].positionX = 3;
    networkModels[3].positionY = -3;
    networkModels[3].positionZ = -6;

    networkModels[4].positionX = -1;
    networkModels[4].positionY = -7;
    networkModels[4].positionZ = -3;

    networkModels[5].positionX = 4;
    networkModels[5].positionY = 0;
    networkModels[5].positionZ = -5;

    networkModels[6].positionX = -5;
    networkModels[6].positionY = -5;
    networkModels[6].positionZ = -0;

    networkModels[7].positionX = -4;
    networkModels[7].positionY = -5;
    networkModels[7].positionZ = -8;

    networkModels[8].positionX = 5;
    networkModels[8].positionY = -7;
    networkModels[8].positionZ = -10;

    networkModels[9].positionX = -3;
    networkModels[9].positionY = -8;
    networkModels[9].positionZ = -10;

    networkModels[10].positionX = 8;
    networkModels[10].positionY = 0;
    networkModels[10].positionZ = -9;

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

    // Setting positions
    std::cout << "Setting Positions of Scene 5!\n";
    networkModels[0].positionX = 0;
    networkModels[0].positionY = 0;
    networkModels[0].positionZ = -5;

    networkModels[1].positionX = -5;
    networkModels[1].positionY = -5;
    networkModels[1].positionZ = -10;

    networkModels[2].positionX = -8;
    networkModels[2].positionY = -5;
    networkModels[2].positionZ = -10;

    networkModels[3].positionX = 5;
    networkModels[3].positionY = -10;
    networkModels[3].positionZ = -15;

    networkModels[4].positionX = -3;
    networkModels[4].positionY = -15;
    networkModels[4].positionZ = -20;

    networkModels[5].positionX = 8;
    networkModels[5].positionY = 0;
    networkModels[5].positionZ = -20;

    networkModels[6].positionX = -6;
    networkModels[6].positionY = 0;
    networkModels[6].positionZ = -10;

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
