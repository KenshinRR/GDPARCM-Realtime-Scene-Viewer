#pragma once
#include "UI.h"

class TestUI : public UI{
public:
	TestUI();
	~TestUI();
public:
	void draw() override;
};

