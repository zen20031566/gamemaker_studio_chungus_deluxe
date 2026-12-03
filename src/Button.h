#pragma once
#include "BaseComponent.h"
#include "GMSCDMath.h"
#include "Signal.h"

class SpriteRenderer;

namespace GMSCD
{
	class GameObject;

	class Button : public BaseComponent
	{
	public:
		Button(GameObject* go);

		Signal<> onHoverEnter;
		Signal<> onHoverExit;
		Signal<> onClick;

		Vector3 normalColor = Vector3(1.0f, 1.0f, 1.0f);
		Vector3 hoverColor = Vector3(0.7f, 0.7f, 0.7f);

		bool isHovering() const;

		void start() override;
		void update(float deltaTime) override;

		static constexpr bool disallowMultipleInstance = true;

	private:
		bool hovering = false;
		SpriteRenderer* sprite = nullptr;

		bool containsWorldPoint(float pointX, float pointY) const;
	};
}