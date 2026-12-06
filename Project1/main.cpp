#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <string>
#include <cmath>
#include <vector>

#include "Model3D.h"

#include "Shader.h"

#include "Light.h"
#include "PointLight.h"
#include "DirectionLight.h"

#include "PerspectiveCamera.h"

#include "Player.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"


#define TINYOBJLOADER_IMPLEMENTATION
#include "tiny_obj_loader.h"

#include "User Interface/Include/UIHandler.h"
#include "Networking/NetworkClient.h"
#include "../Common/NetworkProtocol.h"
#include "../Common/NetworkProgress.h"
#include "../Common/NetworkSceneData.h"
#include <fstream>
#include <thread>
#include "SceneManager.h"

#include <mutex>

//general movement
// 
float x = 0.f, y = 0.f, z = 0.f;

float x_scale = 0.5f, y_scale = 0.5f, z_scale = 0.5f;

float thetaX = 1.f, thetaY = 1.f;

float x_axisX = 0.f, y_axisX = 1.f, z_axisX = 0.f;

float x_axisY = 1.f, y_axisY = 0.f, z_axisY = 0.f;

//for all time related additions
float deltaTime = 0.0f;
float lastFrame = 0.0f;
float coolDown = 0.0f;

//initialize camera vars
glm::vec3 cameraPos(0.0f, 0.5f, 0.0f);

glm::vec3 Front(0.0f, 0.0f, -1.0f);
glm::vec3 Right(1.0f, 0.0f, 0.0f);
glm::vec3 WorldUp = glm::vec3(0, 1.0f, 0);

//initialize for mouse movement
bool firstMouse = true;
float pitch = 0.0f;
float yaw = -90.0f;


//for initial mouse movement
float lastX = 400, lastY = 400;

//Vector for holding the Models
std::vector<Model3D*> vecModels;

//Point light variables
float brightness = 0.5f;

//screen
float height = 1280.f;
float width = 1280.f;

// mouse
bool rightMouseButton = false;

//      CAMERA
PerspectiveCamera Unerca({ 0,0,0 }, WorldUp, Front, 60.f, height, width, 50, false);//First person view
std::vector<std::vector<Model3D*>> scenes(5);
std::mutex scenesMutex;



