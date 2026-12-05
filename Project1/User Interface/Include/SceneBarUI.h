#pragma once
#include "UI.h"
#include <string>
#include <vector>
#include "../../../Common/NetworkProgress.h"

#define VIEW_ALL 5
#define VIEW_NONE -1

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
private:
    void sceneRenderButton(int sceneIndex, Scene& scene, ImVec2 thumbnailSize);
    void sceneProgressBar(int sceneIndex, Scene& scene, ImVec2 thumbnailSize);
    void SceneLoadToggle(int sceneIndex, Scene& scene, ImVec2 thumbnailSize);

    void sceneLoadedIndicator(int sceneIndex, Scene& scene);

    void unloadScene(int sceneIndex, Scene& scene);
    void loadScene(int sceneIndex, Scene& scene);

    void unrenderScene(int sceneIndex, Scene& scene);
    void renderScene(int sceneIndex, Scene& scene);

    void showLargeProgressBar(int sceneIndex, Scene& scene, ImVec2 thumbnailSize);
    //void showLargeProgressBarForAll(Scene[] scene, ImVec2 thumbnailSize);
private:
    std::vector<Scene> _scenes;
    int _activeScene = -1;
    int _pendingScene = -1;

    NetworkProgress& _networkProgress;

    static unsigned int LoadTexture(const std::string& path);
};

