#pragma once

#include <atomic>
#include <array>
#include <cstdint>

constexpr size_t SCENE_COUNT = 5;
constexpr size_t MODEL_OBJECT_COUNT = 11;

struct SceneProgress {
	std::atomic<uint32_t> bytesReceived { 0 };
	std::atomic<uint32_t> totalBytes { 0 };

	std::atomic<bool> completed { false };
	std::atomic<bool> failed { false };
	std::atomic<bool> downloading { false };
};

struct NetworkProgress
{
	std::array<SceneProgress, SCENE_COUNT> scenes;
	std::array<SceneProgress, MODEL_OBJECT_COUNT> models;
};