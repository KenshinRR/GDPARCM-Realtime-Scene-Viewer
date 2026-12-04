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

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define TINYOBJLOADER_IMPLEMENTATION
#include "tiny_obj_loader.h"

#include "Model3D.h"

#include "Shader.h"

GLuint SceneInitializer::createTexture(const char* fileName)
{
    int img_width, img_height, colorChannels;

    unsigned char* tex_bytes = stbi_load(
        fileName,
        &img_width,
        &img_height,
        &colorChannels,
        0
    );

    GLuint texture;

    glGenTextures(1, &texture);

    glActiveTexture(GL_TEXTURE0);

    glBindTexture(GL_TEXTURE_2D, texture);

    glTexImage2D(GL_TEXTURE_2D,
        0,
        GL_RGBA,
        img_width,
        img_height,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        tex_bytes);
    glGenerateMipmap(GL_TEXTURE_2D);
    stbi_image_free(tex_bytes);

    return texture;
}

GLuint SceneInitializer::createTextureJPG(const char* fileName)
{
    int img_width, img_height, colorChannels;

    unsigned char* tex_bytes = stbi_load(
        fileName,
        &img_width,
        &img_height,
        &colorChannels,
        0
    );

    GLuint texture;

    glGenTextures(1, &texture);

    glActiveTexture(GL_TEXTURE0);

    glBindTexture(GL_TEXTURE_2D, texture);

    glTexImage2D(GL_TEXTURE_2D,
        0,
        GL_RGB,
        img_width,
        img_height,
        0,
        GL_RGB,
        GL_UNSIGNED_BYTE,
        tex_bytes);
    glGenerateMipmap(GL_TEXTURE_2D);
    stbi_image_free(tex_bytes);

    return texture;
}

GLuint SceneInitializer::createNormTexture(const char* fileName)
{
    int img_width_map, img_height_map, colorChannels_map;

    unsigned char* tex_bytes_norm = stbi_load(
        fileName,
        &img_width_map,
        &img_height_map,
        &colorChannels_map,
        0
    );

    GLuint norm_tex;

    glGenTextures(1, &norm_tex);

    glActiveTexture(GL_TEXTURE1);

    glBindTexture(GL_TEXTURE_2D, norm_tex);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

    glTexImage2D(GL_TEXTURE_2D,
        0,
        GL_RGB,
        img_width_map,
        img_height_map,
        0,
        GL_RGB,
        GL_UNSIGNED_BYTE,
        tex_bytes_norm);
    glGenerateMipmap(GL_TEXTURE_2D);
    stbi_image_free(tex_bytes_norm);

    return norm_tex;
}

