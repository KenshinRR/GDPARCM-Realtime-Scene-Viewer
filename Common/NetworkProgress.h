#pragma once

#include <atomic>
#include <array>
#include <cstdint>

constexpr size_t SCENE_COUNT = 5;

struct SceneProgress {
	std::atomic<uint32_t> bytesReceived{ 0 };
	std::atomic<uint32_t> totalBytes { 0 };

	std::atomic<bool> completed{ false };
	std::atomic<bool> failed{ false };
};

struct NetworkProgress
{
	std::array<SceneProgress, SCENE_COUNT> scenes;
};