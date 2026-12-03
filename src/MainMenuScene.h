#pragma once
#include "SceneStateMachine.h"
#include "TextureUtils.h"
#include "Texture2D.h"
#include "Button.h"

class MainMenuScene : public GMSCD::BaseScene
{
public:
	std::string getName() const override { return "MainMenuScene"; }

protected:
	void onInitialize() override;
	void onActivate() override;
	void onDeactivate() override;
	void onUpdate(float deltaTime) override;
	void onRender() override;

private:
	GMSCD::Texture2D* logoTex = nullptr;
	GMSCD::Texture2D* startTex = nullptr;
	GMSCD::Texture2D* infoTex = nullptr;
	GMSCD::Texture2D* exitTex = nullptr;

	GMSCD::Button* startButton = nullptr;
	GMSCD::Button* infoButton = nullptr;
	GMSCD::Button* exitButton = nullptr;

	GMSCD::Button* createMenuButton(
		const std::string& name,
		GMSCD::Vector2 position,
		GMSCD::Vector2 scale,
		GMSCD::Texture2D* texture);

	std::string pendingScene;
};
