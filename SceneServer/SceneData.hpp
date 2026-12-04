#include <vector>

#include "Model3D.h"

class SceneData
{
private:
	std::vector<Model3D*> sceneModels;
	float scene_brightness;

public:
	SceneData(
		std::vector<Model3D*> _sceneModels,
		float _scene_brightness
	)
	{
		sceneModels = _sceneModels;
		scene_brightness = _scene_brightness;
	};

	std::vector<Model3D*> GetModels() { return sceneModels; }
	float GetBrightness() { return scene_brightness; }
};