std::vector<GLfloat> getFullVertexData(std::string fileName) {
    std::string path = fileName;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> material;
    std::string warning, error;

    tinyobj::attrib_t attributes;

    bool success = tinyobj::LoadObj(
        &attributes,
        &shapes,
        &material,
        &warning,
        &error,
        path.c_str()
    );


    //vector to hold our tangents
    std::vector<glm::vec3> tangents;
    std::vector<glm::vec3> bitangents;

    //for loop that will go over all the verteces by 3
    for (int i = 0; i < shapes[0].mesh.indices.size(); i += 3)
    {
        tinyobj::index_t vData1 = shapes[0].mesh.indices[i];
        tinyobj::index_t vData2 = shapes[0].mesh.indices[i + 1];
        tinyobj::index_t vData3 = shapes[0].mesh.indices[i + 2];

        //position of vertex 1
        glm::vec3 v1 = glm::vec3(
            attributes.vertices[vData1.vertex_index * 3],
            attributes.vertices[(vData1.vertex_index * 3) + 1],
            attributes.vertices[(vData1.vertex_index * 3) + 2]
        );

        //position of vertex 2
        glm::vec3 v2 = glm::vec3(
            attributes.vertices[vData2.vertex_index * 3],
            attributes.vertices[(vData2.vertex_index * 3) + 1],
            attributes.vertices[(vData2.vertex_index * 3) + 2]
        );

        //position of vertex 3
        glm::vec3 v3 = glm::vec3(
            attributes.vertices[vData3.vertex_index * 3],
            attributes.vertices[(vData3.vertex_index * 3) + 1],
            attributes.vertices[(vData3.vertex_index * 3) + 2]
        );

        //UV of vertex 1
        glm::vec2 uv1 = glm::vec2(
            attributes.texcoords[(vData1.texcoord_index * 2)],
            attributes.texcoords[(vData1.texcoord_index * 2) + 1]
        );

        //UV of vertex 2
        glm::vec2 uv2 = glm::vec2(
            attributes.texcoords[(vData2.texcoord_index * 2)],
            attributes.texcoords[(vData2.texcoord_index * 2) + 1]
        );

        //UV of vertex 3
        glm::vec2 uv3 = glm::vec2(
            attributes.texcoords[(vData3.texcoord_index * 2)],
            attributes.texcoords[(vData3.texcoord_index * 2) + 1]
        );

        //edges of the triangle : position delta
        glm::vec3 deltaPos1 = v2 - v1;
        glm::vec3 deltaPos2 = v3 - v1;

        //UV delta
        glm::vec2 deltaUV1 = uv2 - uv1;
        glm::vec2 deltaUV2 = uv3 - uv1;

        float r = 1.0f / ((deltaUV1.x * deltaUV2.y) - (deltaUV1.y * deltaUV2.x));

        //tangent (T)
        glm::vec3 tangent = (deltaPos1 * deltaUV2.y - deltaPos2 * deltaUV1.y) * r;
        //bitangent (B)
        glm::vec3 bitangent = (deltaPos2 * deltaUV1.x - deltaPos1 * deltaUV2.x) * r;

        //push the tangent and bitangent
        //3x for the 3  vertices of the triangle
        tangents.push_back(tangent);
        tangents.push_back(tangent);
        tangents.push_back(tangent);

        bitangents.push_back(bitangent);
        bitangents.push_back(bitangent);
        bitangents.push_back(bitangent);
    }

    //get the  indices array OF mesh that will be placed into vbo
    //std::vector<GLuint> mesh_indices;
    std::vector<GLfloat> fullVertexData;
    for (int i = 0; i < shapes[0].mesh.indices.size(); i++) {
        tinyobj::index_t vData = shapes[0].mesh.indices[i];

        //vertex
        fullVertexData.push_back(
            attributes.vertices[(vData.vertex_index * 3)]
        );

        fullVertexData.push_back(
            attributes.vertices[(vData.vertex_index * 3) + 1]
        );

        fullVertexData.push_back(
            attributes.vertices[(vData.vertex_index * 3) + 2]
        );

        //normal
        fullVertexData.push_back(
            attributes.normals[(vData.normal_index * 3)]
        );

        fullVertexData.push_back(
            attributes.normals[(vData.normal_index * 3) + 1]
        );

        fullVertexData.push_back(
            attributes.normals[(vData.normal_index * 3) + 2]
        );

        //texcoord
        fullVertexData.push_back(
            attributes.texcoords[(vData.texcoord_index * 2)]
        );

        fullVertexData.push_back(
            attributes.texcoords[(vData.texcoord_index * 2) + 1]
        );

        //push the tangent and bitangent to the vertex data
        fullVertexData.push_back(tangents[i].x);
        fullVertexData.push_back(tangents[i].y);
        fullVertexData.push_back(tangents[i].z);
        fullVertexData.push_back(bitangents[i].x);
        fullVertexData.push_back(bitangents[i].y);
        fullVertexData.push_back(bitangents[i].z);
    }

    return fullVertexData;
}

std::vector<GLuint> createVAOandVBO(std::vector<GLfloat> fullVertexData) {
    GLuint VAO, VBO;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        //
        sizeof(GLfloat) * fullVertexData.size(),
        fullVertexData.data(),
        GL_DYNAMIC_DRAW
    );

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,

        14 * sizeof(float),
        (void*)0

    );
    glEnableVertexAttribArray(0);

    GLintptr litPtr = 3 * sizeof(float);
    glVertexAttribPointer(
        1,
        3,
        GL_FLOAT,
        GL_FALSE,

        14 * sizeof(float),
        (void*)litPtr

    );
    glEnableVertexAttribArray(1);

    GLintptr uvPtr = 6 * sizeof(float);
    glVertexAttribPointer(
        2,
        2,
        GL_FLOAT,
        GL_FALSE,

        14 * sizeof(float),
        (void*)uvPtr
    );
    glEnableVertexAttribArray(2);

    //tangent point
    GLintptr tangentPtr = 8 * sizeof(float);
    glVertexAttribPointer(
        3, //3 == tangent
        3, //T (XYZ)
        GL_FLOAT,
        GL_FALSE,
        14 * sizeof(float),
        (void*)tangentPtr
    );
    glEnableVertexAttribArray(3);

    //bitangent 
    GLintptr bitangentPtr = 11 * sizeof(float);
    glVertexAttribPointer(
        4, //4 == bitangent
        3, //B(XYZ)
        GL_FLOAT,
        GL_FALSE,
        14 * sizeof(float),
        (void*)bitangentPtr
    );
    glEnableVertexAttribArray(4);

    return { VAO, VBO };
}

