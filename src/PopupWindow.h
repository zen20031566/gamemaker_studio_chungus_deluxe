#pragma once
#include <string>
#include "BaseComponent.h"
#include "GameObject.h"
#include "Signal.h"

class PopupWindow : public GMSCD::BaseComponent
{
public:
	PopupWindow(GMSCD::GameObject* go);

	void init(const std::string& bgPath, const std::string& buttonPath);

	GMSCD::Signal<> onButtonClick;
};