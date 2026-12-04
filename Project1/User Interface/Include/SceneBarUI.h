#pragma once
#include "UI.h"
#include <string>
#include <vector>

struct TestScene {
    std::string name;
    unsigned int thumbnailTexture = 0;
};

class SceneBarUI : public UI {
public:
	SceneBarUI();
	~SceneBarUI();
public:
	void draw() override;
private:
    std::vector<TestScene> _scenes;
    int _activeScene = 0;

    static unsigned int LoadTexture(const std::string& path);
};

