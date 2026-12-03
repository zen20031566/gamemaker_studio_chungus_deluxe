#pragma once
#include "BaseComponent.h"
#include "GameObject.h"
#include "GMSCDMath.h"
#include "Mesh.h"
#include "Texture2D.h"

class SpriteRenderer : public GMSCD::BaseComponent
{
public:
	SpriteRenderer(GMSCD::GameObject* go);
	~SpriteRenderer();

	void render() override;

	void setTexture(GMSCD::Texture2D* t);

	void setColor(GMSCD::Vector3 c);
	void setColor(int r, int g, int b);
	void setOpacity(float o);

	void setSize(GMSCD::Vector2 s);
	void setSize(float w, float h);

	void setPivot(GMSCD::Vector2 p);
	void setPivot(float x, float y);

	void setTiling(GMSCD::Vector2 t);

	GMSCD::Vector2 getSize() const;
	GMSCD::Vector2 getPivot() const;

private:
	GMSCD::Mesh* mesh = nullptr;
	GMSCD::Texture2D* texture = nullptr;
	GMSCD::Vector4 color = GMSCD::Vector4::one;
	GMSCD::Vector2 size = GMSCD::Vector2(1.0f, 1.0f);
	GMSCD::Vector2 pivot = GMSCD::Vector2(0.5f, 0.5f);
	GMSCD::Vector2 tiling = GMSCD::Vector2::one;

	void buildMesh();
};