void addModelToScene(
    std::vector<GLfloat>fullVertexData,
    int sceneToPutModelInto,
    glm::vec3 position
)
{
    if (sceneToPutModelInto < 0 || sceneToPutModelInto >= scenes.size())
        return;

    //std::vector<GLfloat> fullVertexData = getFullVertexData(path);

    Model3D* model = new Model3D(
        position,
        fullVertexData,
        "Shaders/ship.vert",
        "Shaders/ship.frag",
        0.0f
    );

    std::cout << "Adding model to scene: "
        << sceneToPutModelInto << std::endl;

    std::cout << "Vertex data size: "
        << fullVertexData.size() << std::endl;

    std::cout << "Vertex count: "
        << fullVertexData.size() / 8 << std::endl;
    std::lock_guard<std::mutex> lock(scenesMutex);
    {
        
        scenes[sceneToPutModelInto].push_back(model);
    }
}

void loadSceneData(int sceneIndex, 
    NetworkProgress& networkProgress,
    std::vector<NetworkSceneData>& receivedScenes,
    std::mutex& receivedScenesMutex,
    std::vector<std::thread>& networkThreads,
    std::atomic<bool>& networkSucceeded) {

    if (sceneIndex < 0 || sceneIndex >= SCENE_COUNT) {
        return;
    }

    SceneProgress& sceneProgress = networkProgress.scenes[sceneIndex];

    bool alreadyDownloading = false;

    // return when its already downloading
    if (!sceneProgress.downloading.compare_exchange_strong(alreadyDownloading, true)) {
        return;
    }

    sceneProgress.bytesReceived.store(0);
    sceneProgress.totalBytes.store(0);
    sceneProgress.completed.store(false);
    sceneProgress.failed.store(false);

    networkThreads.emplace_back([&, sceneIndex]()
        {
            // Create a separate client/socket for this thread
            NetworkClient client;

            // Initialize Winsock
            if (!client.Initialize())
            {
                glfwTerminate();
                return -1;
            }

            // Connect to server
            if (!client.ConnectToServer("127.0.0.1", 8080))
            {
                client.Shutdown();
                glfwTerminate();
                return -1;
            }

            const std::string sceneID = std::to_string(sceneIndex + 1);

            if (!client.SendMessage(
                MessageType::REQUEST_SCENE,
                sceneID))
            {
                sceneProgress.failed.store(true);
                networkSucceeded.store(false);
                client.Shutdown();
                return -1;
            }

            std::vector<NetworkSceneData> currentScene;

            if (!client.ReceiveSceneData(
                currentScene,
                [&sceneProgress](uint32_t received, uint32_t total)
                {
                    sceneProgress.bytesReceived.store(received);
                    sceneProgress.totalBytes.store(total);
                }))
            {
                sceneProgress.failed.store(true);
                networkSucceeded.store(false);
                client.Shutdown();
                return -1;
            }

            {
                std::lock_guard<std::mutex> lock(receivedScenesMutex);

                for (const NetworkSceneData& scene : currentScene)
                {


                    // Iterate through models belonging to this scene
                    for (const NetworkModelData& model : scene.models)
                    {
                        std::cout << "Position: "
                            << model.positionX << ", "
                            << model.positionY << ", "
                            << model.positionZ << std::endl;

                        addModelToScene(model.fullVertexData, scene.sceneID - 1, glm::vec3(model.positionX, model.positionY, model.positionZ));

                    }
                }


                receivedScenes.insert(
                    receivedScenes.end(),
                    currentScene.begin(),
                    currentScene.end());

            }

            sceneProgress.completed.store(true);
            sceneProgress.downloading.store(false);

            client.Shutdown();

        });
}


void on_mouse_click(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS) {
        rightMouseButton = true;
        firstMouse = true;
        //set cursor to NONEXISTANT and make mouse events be called
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }
    else if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_RELEASE) {
        rightMouseButton = false;
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }
}

void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{

    if (!rightMouseButton) {
        return;
    }

    float xpos = (float)xposIn;
    float ypos = (float)yposIn;

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    float sensitivity = 0.1f;

    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    pitch = glm::clamp(pitch, -89.0f, 89.0f);

    glm::vec3 direction;

    direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    direction.y = sin(glm::radians(pitch));
    direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

    Front = glm::normalize(direction);
    Right = glm::normalize(glm::cross(Front, WorldUp));
}

