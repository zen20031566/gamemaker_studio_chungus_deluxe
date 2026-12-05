#include "PopupWindow.h"
#include "GameMakerStudioChungusDeluxe.h"
#include "Button.h"

using namespace GMSCD;

PopupWindow::PopupWindow(GameObject* go) : BaseComponent(go) {}

void PopupWindow::init(const std::string& bgPath, const std::string& buttonPath)
{
	TextureConfig cfg = { TextureWrapMode::CLAMP, TextureWrapMode::CLAMP, TextureFilterMode::LINEAR };

	Texture2D* bgTex = TextureAllocator::getTexture(bgPath);
	Texture2D* buttonTex = TextureAllocator::getTexture(buttonPath);
	bgTex->setConfig(cfg);
	buttonTex->setConfig(cfg);

	float camX = Camera::getPosition().x;
	float screenHeight = 2.0f * Camera::getOrthoSize();

	//background
	GameObject* bg = GameObject::create("popupBackground", Vector2(camX, 0.0f));
	bg->addComponent<SpriteRenderer>()->setTexture(bgTex);
	bg->transform->setScale(Vector2(screenHeight * Camera::getAspectRatio(), screenHeight));

	//button
	GameObject* buttonObj = GameObject::create("popupButton", Vector2(camX, -0.8f));
	buttonObj->addComponent<SpriteRenderer>()->setTexture(buttonTex);
	buttonObj->transform->setScale(Vector2(0.6f, 0.2f));

	Button* button = buttonObj->addComponent<Button>();
	button->onClick.connect([this]() { onButtonClick.emit(); });
}