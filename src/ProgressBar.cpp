#include "ProgressBar.h"
#include "TextureUtils.h"
#include "Camera.h"

using namespace GMSCD;

ProgressBar::ProgressBar(GameObject* go) : BaseComponent(go) {}

void ProgressBar::awake()
{
	background = GameObject::create("barBackground");
	backSprite = background->addComponent<SpriteRenderer>();
	backSprite->setTexture(TextureUtils::whiteTexture2D());

	fill = GameObject::create("barFill");
	fillSprite = fill->addComponent<SpriteRenderer>();
	fillSprite->setTexture(TextureUtils::whiteTexture2D());
	fillSprite->setPivot(0.0f, 0.5f);   // grows from the left

	setColors(Vector3(0.2f, 0.2f, 0.2f), Vector3(0.3f, 0.9f, 0.3f));
	refresh();
}

void ProgressBar::update(float deltaTime) { refresh(); }

void ProgressBar::setProgress(float value)
{
	progress = Mathf::clamp01(value);
	refresh();
}

void ProgressBar::setValue(float current, float max)
{
	setProgress(max > 0.0f ? current / max : 0.0f);
}

float ProgressBar::getProgress() const { return progress; }

void ProgressBar::setSize(float w, float h)
{
	width = w;
	height = h;
	refresh();
}

void ProgressBar::setColors(Vector3 backColor, Vector3 fillColor)
{
	backSprite->setColor(backColor);
	fillSprite->setColor(fillColor);
}

void ProgressBar::setFollowCamera(bool follow)
{
	followCamera = follow;
	refresh();
}

void ProgressBar::refresh()
{
	if (!background || !fill) return;
	if (!background->transform || !fill->transform || !gameObject->transform) return;

	Vector2 center = gameObject->transform->getPosition();

	if (followCamera)   // position becomes an offset from the camera
	{
		Vector3 cam = Camera::getPosition();
		center += Vector2(cam.x, cam.y);
	}

	background->transform->setPosition(center);
	background->transform->setScale(Vector2(width, height));

	fill->transform->setPosition(Vector2(center.x - width * 0.5f, center.y));
	fill->transform->setScale(Vector2(width * progress, height));
}