#include "Obstacle.h"

bool Obstacle::Update(float deltaTime)
{
	// 파괴된 상자는 제자리에서 페이드 아웃만 진행
	if (isDestroyed)
	{
		fadeTime += deltaTime;
		return true;
	}

	// 중력 (땅/상자와의 충돌은 SInGame에서 처리)
	speedY += gravity * deltaTime;
	Translate(0, speedY * deltaTime);
	return true;
}

bool Obstacle::Render(ID2D1RenderTarget* pRenderTarget, ID2D1Bitmap* pObstacleBitmap, ID2D1SolidColorBrush* pCommonBrush)
{
	if (!isDestroyed)
	{
		pRenderTarget->DrawBitmap(pObstacleBitmap, objectRect, 1.0F, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, imageRect);
		return true;
	}

	// 불투명 마스크 : 상자 이미지의 알파를 마스크로 사용하여 상자 모양대로 흰색을 칠함
	// 시간이 지날수록 브러시의 불투명도를 낮춰 상자가 하얗게 번쩍인 뒤 사라지도록 함
	float alpha = 1.0f - fadeTime / fadeDuration;
	if (alpha <= 0) return true;

	pCommonBrush->SetColor(D2D1::ColorF(flashColor.r, flashColor.g, flashColor.b, alpha));

	// FillOpacityMask는 앨리어스 모드에서만 동작함
	D2D1_ANTIALIAS_MODE oldMode = pRenderTarget->GetAntialiasMode();
	pRenderTarget->SetAntialiasMode(D2D1_ANTIALIAS_MODE_ALIASED);
	pRenderTarget->FillOpacityMask(pObstacleBitmap, pCommonBrush, D2D1_OPACITY_MASK_CONTENT_GRAPHICS, &objectRect, &imageRect);
	pRenderTarget->SetAntialiasMode(oldMode);

	return true;
}

void Obstacle::Destroy()
{
	if (isDestroyed) return;
	isDestroyed = true;
	fadeTime = 0;
}

void Obstacle::Land(float groundTop)
{
	Translate(0, groundTop - objectRect.bottom);
	speedY = 0;
}
