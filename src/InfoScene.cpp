#include "InfoScene.h"
#include "GameMakerStudioChungusDeluxe.h"

using namespace GMSCD;

void InfoScene::onInitialize()
{
	pendingScene.clear();

	TextureConfig textureConfig = { TextureWrapMode::CLAMP, TextureWrapMode::CLAMP, TextureFilterMode::LINEAR };

	// Placeholder images. Replace with your info screen image and back button image.
	infoBgTex = TextureAllocator::getTexture("../assets/infotext.jpg");
	backTex = TextureAllocator::getTexture("../assets/back.jpg");

	infoBgTex->setConfig(textureConfig);
	backTex->setConfig(textureConfig);

	GameObject* infoBgObject = GameObject::create("infoBackground");
	SpriteRenderer* infoBgSprite = infoBgObject->addComponent<SpriteRenderer>();
	infoBgSprite->setTexture(infoBgTex);
	Transform* infoBgTransform = infoBgObject->getComponent<Transform>();
	float screenHeight = 2.0f * Camera::getOrthoSize();
	infoBgTransform->setScale(Vector2(screenHeight * Camera::getAspectRatio(), screenHeight));
	infoBgTransform->setPosition(Vector2(0.0f, 0.0f));

	GameObject* backButtonObject = GameObject::create("backButton");
	SpriteRenderer* backButtonSprite = backButtonObject->addComponent<SpriteRenderer>();
	backButtonSprite->setTexture(backTex);
	Transform* backButtonTransform = backButtonObject->getComponent<Transform>();
	backButtonTransform->setScale(Vector2(0.6f, 0.2f));
	backButtonTransform->setPosition(Vector2(0.0f, -0.8f));
	backButton = backButtonObject->addComponent<Button>();

	backButton->onClick.connect([this]()
		{
			pendingScene = "MainMenuScene";
		});
}

void InfoScene::onActivate()
{

}

void InfoScene::onDeactivate()
{

}

void InfoScene::onUpdate(float deltaTime)
{
	if (!pendingScene.empty())
	{
		std::string sceneToLoad = pendingScene;
		pendingScene.clear();
		SceneStateMachine::loadScene(sceneToLoad);
	}
}

void InfoScene::onRender()
{

}