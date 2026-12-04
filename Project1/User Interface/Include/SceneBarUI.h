#pragma once
#include "UI.h"
#include <string>
#include <vector>

#define VIEW_ALL 5

struct TestScene {
    std::string name;
    unsigned int thumbnailTexture = 0;
    float progress = 0.0f;
    bool sceneLoaded = false;
};

class SceneBarUI : public UI {
public:
	SceneBarUI();
	~SceneBarUI();
public:
	void draw() override;
private:
    std::vector<TestScene> _scenes;
    int _activeScene = -1;

    static unsigned int LoadTexture(const std::string& path);
};

