#include "SpriteRenderer.h"
#include "Graphics.h"
#include "Transform.h"
#include "Vector2.h"
#include "TextureUtils.h"
#include "TextureAllocator.h"

using namespace GMSCD;

SpriteRenderer::SpriteRenderer(GameObject* go) : BaseComponent(go)
{
	std::cout << gameObject->getName().c_str() << ": [SpriteRenderer] component created" << std::endl;

	std::vector<Vertex> vertices;

	buildMesh();
	texture = TextureUtils::checkerTexture2D();
}

SpriteRenderer::~SpriteRenderer()
{
	std::cout << gameObject->getName().c_str() << ": [SpriteRenderer] component destroyed" << std::endl;
	if (texture != nullptr) TextureAllocator::returnTexture(texture);
	delete mesh;
}

void SpriteRenderer::render()
{
	Transform* transform = gameObject->transform;
	Vector2 pos = transform->getPosition();
	float rot = transform->getRotation();
	Vector2 scale = transform->getScale();

	RenderParams param{};
	param.texture = texture;
	param.tint = color;
	param.translation = { pos.x, pos.y, 0.0f };
	param.rotationZ = rot;
	param.scale = { scale.x, scale.y, 1.0f };

	Graphics::drawMesh(mesh, param);
}

void SpriteRenderer::setTexture(Texture2D* t)
{
	if (texture == t) return;
	if (texture != nullptr) TextureAllocator::returnTexture(texture);
	texture = t;
}

void SpriteRenderer::setColor(Vector3 c)
{
	color = Vector4(c.x, c.y, c.z, color.w);
}

// 0-255 per channel, keeps the current opacity
void SpriteRenderer::setColor(int r, int g, int b)
{
	color = Vector4(
		Mathf::clamp01(r / 255.0f),
		Mathf::clamp01(g / 255.0f),
		Mathf::clamp01(b / 255.0f),
		color.w);
}

void SpriteRenderer::setOpacity(float o)
{
	color.w = Mathf::clamp01(o);
}

void SpriteRenderer::setSize(Vector2 s)
{
	size = s;
	buildMesh();
}

void SpriteRenderer::setSize(float w, float h)
{
	setSize(Vector2(w, h));
}

void SpriteRenderer::setPivot(Vector2 p)
{
	pivot = p;
	buildMesh();
}

void SpriteRenderer::setPivot(float x, float y)
{
	setPivot(Vector2(x, y));
}

void SpriteRenderer::setTiling(Vector2 t)
{
	tiling = t;
	buildMesh();
}

Vector2 SpriteRenderer::getSize() const
{
	return size;
}

Vector2 SpriteRenderer::getPivot() const
{
	return pivot;
}

void SpriteRenderer::buildMesh()
{
	// pivot (0,0) = bottom-left, (1,1) = top-right, (0.5,0.5) = center
	float left = -pivot.x * size.x;
	float right = (1.0f - pivot.x) * size.x;
	float bottom = -pivot.y * size.y;
	float top = (1.0f - pivot.y) * size.y;

	std::vector<Vertex> vertices;

	vertices.push_back(Vertex({ left, top, 0.0f }, { 0.0f, tiling.y }));
	vertices.push_back(Vertex({ left, bottom, 0.0f }, { 0.0f, 0.0f }));
	vertices.push_back(Vertex({ right, bottom, 0.0f }, { tiling.x, 0.0f }));

	vertices.push_back(Vertex({ right, bottom, 0.0f }, { tiling.x, 0.0f }));
	vertices.push_back(Vertex({ right, top, 0.0f }, { tiling.x, tiling.y }));
	vertices.push_back(Vertex({ left, top, 0.0f }, { 0.0f, tiling.y }));

	delete mesh;
	mesh = new Mesh(vertices);
}


