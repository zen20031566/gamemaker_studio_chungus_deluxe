#include "GameScene.h"
#include "GameMakerStudioChungusDeluxe.h"
#include "TextureUtils.h"
#include <random>
#include <string>
#include <iostream>


using namespace GMSCD;

void GameScene::onInitialize()
{
	//BoxCollider::debugDraw = true;

	GameObject* bar = GameObject::create("levelBar", Vector2(0.0f, 0.8f));
	progressBar = bar->addComponent<ProgressBar>();
	progressBar->setSize(1.5f, 0.06f);
	progressBar->setFollowCamera(true);

	levelLength = 67.5f;

	GameObject* floor = GameObject::create("floor", Vector2(levelLength * 0.5f, -0.74f));
	SpriteRenderer* floorSprite = floor->addComponent<SpriteRenderer>();
	floorSprite->setTexture(TextureUtils::whiteTexture2D());
	floorSprite->setColor(120, 85, 50);
	floor->transform->setScale(Vector2(levelLength + 10.0f, 0.8f));

	//player
	player = GameObject::create("player", Vector2(0.0f, -0.35f));
	dino = player->addComponent<Dino>();

	//cacti with random spacing
	std::mt19937 rng(std::random_device{}());
	std::uniform_real_distribution<float> gap(1.5f, 3.0f);

	for (float x = 3.0f; x < levelLength - 2.0f; x += gap(rng))
	{
		GameObject* cactus = GameObject::create("cactus", Vector2(x, -0.15f));
		cactus->addComponent<Cactus>();
	}

	GameObject* flagpole = GameObject::create("flagpole", Vector2(levelLength, 0.05f));
	SpriteRenderer* poleSprite = flagpole->addComponent<SpriteRenderer>();
	BoxCollider* poleCollider = flagpole->addComponent<BoxCollider>();
	poleSprite->setTexture(TextureUtils::whiteTexture2D());
	poleSprite->setColor(255, 255, 255);
	flagpole->transform->setScale(Vector2(0.08f, 1.0f));
	poleCollider->size = Vector2(0.08f, 1.0f);

	dino->onDead.connect([this]()
		{
			std::cout << "You died!" << std::endl;
			GameObject* popupObj = GameObject::create("popupWindow");
			PopupWindow* popup = popupObj->addComponent<PopupWindow>();
			popup->init("../assets/lose.png", "../assets/back.jpg");   // background, button

			popup->onButtonClick.connect([]()
				{
					SceneStateMachine::loadScene("MainMenuScene");
				});
		});

	dino->onWin.connect([this]()
		{
			std::cout << "You win!" << std::endl;
			GameObject* popupObj = GameObject::create("popupWindow");
			PopupWindow* popup = popupObj->addComponent<PopupWindow>();
			popup->init("../assets/win.png", "../assets/back.jpg");   // background, button

			popup->onButtonClick.connect([]()
				{
					SceneStateMachine::loadScene("MainMenuScene");
				});
		});
}

void GameScene::onActivate()
{

}

void GameScene::onDeactivate()
{

}

void GameScene::onUpdate(float deltaTime)
{
	progressBar->setValue(player->transform->getPosition().x, levelLength);
}

void GameScene::onRender()
{

}