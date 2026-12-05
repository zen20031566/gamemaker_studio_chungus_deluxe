#include "Cactus.h"
#include "TextureAllocator.h"

using namespace GMSCD;

Cactus::Cactus(GameObject* go) : BaseComponent(go)
{
	std::cout << gameObject->getName().c_str() << ": [Cactus] component created" << std::endl;
}

Cactus::~Cactus()
{
	std::cout << gameObject->getName().c_str() << ": [Cactus] component destroyed" << std::endl;
}

void Cactus::awake()
{
	transform = gameObject->transform;
	spriteRenderer = gameObject->addComponent<SpriteRenderer>();
	col = gameObject->addComponent<BoxCollider>();
}

void Cactus::start()
{
	transform->setScale(Vector2(0.3f, 0.6f));
	col->size = Vector2(0.25f, 0.45f);
	col->offset = Vector2(0.0f, -0.08f);

	TextureConfig cfg = { TextureWrapMode::CLAMP, TextureWrapMode::CLAMP, TextureFilterMode::NEAREST };
	Texture2D* tex = TextureAllocator::getTexture("../assets/cactus.png");
	tex->setConfig(cfg);
	spriteRenderer->setTexture(tex);
}

void Cactus::update(float deltaTime)
{
}