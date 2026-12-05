#pragma once
#include "UI.h"
#include "../../../Common/NetworkProgress.h"

class CenterProgressBar : public UI{
public:
	CenterProgressBar(const NetworkProgress& progress);
	~CenterProgressBar();
public:
	void draw() override;
public:
	void singleScene(int sceneIndex);
	void allScenes();
private:

	const NetworkProgress& _networkProgress;
};

