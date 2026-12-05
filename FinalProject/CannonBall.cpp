#include "CannonBall.h"

bool CannonBall::Update(float deltaTime)
{
	switch (state)
	{
	case STATE_FLYING:
	{
		speedY += gravity * deltaTime;
		Translate(speedX * deltaTime, speedY * deltaTime);

		flyTime += deltaTime;
		if (flyTime > maxFlyTime) state = STATE_FINISHED;
		break;
	}
	case STATE_EXPLODING:
	{
		explosionTime += deltaTime;
		if (explosionTime >= explosionDuration) state = STATE_FINISHED;
		break;
	}
	}
	return true;
}

bool CannonBall::Render(ID2D1RenderTarget* pRenderTarget, ID2D1SolidColorBrush* pCommonBrush, ID2D1Bitmap* pCannonBitmap)
{
	D2D1_POINT_2F center = { (objectRect.left + objectRect.right) / 2, (objectRect.top + objectRect.bottom) / 2 };

	switch (state)
	{
	case STATE_FLYING:
	{
		pRenderTarget->DrawBitmap(pCannonBitmap, objectRect, 1.0F, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, imageRect);
		break;
	}
	case STATE_EXPLODING:
	{
		// 폭발 원이 커지면서 사라짐
		float t = explosionTime / explosionDuration;
		float r = explosionRadius * (0.3f + 0.7f * t);
		float alpha = 1.0f - t;

		pCommonBrush->SetColor(D2D1::ColorF(explosionColor.r, explosionColor.g, explosionColor.b, alpha));
		pRenderTarget->FillEllipse(D2D1::Ellipse(center, r, r), pCommonBrush);
		pCommonBrush->SetColor(D2D1::ColorF(explosionCoreColor.r, explosionCoreColor.g, explosionCoreColor.b, alpha));
		pRenderTarget->FillEllipse(D2D1::Ellipse(center, r * 0.5f, r * 0.5f), pCommonBrush);
		break;
	}
	}
	return true;
}

void CannonBall::Explode()
{
	if (state != STATE_FLYING) return;
	state = STATE_EXPLODING;
	explosionTime = 0;
}
