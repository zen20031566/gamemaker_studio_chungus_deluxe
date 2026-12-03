#include "ShowcaseScene.h"    
#include "GameMakerStudioChungusDeluxe.h"

using namespace GMSCD;

void ShowcaseScene::onInitialize()
{
	TextureConfig cfg = { TextureWrapMode::REPEAT, TextureWrapMode::REPEAT, TextureFilterMode::LINEAR };
	Texture2D* grassTex = TextureAllocator::getTexture("../assets/grass.png");
	grassTex->setConfig(cfg);

	//bg
	GameObject* bg = GameObject::create("bg");
	Transform* bgTransform = bg->getComponent<Transform>();
	bgTransform->setScale(Vector2::one * 1000);
	SpriteRenderer* spriteRenderer = bg->addComponent<SpriteRenderer>();
	spriteRenderer->setTexture(grassTex);
	spriteRenderer->setTiling(Vector2(200.0f, 200.0f));

	//player
	GameObject* player = GameObject::create("player");
	Player* playerComp = player->addComponent<Player>();
	BoxCollider* playerCollider = player->addComponent<BoxCollider>();

	//test enemy
	GameObject* enemy = GameObject::create("enemy");
	Transform* enemyTransform = enemy->getComponent<Transform>();
	SpriteRenderer* enemySpriteRenderer = enemy->addComponent<SpriteRenderer>();
	BoxCollider* enemyCollider = enemy->addComponent<BoxCollider>();

	BoxCollider::debugDraw = true;

	enemyCollider->onCollisionEnter.connect([](BoxCollider* other)
		{
			std::cout << "TEST: Enemy collided with " << other->getGameObject()->getName() << std::endl;
		});

	enemyCollider->onCollisionExit.connect([](BoxCollider* other)
		{
			std::cout << "TEST: Enemy stopped colliding with " << other->getGameObject()->getName() << std::endl;
		});


	playerComp->onShoot.connect([](Vector2 dir)
		{
			std::cout << "TEST: onShoot received, dir = " << dir.x << ", " << dir.y << std::endl;
		});

	int bombId = playerComp->onBomb.connect([]()
		{
			std::cout << "TEST: onBomb received" << std::endl;
		});
}

void ShowcaseScene::onActivate()
{

}

void ShowcaseScene::onDeactivate()
{

}

void ShowcaseScene::onUpdate(float deltaTime)
{

}

void ShowcaseScene::onRender()
{
	
}


