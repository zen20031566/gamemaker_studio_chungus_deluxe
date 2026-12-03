#include "MainMenuScene.h"
#include "GameMakerStudioChungusDeluxe.h"

using namespace GMSCD;

Button* MainMenuScene::createMenuButton(const std::string& name, Vector2 position, Vector2 scale, Texture2D* texture)
{
	GameObject* buttonObject = GameObject::create(name);

	SpriteRenderer* buttonSprite = buttonObject->addComponent<SpriteRenderer>();
	buttonSprite->setTexture(texture);

	Transform* buttonTransform = buttonObject->getComponent<Transform>();
	buttonTransform->setScale(scale);
	buttonTransform->setPosition(position);

	Button* button = buttonObject->addComponent<Button>();

	return button;
}

void MainMenuScene::onInitialize()
{
	TextureConfig textureConfig = { TextureWrapMode::CLAMP, TextureWrapMode::CLAMP, TextureFilterMode::LINEAR };

	logoTex = TextureAllocator::getTexture("../assets/title.jpg");
	startTex = TextureAllocator::getTexture("../assets/start.jpg");
	infoTex = TextureAllocator::getTexture("../assets/info.jpg");
	exitTex = TextureAllocator::getTexture("../assets/exit.jpg");

	logoTex->setConfig(textureConfig);
	startTex->setConfig(textureConfig);
	infoTex->setConfig(textureConfig);
	exitTex->setConfig(textureConfig);

	GameObject* logo = GameObject::create("gameLogo");
	SpriteRenderer* logoSprite = logo->addComponent<SpriteRenderer>();
	logoSprite->setTexture(logoTex);
	Transform* logoTransform = logo->getComponent<Transform>();
	logoTransform->setScale(Vector2(2.0f, 1.0f));
	logoTransform->setPosition(Vector2(0.0f, 0.5f));

	Vector2 buttonScale = Vector2(0.9f, 0.25f);

	startButton = createMenuButton("startButton", Vector2(0.0f, -0.2f), buttonScale, startTex);
	infoButton = createMenuButton("infoButton", Vector2(0.0f, -0.5f), buttonScale, infoTex);
	exitButton = createMenuButton("exitButton", Vector2(0.0f, -0.8f), buttonScale, exitTex);

	startButton->onClick.connect([this]()
		{
			pendingScene = "ShowcaseScene";
		});

	infoButton->onClick.connect([this]()
		{
			pendingScene = "InfoScene";
		});

	exitButton->onClick.connect([]()
		{
			Application::quit();
		});
}

void MainMenuScene::onActivate()
{

}

void MainMenuScene::onDeactivate()
{

}

void MainMenuScene::onUpdate(float deltaTime)
{
	if (!pendingScene.empty())
	{
		std::string sceneToLoad = pendingScene;
		pendingScene.clear();
		SceneStateMachine::loadScene(sceneToLoad);
	}
}

void MainMenuScene::onRender()
{

}