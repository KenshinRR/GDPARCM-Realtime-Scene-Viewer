#pragma once
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include "../../../Common/NetworkProgress.h"
#include "../Include/SceneBarUI.h"
#include <vector>

class UI;

class UIHandler {
public:
	UIHandler(GLFWwindow* window, NetworkProgress& networkProgress);
	~UIHandler();
private:
	void IMGUISetUp(GLFWwindow* window);
public:
	void Draw();
	void ShutDown();
	void setFPS(int fps);

	SceneBarUI* getSceneBarUI() { return _sceneBarUI;  }
private:
	std::vector<UI*> _uiList;

	SceneBarUI* _sceneBarUI;
	int _fps = 0;
};

