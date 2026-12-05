#include "SceneManager.h"


SceneManager::SceneManager()
{
}

SceneManager::~SceneManager()
{
}

SceneManager& SceneManager::getInstance()
{
    static SceneManager instance;
    return instance;
}
void SceneManager::setScene(int sceneNumber)
{
	this->sceneToShow = sceneNumber;
}

int SceneManager::getScene()
{
	return this->sceneToShow;
}
