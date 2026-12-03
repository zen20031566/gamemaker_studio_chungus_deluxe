#pragma once
#include "SceneStateMachine.h"
#include "TextureUtils.h"
#include "Texture2D.h"

class GameScene : public GMSCD::BaseScene
{
public:
	std::string getName() const override { return "GameScene"; }

protected:
	void onInitialize() override;
	void onActivate() override;
	void onDeactivate() override;
	void onUpdate(float deltaTime) override;
	void onRender() override;

private:

	GMSCD::Texture2D* logoTex;
	GMSCD::Texture2D* infoTex;
};

