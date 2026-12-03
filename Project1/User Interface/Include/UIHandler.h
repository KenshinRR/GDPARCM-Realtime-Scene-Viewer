#pragma once
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <vector>

class UI;

class UIHandler {
public:
	UIHandler(GLFWwindow* window);
	~UIHandler();
private:
	void IMGUISetUp(GLFWwindow* window);
public:
	void Draw();
	void ShutDown();
private:
	std::vector<UI*> _uiList;
};

