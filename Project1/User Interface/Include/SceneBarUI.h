#pragma once
#include "UI.h"
#include <string>
#include <vector>
#include <functional>
#include "../../../Common/NetworkProgress.h"

#define VIEW_ALL 5
#define VIEW_NONE -1

class CenterProgressBar;

struct Scene {
    std::string name;
    int sceneID;
    unsigned int thumbnailTexture = 0;
    float progress = 0.0f;
    bool sceneLoaded = false;
    bool sceneRendered = false;
};

class SceneBarUI : public UI {
public:
    SceneBarUI(NetworkProgress& progress);
    ~SceneBarUI();
public:
    void draw() override;

    void assignCenterProgressBar(CenterProgressBar* bar);

    void setOnUnloadScene(std::function<void(int)> unload);
    void setOnLoadScene(std::function<void(int)> load);
private:
    void sceneRenderButton(int sceneIndex, Scene& scene, ImVec2 thumbnailSize);
    void sceneProgressBar(int sceneIndex, Scene& scene, ImVec2 thumbnailSize);
    void sceneLoadToggle(int sceneIndex, Scene& scene, ImVec2 thumbnailSize);

    void sceneLoadedIndicator(int sceneIndex, Scene& scene);

    void unloadScene(int sceneIndex, Scene& scene);
    void loadScene(int sceneIndex, Scene& scene);

    void unrenderScene();
    void renderScene(int sceneIndex, Scene& scene);
    void renderAllScenes();

    void checkPendingScene();
    void checkPendingViewAll();

    bool allScenesLoaded();
private:
    std::vector<Scene> _scenes;
    int _activeScene = -1;
    int _pendingScene = -1;

    bool _pendingAll = false;

    NetworkProgress& _networkProgress;
    CenterProgressBar* _centerProgressBar;

    std::function<void(int)> _onUnloadScene;
    std::function<void(int)> _onLoadScene;

    static unsigned int LoadTexture(const std::string& path);
};