void Key_Callback(GLFWwindow* window,
    int key,
    int scancode,
    int action,
    int mods) {



    if (glfwGetKey(window, GLFW_KEY_F)) {
        brightness += 0.5f;
        if (brightness > 1.5f) brightness = 0.5f;
    }






    if (glfwGetKey(window, GLFW_KEY_I)) brightness += 1.0f;
    if (glfwGetKey(window, GLFW_KEY_K)) brightness -= 1.0f;

};

void processInput(GLFWwindow* window)
{
    float cameraSpeed = 5.0f * deltaTime;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPos += Front * cameraSpeed;

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPos -= Front * cameraSpeed;

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPos -= Right * cameraSpeed;

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPos += Right * cameraSpeed;

    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
        SceneManager::getInstance().setScene(0);

    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
        SceneManager::getInstance().setScene(1);

    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS)
        SceneManager::getInstance().setScene(2);

    if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS)
        SceneManager::getInstance().setScene(3);



    if (glfwGetKey(window, GLFW_KEY_5) == GLFW_PRESS)
        SceneManager::getInstance().setScene(4);
    /*if (glfwGetKey(window, GLFW_KEY_6) == GLFW_PRESS)*/
        //addModelToScene("3D/RedFighter.obj", 4, { 3, 0, -10 });
    //std::cout << "Current scene: " << sceneToShow << std::endl;
}

void unloadSceneData(int sceneIndex, 
    std::vector<NetworkSceneData>& receivedScenes,
    std::mutex& receivedScenesMutex) {

    if (sceneIndex < 0 || sceneIndex >= SCENE_COUNT) return;

    {
        std::lock_guard<std::mutex> lock(scenesMutex);

        // free up the models
        for (Model3D* model : scenes[sceneIndex]) {
            model->deleteVAO();
            delete model;

            scenes[sceneIndex].clear();
        }
    }

    {
        std::lock_guard<std::mutex> lock(receivedScenesMutex);
        std::erase_if(receivedScenes,
            [sceneIndex](const NetworkSceneData scene) {
                // if scene is found, return true to delete
                return scene.sceneID == sceneIndex + 1;
            }
        );
    }
}


