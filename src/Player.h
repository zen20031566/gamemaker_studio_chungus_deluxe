#pragma once
#include "BaseComponent.h"
#include "GameObject.h"
#include "Transform.h"
#include "SpriteRenderer.h"
#include "GMSCDMath.h"
#include "Signal.h"

class Player : public GMSCD::BaseComponent
{
public:
	Player(GMSCD::GameObject* go);
	~Player();

	void awake() override;
	void start() override;
	void update(float deltaTime) override;
	void render() override;

	GMSCD::Signal<GMSCD::Vector2> onShoot;
	GMSCD::Signal<> onBomb;

private:
	GMSCD::Transform* transform;
	SpriteRenderer* spriteRenderer;
	GMSCD::Texture2D* sprite;
	float moveSpeed;
};

