#include "SceneManager.h"
#include <iostream>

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
	int index = 0;
	for(bool state : sceneLoadState) {
		
		index++;
		if (!state)
			return false;
	}

	return true;
}

void SceneManager::setLoadAll(bool cond)
{
	this->loadAll = cond;
}

bool SceneManager::getLoadAll()
{
	return this->loadAll;
}

void SceneManager::setShouldRender(bool cond)
{
	this->shouldRender = cond;
}

bool SceneManager::getShouldRender()
{
	return this->shouldRender;
}


