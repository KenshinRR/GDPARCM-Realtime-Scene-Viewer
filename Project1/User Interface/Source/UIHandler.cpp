#include "../Include/UIHandler.h"
#include "../Include/UI.h"

#include "../Include/CenterProgressBar.h"
#include "../Include/SceneBarUI.h"

UIHandler::UIHandler(GLFWwindow* window, NetworkProgress& networkProgress) {
    IMGUISetUp(window);

    CenterProgressBar* bar = new CenterProgressBar(networkProgress);
    _uiList.push_back(bar);

    SceneBarUI* ui = new SceneBarUI(networkProgress);
	_sceneBarUI = ui;
    ui->assignCenterProgressBar(bar);
    _uiList.push_back(ui);
}

UIHandler::~UIHandler() {
	for (UI* ui : _uiList) {
		delete ui;
	}

	_uiList.clear();
}

void UIHandler::IMGUISetUp(GLFWwindow* window) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    (void)io;

    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init();
}

void UIHandler::Draw() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

	ImGuiIO& io = ImGui::GetIO();
	float x = 10.0f;
	float y = io.DisplaySize.y - 10.0f;

	ImGui::SetNextWindowPos(ImVec2(x,y),
		ImGuiCond_Always,
		ImVec2(0.0f, 1.0f)
	);

	ImGui::Begin("FPS", nullptr,
		ImGuiWindowFlags_NoTitleBar |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoCollapse |
		ImGuiWindowFlags_NoSavedSettings | 
		ImGuiWindowFlags_AlwaysAutoResize
	);

	ImGui::Text("FPS: %d", _fps);

	ImGui::End();

	for (auto ui : _uiList) {
		ui->draw();
	}

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void UIHandler::ShutDown() {
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();

	ImGui::DestroyContext();
}

void UIHandler::setFPS(int fps) {
	_fps = fps;
}

