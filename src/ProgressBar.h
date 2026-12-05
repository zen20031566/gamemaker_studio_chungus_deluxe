#pragma once
#include "BaseComponent.h"
#include "GameObject.h"
#include "Transform.h"
#include "SpriteRenderer.h"
#include "GMSCDMath.h"

class ProgressBar : public GMSCD::BaseComponent
{
public:
	ProgressBar(GMSCD::GameObject* go);
	void awake() override;
	void update(float deltaTime) override;

	void setProgress(float value);                 // 0 to 1
	void setValue(float current, float max);       // e.g. health 30 of 100
	float getProgress() const;

	void setSize(float w, float h);
	void setColors(GMSCD::Vector3 backColor, GMSCD::Vector3 fillColor);   // 0 to 1
	void setFollowCamera(bool follow);             // true = stays on screen

private:
	GMSCD::GameObject* background = nullptr;
	GMSCD::GameObject* fill = nullptr;
	SpriteRenderer* backSprite = nullptr;
	SpriteRenderer* fillSprite = nullptr;

	float progress = 0.0f;
	float width = 1.0f;
	float height = 0.1f;
	bool followCamera = false;

	void refresh();
};