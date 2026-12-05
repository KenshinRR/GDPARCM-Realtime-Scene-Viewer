#pragma once
#include "UI.h"
#include <string>
#include <vector>
#include "../../../Common/NetworkProgress.h"

#define VIEW_ALL 5

#define VIEW_ALL 5

struct TestScene {
    std::string name;
    int sceneID;
    unsigned int thumbnailTexture = 0;
    float progress = 0.0f;
    bool sceneLoaded = false;
};

class SceneBarUI : public UI {
public:
	SceneBarUI(NetworkProgress& progress);
	~SceneBarUI();
public:
    void draw() override;
private:
    std::vector<TestScene> _scenes;
    int _activeScene = -1;

    NetworkProgress& _networkProgress;

    static unsigned int LoadTexture(const std::string& path);
};

