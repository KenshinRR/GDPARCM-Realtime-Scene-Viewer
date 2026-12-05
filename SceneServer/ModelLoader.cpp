#include "ModelLoader.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define TINYOBJLOADER_IMPLEMENTATION
#include "tiny_obj_loader.h"

GLuint ModelLoader::createTexture(const char* fileName)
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

GLuint ModelLoader::createTextureJPG(const char* fileName)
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

GLuint ModelLoader::createNormTexture(const char* fileName)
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

std::vector<GLfloat> ModelLoader::getFullVertexData(std::string fileName)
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
    /*std::vector<glm::vec3> tangents;
    std::vector<glm::vec3> bitangents;*/

    std::vector<GLfloat> fullVertexData;

    for (const auto& shape : shapes)
    {
        for (size_t i = 0; i < shape.mesh.indices.size(); ++i)
        {
            tinyobj::index_t index = shape.mesh.indices[i];

            //-------------------
            // POSITION
            //-------------------
            fullVertexData.push_back(
                attributes.vertices[index.vertex_index * 3 + 0]
            );

            fullVertexData.push_back(
                attributes.vertices[index.vertex_index * 3 + 1]
            );

            fullVertexData.push_back(
                attributes.vertices[index.vertex_index * 3 + 2]
            );

            //-------------------
            // NORMAL
            //-------------------
            if (index.normal_index >= 0)
            {
                fullVertexData.push_back(
                    attributes.normals[index.normal_index * 3 + 0]
                );

                fullVertexData.push_back(
                    attributes.normals[index.normal_index * 3 + 1]
                );

                fullVertexData.push_back(
                    attributes.normals[index.normal_index * 3 + 2]
                );
            }
            else
            {
                fullVertexData.push_back(0.0f);
                fullVertexData.push_back(0.0f);
                fullVertexData.push_back(0.0f);
            }

            //-------------------
            // TEXCOORD
            //-------------------
            if (index.texcoord_index >= 0)
            {
                fullVertexData.push_back(
                    attributes.texcoords[index.texcoord_index * 2 + 0]
                );

                fullVertexData.push_back(
                    attributes.texcoords[index.texcoord_index * 2 + 1]
                );
            }
            else
            {
                // default UV
                fullVertexData.push_back(0.0f);
                fullVertexData.push_back(0.0f);
            }
        }
    }

    return fullVertexData;
}

void ModelLoader::LoadModels()
{
    stbi_set_flip_vertically_on_load(true);

    std::cout << "Loading Models To Server!\n";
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
    vecPaths.push_back("3D/RedFighter.obj"); // 6
    vecPaths.push_back("3D/Transtellar.obj"); // 7

    vecPaths.push_back("3D/armadillo.obj");
    vecPaths.push_back("3D/teapot.obj");
    vecPaths.push_back("3D/statue.obj");
    vecPaths.push_back("3D/bunny.obj"); // 11

    for (std::string path : vecPaths)
    {
        std::vector<GLfloat> fullVertexData = getFullVertexData(path);

        models.push_back(new Model3D(
            { 0, 0, 0 },
            fullVertexData,
            "Shaders/ship.vert", "Shaders/ship.frag", 0.0f
        ));
    }
}
