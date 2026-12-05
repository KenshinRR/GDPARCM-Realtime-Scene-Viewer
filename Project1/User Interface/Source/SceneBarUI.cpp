#include "../Include/SceneBarUI.h"
#include <glad/glad.h>   
#include <iostream>

#include "../../stb_image.h"

SceneBarUI::SceneBarUI(NetworkProgress& progress) : _networkProgress(progress) {
	// images to be changed to screenshot/preview of the scene
	const char* paths[] = {
		"Assets/AemeathGame.gif",
		"Assets/CartethyiaPuppet.gif",
		"Assets/MornyeThinking.gif",
		"Assets/Elis.png",
		"Assets/PhrolovaFacepalm.gif"
	};

	for (int i = 0; i < progress.scenes.size(); i++) {
		TestScene s;
		s.name = "Scene " + std::to_string(i + 1);
		s.sceneID = i + 1;
		s.thumbnailTexture = LoadTexture(paths[i]);
		s.sceneLoaded = false;
		s.progress = (i+1) / 5.0f;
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
		TestScene& s = _scenes[i];
		ImGui::PushID(i);
		ImGui::BeginGroup();

		ImVec2 pos = ImGui::GetCursorPos();

		if (s.thumbnailTexture != 0) {
			if (ImGui::ImageButton("thumb", (ImTextureID)(intptr_t)s.thumbnailTexture, thumbnailSize,
				ImVec2(0, 1), ImVec2(1, 0))){ 
				_activeScene = i;
				s.sceneLoaded = true;
			}
		}
		else {
			if (ImGui::Button(s.name.c_str(), ImVec2(thumbnailSize.x + 8, thumbnailSize.y + 8))) {
				_activeScene = i;
				s.sceneLoaded = true;
			}
		}

		if (i == _activeScene || (_activeScene == VIEW_ALL && s.sceneLoaded)) {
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

		SceneProgress& sceneProgress = _networkProgress.scenes[i];

		uint32_t received = sceneProgress.bytesReceived.load();
		uint32_t total = sceneProgress.totalBytes.load();

		bool completed = sceneProgress.completed.load();
		bool failed = sceneProgress.failed.load();

		float progress = 0.0f;

		if (total > 0) {
			progress = static_cast<float>(received) /
				static_cast<float>(total);
		}

		if (completed) {
			progress = 1.0f;
		}

		ImGui::PushStyleColor(ImGuiCol_PlotHistogram, IM_COL32(120, 200, 60, 255));
		ImGui::ProgressBar(progress, ImVec2(thumbnailSize.x + 8, 8), "");
		ImGui::PopStyleColor();

		if (failed) {
			ImGui::Text("Loading failed.");
		}
		else if (completed) {
			ImGui::Text("Loading Complete.");
		}
		else if (total > 0 ) {
			ImGui::Text("%u / %u bytes", received, total);
		}

		if (ImGui::Button("X", ImVec2(thumbnailSize.x + 8, 0))) {
			if (i == _activeScene || _activeScene == VIEW_ALL) {
				std::cout << "Unload";
				s.sceneLoaded = false;

				if (i == _activeScene) {
					_activeScene = -1;
				}
			}
		}

		ImGui::EndGroup();
		ImGui::PopID();
		ImGui::SameLine(0, 20);
	}

	if (ImGui::Button("View All", ImVec2(thumbnailSize.x + 8, thumbnailSize.y + 8))) {
		_activeScene = VIEW_ALL;
		for (auto& scene : _scenes) {
			scene.sceneLoaded = true;

		}
		std::cout << "Loaded all scenes\n";
	}

	ImGui::End();
}

unsigned int SceneBarUI::LoadTexture(const std::string& path) {
	int w, h, channels;
	unsigned char* data = stbi_load(path.c_str(), &w, &h, &channels, 4);
	if (!data) {
		std::cout << "Failed to load scene prevew: " << path << "\n";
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
