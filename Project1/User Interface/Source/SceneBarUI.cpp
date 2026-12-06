#include "../Include/SceneBarUI.h"
#include <glad/glad.h>   
#include <iostream>

#include "../../stb_image.h"

#include "../Include/CenterProgressBar.h"
#include "../../SceneManager.h"

SceneBarUI::SceneBarUI(NetworkProgress& progress) : _networkProgress(progress) {
	// images to be changed to screenshot/preview of the scene
	const char* paths[] = {
		"Assets/Scene_1_Thumbnail.png",
		"Assets/Scene_2_Thumbnail.png",
		"Assets/Scene_3_Thumbnail.png",
		"Assets/Scene_4_Thumbnail.png",
		"Assets/Scene_5_Thumbnail.png"
	};

	for (int i = 0; i < progress.scenes.size(); i++) {
		Scene s;
		s.name = "Scene " + std::to_string(i + 1);
		s.sceneID = i + 1;
		s.thumbnailTexture = LoadTexture(paths[i]);
		s.sceneLoaded = false;
		s.progress = 0.0f;
		_scenes.push_back(s);
	}
}

SceneBarUI::~SceneBarUI() {

}

void SceneBarUI::draw() {
	ImGui::SetNextWindowPos(ImVec2(0, 0));
	ImGui::SetNextWindowSize(ImVec2(ImGui::GetIO().DisplaySize.x, 200));

	ImGui::Begin("Scene", nullptr,
		ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBackground);

	const ImVec2 thumbnailSize(120, 90);

	for (int i = 0; i < (int)_scenes.size(); i++) {
		Scene& s = _scenes[i];
		ImGui::PushID(i);
		ImGui::BeginGroup();

		ImVec2 pos = ImGui::GetCursorPos();

		// scene preview button
		sceneRenderButton(i, s, thumbnailSize);

		// puts border/highlights on the scene that was selected
		sceneLoadedIndicator(i, s);

		// progress bar
		sceneProgressBar(i, s, thumbnailSize);

		// for unload and load scene button
		sceneLoadToggle(i, s, thumbnailSize);

		ImGui::EndGroup();
		ImGui::PopID();
		ImGui::SameLine(0, 20);
	}

	if (ImGui::Button("View All", ImVec2(thumbnailSize.x + 8, thumbnailSize.y + 8))) {
		_pendingScene = -1;
		_pendingAll = true;
		_centerProgressBar->hide();

		SceneManager::getInstance().setLoadAll(true);
		SceneManager::getInstance().setShouldRender(true);
		_centerProgressBar->allScenes();

	}

	checkPendingScene();
	checkPendingViewAll();
	ImGui::End();
}

void SceneBarUI::assignCenterProgressBar(CenterProgressBar* bar) {
	_centerProgressBar = bar;
}

void SceneBarUI::setOnUnloadScene(std::function<void(int)> unload) {
	_onUnloadScene = unload;
}

void SceneBarUI::setOnLoadScene(std::function<void(int)> load) {
	_onLoadScene = load;
}

void SceneBarUI::sceneRenderButton(int sceneIndex, Scene& scene, ImVec2 thumbnailSize) {
	// click image/thumbnail to render scene
	if (ImGui::ImageButton("thumb", (ImTextureID)(intptr_t)scene.thumbnailTexture, thumbnailSize,
		ImVec2(0, 1), ImVec2(1, 0))) {

		_pendingScene = -1;
		_pendingAll = false;
		_centerProgressBar->hide();

		if (!scene.sceneLoaded) {
			unrenderScene();
			renderScene(sceneIndex, scene);
			_pendingScene = sceneIndex;
			_centerProgressBar->singleScene(sceneIndex);
			SceneManager::getInstance().setScene(sceneIndex);
			SceneManager::getInstance().setShouldRender(true);
			SceneManager::getInstance().setLoadAll(false);

			if (_networkProgress.scenes[sceneIndex].downloading.load()) {
				_pendingScene = sceneIndex;
				_centerProgressBar->singleScene(sceneIndex);
			}
			return;
		}

		if (_activeScene == VIEW_ALL) {
			unrenderScene();
			renderScene(sceneIndex, scene);
			SceneManager::getInstance().setScene(sceneIndex);
			SceneManager::getInstance().setLoadAll(false);
			SceneManager::getInstance().setShouldRender(true);
			return;
		}

		if (!scene.sceneRendered) {
			// unrender current rendered scene if there are any
			unrenderScene();
			renderScene(sceneIndex, scene);
			SceneManager::getInstance().setScene(sceneIndex);
			SceneManager::getInstance().setLoadAll(false);
			SceneManager::getInstance().setShouldRender(true);
			return;
		}

		//if (scene.sceneRendered) {
		//	unrenderScene();
		//	
		//	return;
		//}
	}
}

void SceneBarUI::sceneProgressBar(int sceneIndex, Scene& scene, ImVec2 thumbnailSize) {

	SceneProgress& sceneProgress = _networkProgress.scenes[sceneIndex];

	// get total and current bytes to update the progress bar
	uint32_t received = sceneProgress.bytesReceived.load();
	uint32_t total = sceneProgress.totalBytes.load();

	// check if the loading is completed or failed
	bool completed = sceneProgress.completed.load();
	bool failed = sceneProgress.failed.load();

	// updates the progress bar
	if (total > 0) {
		scene.progress = static_cast<float>(received) /
			static_cast<float>(total);
	}

	// sets it to full bar
	if (completed) {
		scene.progress = 1.0f;
		scene.sceneLoaded = true;
		SceneManager::getInstance().setSceneLoadState(true, sceneIndex);
	}

	ImGui::PushStyleColor(ImGuiCol_PlotHistogram, IM_COL32(120, 200, 60, 255));
	ImGui::ProgressBar(scene.progress, ImVec2(thumbnailSize.x + 8, 8), "");
	ImGui::PopStyleColor();

	// progress bar text
	if (failed) {
		ImGui::Text("Loading failed.");
		scene.sceneLoaded = false;
	}
	else if (completed) {
		ImGui::Text("Loading Complete.");
	}
	else if (total > 0) {
		
	}
}

