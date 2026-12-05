#pragma once
#include <vector>
#include "BaseComponent.h"
#include "GMSCDMath.h"
#include "Signal.h"
#include <utility>
#include "Mesh.h"
#include "Texture2D.h"

namespace GMSCD
{
	class GameObject;

	class BoxCollider : public BaseComponent
	{
	public:
		BoxCollider(GameObject* go);
		~BoxCollider();

		bool overlaps(BoxCollider* other) const;

		GameObject* getGameObject() const;

		Signal<BoxCollider*> onCollisionStay;
		Signal<BoxCollider*> onCollisionEnter;
		Signal<BoxCollider*> onCollisionExit;

		Vector2 size = Vector2(1.0f, 1.0f);
		Vector2 offset = Vector2(0.0f, 0.0f);   
		Vector2 getCenter() const;

		// Checks every pair of colliders, call once per frame
		static void checkAll();

		static bool debugDraw;
		static void buildDebugMesh();
		void render() override;

		static constexpr bool disallowMultipleInstance = true;


	private:
		static std::vector<BoxCollider*> allColliders;
		static std::vector<std::pair<BoxCollider*, BoxCollider*>> previousCollisions;
		static Mesh* debugMesh;
		static Texture2D* debugTexture;
	};
}