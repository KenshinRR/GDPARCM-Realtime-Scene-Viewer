#pragma once
#include "Model3D.h"
#include "SceneData.hpp"

#include <mutex>
#include <thread>

class SceneInitializer
{
public:
	//Vector for holding the Models
	std::vector<Model3D*> vecModels;

	std::vector<SceneData> sceneDatas;

	std::mutex mtx;
	std::thread worker;

	bool running = true;

private:
	GLuint createTexture(const char* fileName);
	GLuint createTextureJPG(const char* fileName);
	GLuint createNormTexture(const char* fileName);
	std::vector<GLfloat> getFullVertexData(std::string fileName);
	std::vector<GLuint> createVAOandVBO(std::vector<GLfloat> fullVertexData);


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

