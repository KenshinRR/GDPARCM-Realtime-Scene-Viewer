#include "../Include/CenterProgressBar.h"

CenterProgressBar::CenterProgressBar(const NetworkProgress& progress) : _networkProgress(progress) {

}

CenterProgressBar::~CenterProgressBar() {

}

void CenterProgressBar::draw() {
	ImGui::Begin("");



	ImGui::End();
}
