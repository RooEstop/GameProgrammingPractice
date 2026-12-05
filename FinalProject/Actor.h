#pragma once
#include <d2d1.h>
#include <vector>

class Actor
{
protected:
	D2D1_RECT_F objectRect = { 0, 0, 0, 0 };
	D2D1_COLOR_F objectColor = { 0, 0, 0, 0 };

public:
	Actor() {};
	Actor(float x, float y, float width, float height, D2D1_COLOR_F brushColor) {
		objectRect.left = x;
		objectRect.top = y;
		objectRect.bottom = objectRect.top + height;
		objectRect.right = objectRect.left + width;
		objectColor = brushColor;
	}
	virtual ~Actor() {}

	D2D_VECTOR_2F GetSize();
	D2D_VECTOR_2F GetCoordinate();
	void SetCoordinate(float x, float y, float width, float height);
	void Translate(float dx, float dy);
	virtual D2D1_RECT_F GetHitBox();
	bool IsCollide(const D2D1_RECT_F& otherRect);
	virtual bool Update(float deltaTime);
	virtual bool Render(ID2D1RenderTarget* pRenderTarget, ID2D1SolidColorBrush* pCommonBrush = NULL);
};