std::vector<GLfloat> SceneInitializer::getFullVertexData(std::string fileName)
{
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

    //temp
    std::cout << "Loading OBJ: " << fileName << "\n";
    std::cout << "Success: " << success << "\n";
    std::cout << "Shapes: " << shapes.size() << "\n";
    std::cout << "Warning: " << warning << "\n";
    std::cout << "Error: " << error << "\n";
    ///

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

std::vector<GLuint> SceneInitializer::createVAOandVBO(std::vector<GLfloat> fullVertexData)
{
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

void SceneInitializer::InitializeContext()
{
    if (!glfwInit())
        return;

    GLFWwindow* window =
        glfwCreateWindow(800, 600, "OpenGL", nullptr, nullptr);

    if (!window)
    {
        glfwTerminate();
        return;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(window);
    gladLoadGL();

    stbi_set_flip_vertically_on_load(true);

}

void SceneInitializer::InitializeScene_1()
{
    std::cout << "Loading Scene 1!\n";
    //      LOADING THE OBJECTS
        //textures
    std::vector<GLuint> vecTextures;
    std::vector<const char*> texturePaths;
    texturePaths.push_back("3D/CamoStellarJet.png");
    texturePaths.push_back("3D/MicroRecon.png");
    texturePaths.push_back("3D/DualStriker.png");

    for (const char* texturePath : texturePaths) {
        vecTextures.push_back(createTexture(texturePath));
    }

    GLuint mainObjTex = createTextureJPG("3D/main_hull_Base_Color.png");
    GLuint normalMainObjTex = createNormTexture("3D/main_hull_Normal_OpenGL.png");


    //getting the paths of obj files
    std::vector<std::string> vecPaths;
    vecPaths.push_back("3D/CamoStellarJet.obj");
    vecPaths.push_back("3D/MicroRecon.obj");
    vecPaths.push_back("3D/DualStriker.obj");
    int posIndex = 0;

    std::vector<Model3D*> vecModels;
    //Val
     std::vector<NetworkModelData> networkModels;

  for (std::string path : vecPaths)
{
    std::vector<GLfloat> fullVertexData = getFullVertexData(path);

    vecModels.push_back(new Model3D(
        { posIndex, 0, -10 },
        fullVertexData,
        "Shaders/ship.vert", "Shaders/ship.frag", 0.0f
    ));


    //new stuff
    NetworkModelData networkModel;
    networkModel.modelPath = path;
    networkModel.texturePath = texturePaths[networkModels.size()];
    networkModels.push_back(networkModel);
    /////////////
    posIndex -= 1.f;
}

    std::cout << "Setting Positions!\n";
    //setting the positions of the models
    vecModels[0]->setPosition({ 0,0,-1 });
    vecModels[1]->setPosition({ -1,-1,-5 });
    vecModels[2]->setPosition({ -2,-1,-5 });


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
    //////

    //      OBJ CREATION
    //      OBJECTS VAO
    /*std::cout << "Initializing object VAO!\n";
    for (Model3D* model : vecModels)
    {
        model->initVAO();
    };*/

    //      LIGHT VARIABLES

    glm::vec3 lightColor = glm::vec3(1, 1, 1);

    float ambientStr = 0.5f;

    glm::vec3 ambientColor = lightColor;

    float specStr = 0.5f;

    float specPhong = 16;

    //      LIGHT
    float brightness = 0.5f;
    /*PointLight pointLight(cameraPos + Front, lightColor, ambientStr, ambientColor, specStr, specPhong, brightness);
    DirectionLight dirLight(cameraPos, lightColor, ambientStr, ambientColor, specStr, specPhong, -WorldUp, 1.f);*/

    //SceneData* sceneData = new SceneData("Scene 1", vecModels, brightness);

    loadBarrier.arrive_and_wait();

    {
        std::lock_guard<std::mutex> lock(mtx);

        sceneDatas.push_back(
            SceneData("Scene 1", vecModels, brightness)
        );

        // new stuff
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
        //textures
    std::vector<GLuint> vecTextures;
    std::vector<const char*> texturePaths;
    texturePaths.push_back("3D/CamoStellarJet.png");
    texturePaths.push_back("3D/MicroRecon.png");
    texturePaths.push_back("3D/DualStriker.png");
    texturePaths.push_back("3D/GalactixRacer.png");
    texturePaths.push_back("3D/InfraredFurtive.png");

    for (const char* texturePath : texturePaths) {
        vecTextures.push_back(createTexture(texturePath));
    }

    GLuint mainObjTex = createTextureJPG("3D/main_hull_Base_Color.png");
    GLuint normalMainObjTex = createNormTexture("3D/main_hull_Normal_OpenGL.png");


    //getting the paths of obj files
    std::vector<std::string> vecPaths;
    vecPaths.push_back("3D/CamoStellarJet.obj");
    vecPaths.push_back("3D/MicroRecon.obj");
    vecPaths.push_back("3D/DualStriker.obj");
    vecPaths.push_back("3D/GalactixRacer.obj");
    vecPaths.push_back("3D/InfraredFurtive.obj");
    int posIndex = 0;

    std::vector<Model3D*> vecModels;
    // new shit
    std::vector<NetworkModelData> networkModels;

    for (std::string path : vecPaths)
    {
        std::vector<GLfloat> fullVertexData = getFullVertexData(path);

        vecModels.push_back(new Model3D(
            //{posIndex, 0, 0},
            { posIndex,0,-10 },
            fullVertexData,
            "Shaders/ship.vert", "Shaders/ship.frag", 0.0f
        ));

		//new stuff
        NetworkModelData networkModel;
        networkModel.modelPath = path;
        networkModel.texturePath = texturePaths[networkModels.size()];

        networkModels.push_back(networkModel);
        ////////////


        posIndex -= 1.f;
    }

    std::cout << "Setting Positions!\n";
    //setting the positions of the models
    vecModels[0]->setPosition({ 0,0,-1 });
    vecModels[1]->setPosition({ -1,-1,-5 });
    vecModels[2]->setPosition({ -2,-1,-5 });
    vecModels[3]->setPosition({ 1,-2,-8 });
    vecModels[4]->setPosition({ -4,-5,5 });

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

    networkModels[3].positionX = 1;
    networkModels[3].positionY = -2;
    networkModels[3].positionZ = -8;

    networkModels[4].positionX = -4;
    networkModels[4].positionY = -5;
    networkModels[4].positionZ = 5;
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

        sceneDatas.push_back(
            SceneData("Scene 2", vecModels, brightness)
        );
		// new stuff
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
        //textures
    std::vector<GLuint> vecTextures;
    std::vector<const char*> texturePaths;
    texturePaths.push_back("3D/CamoStellarJet.png");
    texturePaths.push_back("3D/MicroRecon.png");
    texturePaths.push_back("3D/DualStriker.png");
    texturePaths.push_back("3D/GalactixRacer.png");
    texturePaths.push_back("3D/InfraredFurtive.png");
    texturePaths.push_back("3D/RedFighter.png");
    texturePaths.push_back("3D/Transtellar.png");

    texturePaths.push_back("3D/InfraredFurtive.png");
    texturePaths.push_back("3D/RedFighter.png");
    texturePaths.push_back("3D/Transtellar.png");

    for (const char* texturePath : texturePaths) {
        vecTextures.push_back(createTexture(texturePath));
    }

    GLuint mainObjTex = createTextureJPG("3D/main_hull_Base_Color.png");
    GLuint normalMainObjTex = createNormTexture("3D/main_hull_Normal_OpenGL.png");


    //getting the paths of obj files
    std::vector<std::string> vecPaths;
    vecPaths.push_back("3D/CamoStellarJet.obj");
    vecPaths.push_back("3D/MicroRecon.obj");
    vecPaths.push_back("3D/DualStriker.obj");
    vecPaths.push_back("3D/GalactixRacer.obj");
    vecPaths.push_back("3D/InfraredFurtive.obj");
    vecPaths.push_back("3D/RedFighter.obj");
    vecPaths.push_back("3D/Transtellar.obj");

    vecPaths.push_back("3D/InfraredFurtive.obj");
    vecPaths.push_back("3D/RedFighter.obj");
    vecPaths.push_back("3D/Transtellar.obj");
    int posIndex = 0;

    std::vector<Model3D*> vecModels;
    //new stuff
    std::vector<NetworkModelData> networkModels;
	////////////

    for (std::string path : vecPaths)
    {
        std::vector<GLfloat> fullVertexData = getFullVertexData(path);

        vecModels.push_back(new Model3D(
            //{posIndex, 0, 0},
            { posIndex,0,-10 },
            fullVertexData,
            "Shaders/ship.vert", "Shaders/ship.frag", 0.0f
        ));
        //new stuff
        NetworkModelData networkModel;
        networkModel.modelPath = path;
        networkModel.texturePath = texturePaths[networkModels.size()];

        networkModels.push_back(networkModel);

        posIndex -= 1.f;
        ///////
    }

    std::cout << "Setting Positions!\n";
    //setting the positions of the models
    vecModels[0]->setPosition({ 0,0,-1 });
    vecModels[1]->setPosition({ -3,-2,-5 });
    vecModels[2]->setPosition({ -1,-5,-3 });
    vecModels[3]->setPosition({ 1,-4,-7 });
    vecModels[4]->setPosition({ -1,-3,-6 });
    vecModels[5]->setPosition({ 1,0,-3 });

    vecModels[6]->setPosition({ 0,-3,-6 });
    vecModels[7]->setPosition({ -4,-7,-2 });
    vecModels[8]->setPosition({ 5,0,-10 });
    vecModels[8]->setPosition({ 0,0,-3 });
    // new stuff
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

    networkModels[9].positionX = 0;
    networkModels[9].positionY = 0;
    networkModels[9].positionZ = -3;
    ////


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

        sceneDatas.push_back(
            SceneData("Scene 3", vecModels, brightness)
        );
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
        //textures
    std::vector<GLuint> vecTextures;
    std::vector<const char*> texturePaths;
    texturePaths.push_back("3D/CamoStellarJet.png");
    texturePaths.push_back("3D/MicroRecon.png");
    texturePaths.push_back("3D/DualStriker.png");
    texturePaths.push_back("3D/GalactixRacer.png");
    texturePaths.push_back("3D/InfraredFurtive.png");
    texturePaths.push_back("3D/RedFighter.png");
    texturePaths.push_back("3D/Transtellar.png");

    texturePaths.push_back("3D/DualStriker.png");
    texturePaths.push_back("3D/GalactixRacer.png");
    texturePaths.push_back("3D/InfraredFurtive.png");
    texturePaths.push_back("3D/RedFighter.png");
    texturePaths.push_back("3D/Transtellar.png");

    for (const char* texturePath : texturePaths) {
        vecTextures.push_back(createTexture(texturePath));
    }

    GLuint mainObjTex = createTextureJPG("3D/main_hull_Base_Color.png");
    GLuint normalMainObjTex = createNormTexture("3D/main_hull_Normal_OpenGL.png");


    //getting the paths of obj files
    std::vector<std::string> vecPaths;
    vecPaths.push_back("3D/CamoStellarJet.obj");
    vecPaths.push_back("3D/MicroRecon.obj");
    vecPaths.push_back("3D/DualStriker.obj");
    vecPaths.push_back("3D/GalactixRacer.obj");
    vecPaths.push_back("3D/InfraredFurtive.obj");
    vecPaths.push_back("3D/RedFighter.obj");
    vecPaths.push_back("3D/Transtellar.obj");

    vecPaths.push_back("3D/DualStriker.obj");
    vecPaths.push_back("3D/GalactixRacer.obj");
    vecPaths.push_back("3D/InfraredFurtive.obj");
    vecPaths.push_back("3D/RedFighter.obj");
    vecPaths.push_back("3D/Transtellar.obj");
    int posIndex = 0;

    std::vector<Model3D*> vecModels;
    //new s tuff
    std::vector<NetworkModelData> networkModels;
    ////

    for (std::string path : vecPaths)
    {
        std::vector<GLfloat> fullVertexData = getFullVertexData(path);

        vecModels.push_back(new Model3D(
            //{posIndex, 0, 0},
            { posIndex,0,-10 },
            fullVertexData,
            "Shaders/ship.vert", "Shaders/ship.frag", 0.0f
        ));
        //new stuff
        NetworkModelData networkModel;
        networkModel.modelPath = path;
        networkModel.texturePath = texturePaths[networkModels.size()];
        networkModels.push_back(networkModel);
        ///////


        posIndex -= 1.f;
    }

    std::cout << "Setting Positions!\n";
    //setting the positions of the models
    vecModels[0]->setPosition({ 0,0,-3 });
    vecModels[1]->setPosition({ -2,-3,-7 });
    vecModels[2]->setPosition({ -8,-1,-3 });
    vecModels[3]->setPosition({ 3,-3,-6 });
    vecModels[4]->setPosition({ -1,-7,-3 });
    vecModels[5]->setPosition({ 4,0,-5 });

    vecModels[6]->setPosition({ -5,-5, 0 });
    vecModels[7]->setPosition({ -4,-5,-8 });
    vecModels[8]->setPosition({ 5,7,-10 });
    vecModels[9]->setPosition({ -3,-8,-10 });
    vecModels[10]->setPosition({ 8,0,-9 });
    vecModels[11]->setPosition({ 6,7,-6 });

    //new stuff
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

    networkModels[11].positionX = 6;
    networkModels[11].positionY = 7;
    networkModels[11].positionZ = -6;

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

        sceneDatas.push_back(
            SceneData("Scene 4", vecModels, brightness)
        );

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
        //textures
    std::vector<GLuint> vecTextures;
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
    }

    GLuint mainObjTex = createTextureJPG("3D/main_hull_Base_Color.png");
    GLuint normalMainObjTex = createNormTexture("3D/main_hull_Normal_OpenGL.png");


    //getting the paths of obj files
    std::vector<std::string> vecPaths;
    vecPaths.push_back("3D/CamoStellarJet.obj");
    vecPaths.push_back("3D/MicroRecon.obj");
    vecPaths.push_back("3D/DualStriker.obj");
    vecPaths.push_back("3D/GalactixRacer.obj");
    vecPaths.push_back("3D/InfraredFurtive.obj");
    vecPaths.push_back("3D/RedFighter.obj");
    vecPaths.push_back("3D/Transtellar.obj");
    int posIndex = 0;

    std::vector<Model3D*> vecModels;
    //new stuff
    std::vector<NetworkModelData> networkModels;
    /////

    for (std::string path : vecPaths)
    {
        std::vector<GLfloat> fullVertexData = getFullVertexData(path);

        vecModels.push_back(new Model3D(
            //{posIndex, 0, 0},
            { posIndex,0,-10 },
            fullVertexData,
            "Shaders/ship.vert", "Shaders/ship.frag", 0.0f
        ));

        NetworkModelData networkModel;
        networkModel.modelPath = path;
        networkModel.texturePath = texturePaths[networkModels.size()];
        networkModels.push_back(networkModel);

        posIndex -= 1.f;
    }

    std::cout << "Setting Positions!\n";
    //setting the positions of the models
    vecModels[0]->setPosition({ 0,0,-5 });
    vecModels[1]->setPosition({ -5,-5,-10 });
    vecModels[2]->setPosition({ -8,-5,-10 });
    vecModels[3]->setPosition({ 5,-10,-15 });
    vecModels[4]->setPosition({ -3,-15,-20 });
    vecModels[5]->setPosition({ 8,0,-20 });


    // new stuff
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

        sceneDatas.push_back(
            SceneData("Scene 5", vecModels, brightness)
        );
        // new stuff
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
