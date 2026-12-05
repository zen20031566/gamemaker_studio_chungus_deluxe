#pragma once
#include "BaseComponent.h"
#include "GameObject.h"
#include "Transform.h"
#include "SpriteRenderer.h"
#include "BoxCollider.h"

class Cactus : public GMSCD::BaseComponent
{
public:
	Cactus(GMSCD::GameObject* go);
	~Cactus();
	void awake() override;
	void start() override;
	void update(float deltaTime) override;

private:
	GMSCD::Transform* transform;
	SpriteRenderer* spriteRenderer;
	GMSCD::BoxCollider* col;
};