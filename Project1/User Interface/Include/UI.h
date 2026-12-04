#pragma once
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

class UI {
public:
	UI();
	virtual ~UI();
public:
	virtual void draw() = 0;
};