int main()
{
    if (!glfwInit())
        return -1;

    GLFWwindow* window =
        glfwCreateWindow(800, 600, "OpenGL", nullptr, nullptr);

    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(window);
    gladLoadGL();

    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);


    stbi_set_flip_vertically_on_load(true);

    //      LOADING THE OBJECTS
    //textures
    /*std::vector<GLuint> vecTextures;
    std::vector<const char*> texturePaths;
    texturePaths.push_back("3D/CamoStellarJet.png");
    texturePaths.push_back("3D/MicroRecon.png");
    texturePaths.push_back("3D/DualStriker.png");
    texturePaths.push_back("3D/GalactixRacer.png");
    texturePaths.push_back("3D/InfraredFurtive.png");
    texturePaths.push_back("3D/RedFighter.png");
    texturePaths.push_back("3D/Transtellar.png");

    for (const char* texturePath : texturePaths) {
        vecTextures.push_back(createTexture(texturePath));
    }*/

   

    /*addModelToScene("3D/CamoStellarJet.obj", 0, { 0, 0, -10 });
    addModelToScene("3D/MicroRecon.obj", 1, { 0, 0, -10 });
    addModelToScene("3D/RedFighter.obj", 2, { 0, 0, -5 });
    addModelToScene("3D/Transtellar.obj", 3, { 0, 0, -2 });
    addModelToScene("3D/RedFighter.obj", 4, { 3, 0, -10 });*/


    stbi_set_flip_vertically_on_load(true);

    glEnable(GL_DEPTH_TEST);

    glViewport(0, 0, width, height);

    //glfwSetKeyCallback(window, Key_Callback);

    /////////////////////////////////////////////////////////////////////////////////////


    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetMouseButtonCallback(window, on_mouse_click);


    //SET BINDINGS TO NULL
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    glm::mat4 identity_matrix = glm::mat4(1.0f);



    glm::mat4 projection = glm::perspective(
        glm::radians(60.f),//FOV
        height / width, //aspect ratio
        0.1f, //znear > 0
        1000.f //zfar
    );

    //      LIGHT VARIABLES

    glm::vec3 lightColor = glm::vec3(1, 1, 1);

    float ambientStr = 0.5f;

    glm::vec3 ambientColor = lightColor;

    float specStr = 0.5f;

    float specPhong = 16;

    //      LIGHT
    PointLight pointLight(cameraPos + Front, lightColor, ambientStr, ambientColor, specStr, specPhong, brightness);
    DirectionLight dirLight(cameraPos, lightColor, ambientStr, ambientColor, specStr, specPhong, -WorldUp, 1.f);



    //enable blending
    glEnable(GL_BLEND);
    //choose the blending function
    glBlendFunc(GL_SRC_ALPHA, //source factor or foreground layer
        GL_ONE_MINUS_SRC_ALPHA); //destination factor or background layer
    //same as Cfinal = Cf(Af) + Cb(1 - Af)



    // Networking //
    // 
    // Create network client

    //NetworkClient client;

    //// Initialize Winsock
    //if (!client.Initialize())
    //{
    //    glfwTerminate();
    //    return -1;
    //}

    //// Connect to server
    //if (!client.ConnectToServer("127.0.0.1", 8080))
    //{
    //    client.Shutdown();
    //    glfwTerminate();
    //    return -1;
    //}

    ////////////////////////////////////////////////////////////////////////////
    // 
    // Network Thread
    //
    ////////////////////////////////////////////////////////////////////////////
    NetworkProgress networkProgress;

    std::mutex receivedScenesMutex;

    // Receive scene data from server
    std::vector<NetworkSceneData> receivedScenes;
    std::vector<NetworkModelObjectData> receivedModelObjects;


    std::atomic<bool> networkFinished{ false };
    std::atomic<bool> networkSucceeded{ false };

    std::vector<std::thread> networkThreads;

    networkSucceeded.store(true);

    std::vector<NetworkClient> clients;

    for (size_t i = 0; i < SCENE_COUNT; ++i)
    {
        //networkThreads.emplace_back([&, i]()
        //    {
        //        // Create a separate client/socket for this thread
        //        NetworkClient client;

        //        // Initialize Winsock
        //        if (!client.Initialize())
        //        {
        //            glfwTerminate();
        //            return -1;
        //        }

        //        // Connect to server
        //        if (!client.ConnectToServer("127.0.0.1", 8080))
        //        {
        //            client.Shutdown();
        //            glfwTerminate();
        //            return -1;
        //        }

        //        SceneProgress& sceneProgress = networkProgress.scenes[i];

        //        sceneProgress.bytesReceived.store(0);
        //        sceneProgress.totalBytes.store(0);
        //        sceneProgress.completed.store(false);
        //        sceneProgress.failed.store(false);

        //        const std::string sceneID = std::to_string(i + 1);

        //        if (!client.SendMessage(
        //            MessageType::REQUEST_SCENE,
        //            sceneID))
        //        {
        //            sceneProgress.failed.store(true);
        //            networkSucceeded.store(false);
        //            client.Shutdown();
        //            return -1;
        //        }

        //        std::vector<NetworkSceneData> currentScene;

        //        if (!client.ReceiveSceneData(
        //            currentScene,
        //            [&sceneProgress](uint32_t received, uint32_t total)
        //            {
        //                sceneProgress.bytesReceived.store(received);
        //                sceneProgress.totalBytes.store(total);
        //            }))
        //        {
        //            sceneProgress.failed.store(true);
        //            networkSucceeded.store(false);
        //            client.Shutdown();
        //            return -1;
        //        }

        //        {
        //            std::lock_guard<std::mutex> lock(receivedScenesMutex);

        //            for (const NetworkSceneData& scene : currentScene)
        //            {
        //                

        //                // Iterate through models belonging to this scene
        //                for (const NetworkModelData& model : scene.models)
        //                {
        //                    std::cout << "Position: "
        //                        << model.positionX << ", "
        //                        << model.positionY << ", "
        //                        << model.positionZ << std::endl;
        //                    
        //                    addModelToScene(model.fullVertexData, scene.sceneID-1, glm::vec3(model.positionX, model.positionY, model.positionZ));
        //                    
        //                }
        //            }


        //            receivedScenes.insert(
        //                receivedScenes.end(),
        //                currentScene.begin(),
        //                currentScene.end());
        //            
        //        }

        //        sceneProgress.completed.store(true);

        //        client.Shutdown();
        //    });

        loadSceneData(i, networkProgress, receivedScenes, receivedScenesMutex, networkThreads, networkSucceeded);
    }

    networkFinished.store(true);


	// Print received scene data

    // Display received scene information
    for (const NetworkSceneData& scene : receivedScenes)
    {
        std::cout << "\nScene ID: " << scene.sceneID << "\n";
        std::cout << "Brightness: " << scene.brightness << "\n";
        std::cout << "Number of models: "
            << scene.models.size() << "\n";

        for (const NetworkModelData& model : scene.models)
        {
            std::cout << "Model path: " << model.modelPath << "\n";
            std::cout << "Texture path: " << model.texturePath << "\n";

            std::cout << "Position: "
                << model.positionX << ", "
                << model.positionY << ", "
                << model.positionZ << "\n";

            std::cout << "Scale: "
                << model.scaleX << ", "
                << model.scaleY << ", "
                << model.scaleZ << "\n";
        }
    }


