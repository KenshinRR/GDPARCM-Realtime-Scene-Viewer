#pragma once
class SceneManager
{
public:
    static SceneManager& getInstance();

    void setScene(int sceneNumber);
    int getScene();
private:
    SceneManager();
    ~SceneManager();

    SceneManager(const SceneManager&) = delete;
    SceneManager& operator=(const SceneManager&) = delete;
public:

    int sceneToShow = 0;
};