void SceneBarUI::sceneLoadToggle(int sceneIndex, Scene& scene, ImVec2 thumbnailSize) {

	SceneProgress& progress = _networkProgress.scenes[sceneIndex];

	if (scene.sceneLoaded) {
		if (ImGui::Button("X", ImVec2(thumbnailSize.x + 8, 0))) {

			//unrenderScene();
			unloadScene(sceneIndex, scene);

			// for when the user selected only one scene, it will change _activeScene to -1 which is NONE
			if (sceneIndex == _activeScene) {
				_activeScene = VIEW_NONE;
			}
		}
	}
	else if (progress.downloading.load()) {
		ImGui::BeginDisabled();
		ImGui::Button("Downloading. . .", ImVec2(thumbnailSize.x + 8, 0));
		ImGui::EndDisabled();
	}
	else {
		if (ImGui::Button("Load Scene", ImVec2(thumbnailSize.x + 8, 0))) {
			loadScene(sceneIndex, scene);
		}
	}
}

void SceneBarUI::sceneLoadedIndicator(int sceneIndex, Scene& scene) {
	if (scene.sceneRendered) {
		ImVec2 min = ImGui::GetItemRectMin();
		ImVec2 max = ImGui::GetItemRectMax();

		ImGui::GetWindowDrawList()->AddRect(
			ImVec2(min.x, min.y),
			ImVec2(max.x, max.y),
			IM_COL32(0, 200, 80, 255),
			4.0f,
			3.0f
		);
	}
}

void SceneBarUI::unloadScene(int sceneIndex, Scene& scene) {
	SceneProgress& sceneProgress = _networkProgress.scenes[sceneIndex];

	std::cout << "Unload Scene " + sceneIndex << std::endl;
	scene.sceneLoaded = false;
	scene.sceneRendered = false;
	scene.progress = 0;

	// reset info on that specific scene
	sceneProgress.bytesReceived.store(0);
	sceneProgress.totalBytes.store(0);
	sceneProgress.failed.store(false);
	sceneProgress.completed.store(false);
	SceneManager::getInstance().setSceneLoadState(false, sceneIndex);
	if(SceneManager::getInstance().getScene() == sceneIndex)
		SceneManager::getInstance().setShouldRender(false);
	//SceneManager::getInstance().setScene(0);

	if (_onUnloadScene) {
		_onUnloadScene(sceneIndex);
	}
}

void SceneBarUI::loadScene(int sceneIndex, Scene& scene) {
	/*TEMPORARY*/
	std::cout << "Load Scene " + sceneIndex + 1 << std::endl;;

	SceneProgress& sceneProgress = _networkProgress.scenes[sceneIndex];

	scene.sceneLoaded = false;
	scene.sceneRendered = false;
	scene.progress = 0.0f;
	SceneManager::getInstance().setSceneLoadState(false, sceneIndex);

	if (_onLoadScene) {
		_onLoadScene(sceneIndex);
	}
}

void SceneBarUI::unrenderScene() {
	for (Scene& scene : _scenes) {
		scene.sceneRendered = false;
	}
}

void SceneBarUI::renderScene(int sceneIndex, Scene& scene) {
	std::cout << "Render Scene " + sceneIndex + 1 << std::endl;
	_activeScene = sceneIndex;
	scene.sceneRendered = true;
}

void SceneBarUI::renderAllScenes() {
	_activeScene = VIEW_ALL;

	for (Scene& scene : _scenes) {
		scene.sceneRendered = scene.sceneLoaded;
	}
	

	std::cout << "Rendering all scenes" << std::endl;
}

void SceneBarUI::checkPendingScene() {
	if (_pendingScene == -1) {
		return;
	}

	SceneProgress& sceneProgress = _networkProgress.scenes[_pendingScene];

	if (sceneProgress.failed.load()) {
		_pendingScene = -1;
		_centerProgressBar->hide();
		std::cout << "Failed to load scene." << std::endl;
		return;
	}

	if (!sceneProgress.completed.load()) {
		return;
	}

	Scene& scene = _scenes[_pendingScene];

	scene.sceneLoaded = true;
	scene.progress = 1.0f;

	

	_centerProgressBar->hide();

	unrenderScene();
	renderScene(_pendingScene, scene);

	_pendingScene = -1;
}

void SceneBarUI::checkPendingViewAll() {
	if (!_pendingAll) {
		return;
	}

	if (!allScenesLoaded()) {
		return;
	}

	_pendingAll = false;

	_centerProgressBar->hide();
	renderAllScenes();
}

bool SceneBarUI::allScenesLoaded() {
	for (const Scene& scene : _scenes) {
		if (!scene.sceneLoaded) {
			return false;
		}
	}

	return !_scenes.empty();
}

unsigned int SceneBarUI::LoadTexture(const std::string& path) {
	int w, h, channels;
	unsigned char* data = stbi_load(path.c_str(), &w, &h, &channels, 4);
	if (!data) {
		std::cout << "Failed to load scene prevew: " << path << std::endl;;
		return 0;
	}

	unsigned int tex;
	glGenTextures(1, &tex);
	glBindTexture(GL_TEXTURE_2D, tex);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);

	stbi_image_free(data);
	return tex;
}