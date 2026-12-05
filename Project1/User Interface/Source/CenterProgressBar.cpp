#include "../Include/CenterProgressBar.h"
#include <string>
#include <iostream>

CenterProgressBar::CenterProgressBar(const NetworkProgress& progress) : _networkProgress(progress) {

}

CenterProgressBar::~CenterProgressBar() {

}

void CenterProgressBar::draw() {
	if (_mode == ProgressMode::NONE) {
		return;
	}

	ImGuiIO& io = ImGui::GetIO();

	ImGui::SetNextWindowPos(
		ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f),
		ImGuiCond_Always,
		ImVec2(0.5f, 0.5f)
	);

	ImGui::SetNextWindowSize(ImVec2(420, 150), ImGuiCond_Always);

	ImGui::Begin("Center Progress", nullptr,
		ImGuiWindowFlags_NoTitleBar |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoCollapse |
		ImGuiWindowFlags_NoSavedSettings);

	if (_mode == ProgressMode::SINGLE_SCENE) {
		drawSingleBar();
	}
	else if (_mode == ProgressMode::ALL_SCENES) {
		drawSummary();
	}

	ImGui::End();
}

void CenterProgressBar::singleScene(int sceneIndex) {
	if (sceneIndex < 0 || sceneIndex >= SCENE_COUNT) {
		return;
	}

	_selectedScene = sceneIndex;	
	_mode = ProgressMode::SINGLE_SCENE;
}

void CenterProgressBar::allScenes() {
	_mode = ProgressMode::ALL_SCENES;
}

void CenterProgressBar::hide() {
	_isActive = !_isActive;

	_mode = ProgressMode::NONE;

	if (!_isActive) {
		
	}
}

void CenterProgressBar::drawSingleBar() {
	const SceneProgress& sceneProgress = _networkProgress.scenes[_selectedScene];

	// get total and current bytes to update the progress bar
	uint32_t received = sceneProgress.bytesReceived.load();
	uint32_t total = sceneProgress.totalBytes.load();

	// check if the loading is completed or failed
	bool completed = sceneProgress.completed.load();
	bool failed = sceneProgress.failed.load();

	float progress = 0.0f;

	// updates the progress bar
	if (total > 0) {
		progress = static_cast<float>(received) /
			static_cast<float>(total);
	}

	// sets it to full bar
	if (completed) {
		progress = 1.0f;
	}

	ImGui::Text("Loading Scene %d: %d%%", _selectedScene + 1, (static_cast<int>(progress * 100.0f)));

	ImGui::Spacing();

	ImGui::PushStyleColor(ImGuiCol_PlotHistogram, IM_COL32(120, 200, 60, 255));
	ImGui::ProgressBar(progress, ImVec2(-1,-1), "");
	ImGui::PopStyleColor();
}

void CenterProgressBar::drawSummary() {
	//std::cout << "Pending View All" << std::endl;

	float totalProgress = 0.0f;
	int completedScenes = 0;
	
	for (int i = 0; i < SCENE_COUNT; i++) {
		const SceneProgress& sceneProgress = _networkProgress.scenes[i];

		// get total and current bytes to update the progress bar
		uint32_t received = sceneProgress.bytesReceived.load();
		uint32_t total = sceneProgress.totalBytes.load();

		// check if the loading is completed or failed
		bool completed = sceneProgress.completed.load();
		bool failed = sceneProgress.failed.load();

		float progress = 0.0f;

		// updates the progress bar
		if (total > 0) {
			progress = static_cast<float>(received) /
				static_cast<float>(total);
		}

		// sets it to full bar
		if (completed) {
			progress = 1.0f;
			completedScenes++;
		}

		totalProgress += progress;
	}

	float overallProgress = totalProgress / SCENE_COUNT;

	ImGui::Text("Loading All Scenes: %d%%", (static_cast<int>(overallProgress * 100.0f)));

	ImGui::Spacing();

	ImGui::PushStyleColor(ImGuiCol_PlotHistogram, IM_COL32(120, 200, 60, 255));
	ImGui::ProgressBar(overallProgress, ImVec2(-1, -1), "");
	ImGui::PopStyleColor();
}
