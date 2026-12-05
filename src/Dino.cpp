#include "Dino.h"
#include "GMSCDMath.h"
#include "Input.h"
#include "TextureAllocator.h"
#include "Camera.h"
#include "Bullet.h"
#include "Bomb.h"
#include "Cactus.h"

using namespace GMSCD;

Dino::Dino(GameObject* go) : BaseComponent(go)
{
	std::cout << gameObject->getName().c_str() << ": [Dino] component created" << std::endl;
}
Dino::~Dino()
{
	std::cout << gameObject->getName().c_str() << ": [Dino] component destroyed" << std::endl;
}

void Dino::awake()
{
	transform = gameObject->transform;
	spriteRenderer = gameObject->addComponent<SpriteRenderer>();
	col = gameObject->addComponent<BoxCollider>();
}

void Dino::start()
{
	transform->setScale(Vector2(0.3f, 0.3f));
	col->size = Vector2(0.1f, 0.3f);

	TextureConfig cfg = { TextureWrapMode::CLAMP, TextureWrapMode::CLAMP, TextureFilterMode::NEAREST };
	Texture2D* tex = TextureAllocator::getTexture("../assets/dino.png");
	tex->setConfig(cfg);
	spriteRenderer->setTexture(tex);

	jumpHeight = 1.0f;
	groundY = -0.3f;
	gravity = 18.0f;
	velocityY = 0.0f;
	isGrounded = true;
	moveSpeed = 1.3f;
	isStopped = false;

	Vector2 startPos = transform->getPosition();
	startPos.y = groundY;
	transform->setPosition(startPos);
	Camera::setPosition(startPos.x, 0.0f, 0.0f);

	col->onCollisionEnter.connect([this](BoxCollider* other)
		{
			if (other->getGameObject()->getComponent<Cactus>() != nullptr)
			{
				std::cout << "Player hit a cactus!" << std::endl;
				stop();
				onDead.emit();
			}

			if (other->getGameObject()->getName() == "flagpole")
			{
				std::cout << "Player reached the flagpole!" << std::endl;
				stop();
				onWin.emit();
			}
		});
}

void Dino::stop()
{
	isStopped = true;
	velocityY = 0.0f;
}

void Dino::update(float deltaTime)
{
	if (isStopped) return;

	Vector2 pos = transform->getPosition();
	pos.x += moveSpeed * deltaTime;

	//jump only when on the ground
	if (isGrounded && Input::getKeyDown(KeyCode::SPACE))
	{
		//speed needed to reach jumpHeight
		velocityY = GMSCD::Mathf::sqrt(2.0f * gravity * jumpHeight);
		isGrounded = false;
	}

	if (!isGrounded)
	{
		velocityY -= gravity * deltaTime;
		pos.y += velocityY * deltaTime;

		if (pos.y <= groundY)
		{
			pos.y = groundY;
			velocityY = 0.0f;
			isGrounded = true;
		}
	}

	transform->setPosition(pos);
	Camera::setPosition(pos.x, 0.0f, 0.0f);
}
