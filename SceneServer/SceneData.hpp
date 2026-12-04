#include <vector>

#include "Model3D.h"
#include <string>

class SceneData
{
private:
	std::string sceneName;
	std::vector<Model3D*> sceneModels;
	float scene_brightness;

public:
	SceneData(
		std::string _name,
		std::vector<Model3D*> _sceneModels,
		float _scene_brightness
	)
	{
		sceneName = _name;
		sceneModels = _sceneModels;
		scene_brightness = _scene_brightness;
	};

	std::vector<Model3D*> GetModels() { return sceneModels; }
	float GetBrightness() { return scene_brightness; }
};