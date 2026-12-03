#pragma once
#include "SceneStateMachine.h"
#include "TextureUtils.h"
#include "Texture2D.h"
#include "Button.h"

class InfoScene : public GMSCD::BaseScene
{
public:
	std::string getName() const override { return "InfoScene"; }

protected:
	void onInitialize() override;
	void onActivate() override;
	void onDeactivate() override;
	void onUpdate(float deltaTime) override;
	void onRender() override;

private:
	GMSCD::Texture2D* infoBgTex = nullptr;
	GMSCD::Texture2D* backTex = nullptr;

	GMSCD::Button* backButton = nullptr;

	std::string pendingScene;
};
