#include "../Include/UIHandler.h"
#include "../Include/UI.h"

#include "../Include/CenterProgressBar.h"
#include "../Include/SceneBarUI.h"

UIHandler::UIHandler(GLFWwindow* window, NetworkProgress& networkProgress) {
    IMGUISetUp(window);

    CenterProgressBar* bar = new CenterProgressBar(networkProgress);
    _uiList.push_back(bar);

    SceneBarUI* ui = new SceneBarUI(networkProgress);
    ui->assignCenterProgressBar(bar);
    _uiList.push_back(ui);
}

UIHandler::~UIHandler() {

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