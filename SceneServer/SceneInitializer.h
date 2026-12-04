#pragma once
#include "Model3D.h"


class SceneInitializer
{
public:
	//Vector for holding the Models
	std::vector<Model3D*> vecModels;

private:
	GLuint createTexture(const char* fileName);
	GLuint createTextureJPG(const char* fileName);
	GLuint createNormTexture(const char* fileName);
	std::vector<GLfloat> getFullVertexData(std::string fileName);
	std::vector<GLuint> createVAOandVBO(std::vector<GLfloat> fullVertexData);

public:
	void InitializeContext();
	void InitializeScene();
};

