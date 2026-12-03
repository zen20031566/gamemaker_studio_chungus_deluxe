#include "Button.h"
#include "GameObject.h"
#include "Transform.h"
#include "SpriteRenderer.h"
#include "Input.h"
#include "Camera.h"

namespace GMSCD
{
	Button::Button(GameObject* go) : BaseComponent(go) {}

	bool Button::isHovering() const
	{
		return hovering;
	}

	void Button::start()
	{
		sprite = gameObject->getComponent<SpriteRenderer>();

		if (sprite != nullptr)
		{
			sprite->setColor(normalColor);
		}
	}

	bool Button::containsWorldPoint(float pointX, float pointY) const
	{
		Vector2 position = gameObject->transform->getPosition();
		Vector2 scale = gameObject->transform->getScale();
		Vector2 spriteSize = sprite->getSize();
		Vector2 pivot = sprite->getPivot();

		// Same layout as SpriteRenderer::buildMesh, then scaled by the Transform
		float width = spriteSize.x * scale.x;
		float height = spriteSize.y * scale.y;

		float left = position.x - pivot.x * width;
		float right = position.x + (1.0f - pivot.x) * width;
		float bottom = position.y - pivot.y * height;
		float top = position.y + (1.0f - pivot.y) * height;

		return (pointX > left && pointX <= right) &&
			(pointY > bottom && pointY <= top);
	}

	void Button::update(float deltaTime)
	{
		if (sprite == nullptr) return;

		Vector2 mouseScreenPosition = Input::getMousePosition();
		Vector3 mouseWorldPosition = Camera::screenToWorld(mouseScreenPosition);

		bool isInside = containsWorldPoint(mouseWorldPosition.x, mouseWorldPosition.y);

		// Only react when the hover state changes
		if (isInside && !hovering)
		{
			hovering = true;
			sprite->setColor(hoverColor);
			onHoverEnter.emit();
		}
		else if (!isInside && hovering)
		{
			hovering = false;
			sprite->setColor(normalColor);
			onHoverExit.emit();
		}

		// Fires once, on the frame the left mouse button goes down over the button
		if (hovering && Input::getMouseButtonDown(MouseButtonCode::LEFT))
		{
			onClick.emit();
		}
	}
}