#pragma once
#include "UI.h"
#include "../../../Common/NetworkProgress.h"

enum class ProgressMode {
	NONE,
	SINGLE_SCENE,
	ALL_SCENES
};

class CenterProgressBar : public UI{
public:
	CenterProgressBar(const NetworkProgress& progress);
	~CenterProgressBar();
public:
	void draw() override;
public:
	void singleScene(int sceneIndex);
	void allScenes();
	void hide();
private:
	void drawSingleBar();
	void drawSummary();
private:
	ProgressMode _mode = ProgressMode::NONE;
	const NetworkProgress& _networkProgress;

	int _selectedScene = -1;
	bool _isActive = false;
};

