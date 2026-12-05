#include "SceneManager.h"


SceneManager::SceneManager() : sceneLoadState(5, false)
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

void SceneManager::setSceneLoadState(bool state, int sceneNumber)
{
	sceneLoadState[sceneNumber] = state;
}

bool SceneManager::getSceneLoadState(int sceneNumber)
{
	return sceneLoadState[sceneNumber];
}

bool SceneManager::checkAllScenes()
{
	bool result = true;
	for(bool state : sceneLoadState) {
		if (!state)
			result = false;
	}

	return result;
}

void SceneManager::setLoadAll(bool cond)
{
	this->loadAll = cond;
}

bool SceneManager::getLoadAll()
{
	return this->loadAll;
}


