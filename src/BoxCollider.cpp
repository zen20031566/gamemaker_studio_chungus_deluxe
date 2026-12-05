#include "BoxCollider.h"
#include "GameObject.h"
#include "Transform.h"
#include <algorithm>
#include "Graphics.h"
#include "TextureUtils.h"
#include "TextureAllocator.h"

namespace GMSCD
{
	std::vector<BoxCollider*> BoxCollider::allColliders;
	std::vector<std::pair<BoxCollider*, BoxCollider*>> BoxCollider::previousCollisions;
	bool BoxCollider::debugDraw = false;
	Mesh* BoxCollider::debugMesh = nullptr;
	Texture2D* BoxCollider::debugTexture = nullptr;

	BoxCollider::BoxCollider(GameObject* go) : BaseComponent(go)
	{
		allColliders.push_back(this);
	}

	BoxCollider::~BoxCollider()
	{
		auto it = std::find(allColliders.begin(), allColliders.end(), this);
		if (it != allColliders.end())
		{
			allColliders.erase(it);
		}

		//remove any pairs containing this collider so we never emit to a dead pointer
		previousCollisions.erase(
			std::remove_if(
				previousCollisions.begin(),
				previousCollisions.end(),
				[this](const std::pair<BoxCollider*, BoxCollider*>& p)
				{
					return p.first == this || p.second == this;
				}
			),
			previousCollisions.end()
		);
	}

	GameObject* BoxCollider::getGameObject() const
	{
		return gameObject;
	}

	bool BoxCollider::overlaps(BoxCollider* other) const
	{
		Vector2 a = getCenter();
		Vector2 b = other->getCenter();

		return Mathf::abs(a.x - b.x) < (size.x + other->size.x) * 0.5f &&
			Mathf::abs(a.y - b.y) < (size.y + other->size.y) * 0.5f;
	}

	void BoxCollider::checkAll()
	{
		std::vector<std::pair<BoxCollider*, BoxCollider*>> currentCollisions;

		//check every collider against every other collider
		for (int i = 0; i < allColliders.size(); i++)
		{
			for (int j = i + 1; j < allColliders.size(); j++)
			{
				BoxCollider* a = allColliders[i];
				BoxCollider* b = allColliders[j];

				if (a->overlaps(b))
				{
					// This pair is currently colliding
					currentCollisions.push_back({ a, b });

					//was this pair already colliding last frame
					auto it = std::find(
						previousCollisions.begin(),
						previousCollisions.end(),
						std::make_pair(a, b)
					);

					//if wasnt collision just started
					if (it == previousCollisions.end())
					{
						a->onCollisionEnter.emit(b);
						b->onCollisionEnter.emit(a);
					}

					//colliding this frame (including the first frame)
					a->onCollisionStay.emit(b);
					b->onCollisionStay.emit(a);
				}
			}
		}

		//find collisions that existed last frame but not this frame
		for (const auto& pair : previousCollisions)
		{
			if (std::find(
				currentCollisions.begin(),
				currentCollisions.end(),
				pair
			) == currentCollisions.end())
			{
				BoxCollider* a = pair.first;
				BoxCollider* b = pair.second;

				a->onCollisionExit.emit(b);
				b->onCollisionExit.emit(a);
			}
		}

		//current frame becomes previous frame
		previousCollisions = currentCollisions;
	}

	void BoxCollider::buildDebugMesh()
	{
		if (debugMesh != nullptr) return;

		std::vector<Vertex> vertices;

		vertices.push_back(Vertex({ -0.5f,  0.5f, 0.0f }, { 0.0f, 1.0f }));
		vertices.push_back(Vertex({ -0.5f, -0.5f, 0.0f }, { 0.0f, 0.0f }));
		vertices.push_back(Vertex({ 0.5f, -0.5f, 0.0f }, { 1.0f, 0.0f }));

		vertices.push_back(Vertex({ 0.5f, -0.5f, 0.0f }, { 1.0f, 0.0f }));
		vertices.push_back(Vertex({ 0.5f,  0.5f, 0.0f }, { 1.0f, 1.0f }));
		vertices.push_back(Vertex({ -0.5f,  0.5f, 0.0f }, { 0.0f, 1.0f }));

		debugMesh = new Mesh(vertices);
		debugTexture = TextureUtils::whiteTexture2D();
	}

	void BoxCollider::render()
	{
		if (!debugDraw) return;

		buildDebugMesh();

		Vector2 pos = getCenter();

		RenderParams param{};
		param.texture = debugTexture;
		param.tint = Vector4(0.0f, 1.0f, 0.0f, 0.35f);
		param.translation = { pos.x, pos.y, 0.0f };
		param.rotationZ = 0.0f;
		param.scale = { size.x, size.y, 1.0f };

		Graphics::drawMesh(debugMesh, param);
	}

	Vector2 BoxCollider::getCenter() const
	{
		Vector2 center = gameObject->transform->getPosition();
		center += offset;
		return center;
	}
}

