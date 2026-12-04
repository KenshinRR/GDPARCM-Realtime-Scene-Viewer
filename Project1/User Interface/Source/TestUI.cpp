#include "../Include/TestUI.h"

TestUI::TestUI() {

}

TestUI::~TestUI() {

}

void TestUI::draw() {
	ImGui::Begin("Test Panel");
	ImGui::Text("Lorem ipsum dolor sit amet, consectetur adipiscing elit. Suspendisse eleifend, quam nec dapibus feugiat, ipsum erat dapibus felis, et egestas enim purus at risus.");


	ImGui::End();
}
