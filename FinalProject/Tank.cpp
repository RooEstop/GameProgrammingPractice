#include "Tank.h"
#include <math.h>

bool Tank::Update(float deltaTime)
{
	if (accel == 0) speed += (accel - (speed / friction * 2)) * deltaTime;
	else
	{
		speed += (accel - (speed / friction)) * deltaTime;
		speed = std::clamp(speed, -maxSpeed, maxSpeed);
		direction = (accel > 0) ? 1 : -1;
	}

	Move(speed * deltaTime);

	// 중력 (땅과의 충돌은 SInGame에서 처리)
	speedY += gravity * deltaTime;
	Translate(0, speedY * deltaTime);

	// 이동한 거리만큼 바퀴 애니메이션 프레임을 넘김
	frameDistance += fabsf(speed * deltaTime);
	if (frameDistance > 10.0f)
	{
		frameDistance = 0;
		frameNum = (frameNum + 1) % 3;
	}

	return true;
}

bool Tank::Render(ID2D1RenderTarget* pRenderTarget, ID2D1Bitmap* pTankBitmap)
{
	D2D1_SIZE_F bitmapSize = pTankBitmap->GetSize();
	float frameWidth = bitmapSize.width / 3;
	D2D1_RECT_F frameRect = { (frameWidth * frameNum), 0, (frameWidth * frameNum) + frameWidth, bitmapSize.height };

	// 왼쪽을 볼 때는 좌우 반전하여 그림
	D2D1::Matrix3x2F oldTransform;
	pRenderTarget->GetTransform(&oldTransform);
	if (direction < 0)
	{
		D2D1_POINT_2F center = { (objectRect.left + objectRect.right) / 2, (objectRect.top + objectRect.bottom) / 2 };
		pRenderTarget->SetTransform(D2D1::Matrix3x2F::Scale(-1.0f, 1.0f, center) * oldTransform);
	}

	pRenderTarget->DrawBitmap(pTankBitmap, objectRect, 1.0F, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, frameRect);

	pRenderTarget->SetTransform(oldTransform);
	return true;
}

void Tank::SetAccel(float a)
{
	accel = a;
}

void Tank::Move(float speed)
{
	objectRect.left += speed;
	objectRect.right += speed;
}

D2D1_POINT_2F Tank::GetFirePoint()
{
	D2D1_POINT_2F point = { (direction > 0) ? objectRect.right : objectRect.left, objectRect.top + GetSize().y / 3 };
	return point;
}

void Tank::StopHorizontal()
{
	speed = 0;
}

void Tank::StopVertical()
{
	speedY = 0;
}
