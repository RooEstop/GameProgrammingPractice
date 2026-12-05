#include "Actor.h"

D2D_VECTOR_2F Actor::GetSize()
{
	D2D_VECTOR_2F size = { objectRect.right - objectRect.left, objectRect.bottom - objectRect.top, };
	return size;
}

D2D_VECTOR_2F Actor::GetCoordinate()
{
	D2D_VECTOR_2F pos = { objectRect.left, objectRect.top };
	return pos;
}

void Actor::SetCoordinate(float x, float y, float width, float height)
{
	objectRect.left = x;
	objectRect.top = y;
	objectRect.bottom = objectRect.top + height;
	objectRect.right = objectRect.left + width;
}

void Actor::Translate(float dx, float dy)
{
	objectRect.left += dx;
	objectRect.right += dx;
	objectRect.top += dy;
	objectRect.bottom += dy;
}

// 충돌 판정에 사용하는 영역. 기본은 오브젝트 영역 전체
D2D1_RECT_F Actor::GetHitBox()
{
	return objectRect;
}

// AABB 충돌 판정
bool Actor::IsCollide(const D2D1_RECT_F& otherRect)
{
	D2D1_RECT_F hitBox = GetHitBox();
	return hitBox.left < otherRect.right && hitBox.right > otherRect.left
		&& hitBox.top < otherRect.bottom && hitBox.bottom > otherRect.top;
}

bool Actor::Update(float deltaTime)
{
	return 1;
}

// Only draw simple color and shape
bool Actor::Render(ID2D1RenderTarget* pRenderTarget, ID2D1SolidColorBrush* pCommonBrush)
{
	pCommonBrush->SetColor(objectColor);
	pRenderTarget->FillRectangle(objectRect, pCommonBrush);

	return 1;
}