////////////////////////////////////

    ////////////////////////////////////////////////////////////////////////////
    //
    // SCENE LOAD PROGRESS BAR AND UI
    //
    /////////////////////////////////////////////////////////////////////////////


    UIHandler* ui = new UIHandler(window, networkProgress);

    ui->getSceneBarUI()->setOnUnloadScene([&](int sceneIndex) {
        unloadSceneData(sceneIndex, receivedScenes, receivedScenesMutex);
        }
    );

    ui->getSceneBarUI()->setOnLoadScene([&](int sceneIndex) {
        loadSceneData(sceneIndex, networkProgress, receivedScenes, receivedScenesMutex, networkThreads, networkSucceeded);
        }
    );


    double previousTime = glfwGetTime();
    int frameCount = 0;
    int FPS = 0;

    while (!glfwWindowShouldClose(window))
    {
        frameCount++;

        double currentTime = glfwGetTime();

        if (currentTime - previousTime >= 1.0)
        {
            FPS = frameCount;

            //std::cout << "FPS: " << FPS << std::endl;

            ui->setFPS(FPS);

            frameCount = 0;
            previousTime = currentTime;
        }


        //set time so that movement is uniform for all devices if needed
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        coolDown -= 1 * deltaTime;
        processInput(window);

        /* Render here */
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 viewMatrix = glm::mat4{ 1.0f };



        Unerca.setCameraPos(cameraPos);
        Unerca.setFront(Front);
        viewMatrix = Unerca.getViewMat();



        glDepthMask(GL_TRUE);
        glDepthFunc(GL_LESS);

        //updating the point light position
        pointLight.setPosition(cameraPos + Front);
        pointLight.setBrightness(brightness);
        
        int models = 0;

        int currentScene = SceneManager::getInstance().getScene();

        if (currentScene >= 0 &&
            currentScene < scenes.size() &&
            SceneManager::getInstance().getSceneLoadState(currentScene))
        {
            std::vector<Model3D*> modelsToRender;

            bool renderAll =
                SceneManager::getInstance().checkAllScenes() &&
                SceneManager::getInstance().getLoadAll();

            // STEP 1: Access scenes safely
            {
                std::lock_guard<std::mutex> lock(scenesMutex);

                if (renderAll)
                {
                    // Collect models from every scene
                    for (const auto& scene : scenes)
                    {
                        for (Model3D* model : scene)
                        {
                            modelsToRender.push_back(model);
                        }
                    }
                }
                else
                {
                    // Collect models from the selected scene
                    for (Model3D* model : scenes[currentScene])
                    {
                        modelsToRender.push_back(model);
                    }
                }
            }

            // STEP 2: Mutex is now released.
            // Perform OpenGL operations outside the lock.
            if (SceneManager::getInstance().getShouldRender()) {
                for (Model3D* model : modelsToRender)
                {
                    model->initialize();

                    Shader* shader = model->getShader();

                    shader->use();

                    Unerca.perfromSpecifics(shader);

                    dirLight.attachSpecifics(shader);
                    pointLight.attachSpecifics(shader);


                    model->draw();

                    models++;
                }
            }
            
        }
        /*std::cout << "Models Drawn: " << models << std::endl;*/
        ui->Draw();

        /* Swap front and back buffers */
        glfwSwapBuffers(window);

        /* Poll for and process events */
        glfwPollEvents();
    }

    for (auto& thread : networkThreads)
    {
        if (thread.joinable())
        {
            thread.join();
        }
    }

    // Close network connection
    for (NetworkClient client : clients)
    {
        client.Shutdown();
    }

    ui->ShutDown();
    for (std::vector<Model3D*>& scene : scenes)
    {
        for (Model3D* model : scene)
        {
            model->deleteVAO();
            delete model;
        }

        scene.clear();
    }

    glfwTerminate();
}