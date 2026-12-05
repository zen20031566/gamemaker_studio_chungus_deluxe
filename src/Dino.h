#pragma once
#include "BaseComponent.h"
#include "GameObject.h"
#include "Transform.h"
#include "SpriteRenderer.h"
#include "GMSCDMath.h"
#include "Signal.h"
#include "BoxCollider.h"
#include "Mathf.h"

class Dino : public GMSCD::BaseComponent
{
public:
	Dino(GMSCD::GameObject* go);
	~Dino();
	void awake() override;
	void start() override;
	void update(float deltaTime) override;
	void stop();
	GMSCD::Signal<> onDead;
	GMSCD::Signal<> onWin;

private:
	GMSCD::Transform* transform;
	SpriteRenderer* spriteRenderer;
	GMSCD::BoxCollider* col;
	float jumpHeight = 1.0f;
	float groundY = 0.0f;
	float gravity = 20.0f;     
	float velocityY = 0.0f;    
	bool isGrounded = true;
	float moveSpeed = 1.0f;
	bool isStopped;
};

