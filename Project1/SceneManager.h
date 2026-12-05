#pragma once
#include <vector>
class SceneManager
{
public:
    static SceneManager& getInstance();

    void setScene(int sceneNumber);
    int getScene();

    void setSceneLoadState(bool state,int sceneNumber);
    bool getSceneLoadState(int sceneNumber);

    bool checkAllScenes();
    void setLoadAll(bool cond);
    bool getLoadAll();
private:
    SceneManager();
    ~SceneManager();

    SceneManager(const SceneManager&) = delete;
    SceneManager& operator=(const SceneManager&) = delete;
public:
    std::vector<bool> sceneLoadState;
    int sceneToShow = 0;
    bool loadAll = false;
};

