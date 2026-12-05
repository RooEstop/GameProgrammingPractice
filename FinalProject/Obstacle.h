#pragma once
#include "Actor.h"

// 장애물(상자). 중력을 받으며 땅이나 다른 상자 위에 놓임
class Obstacle : public Actor
{
public:
	Obstacle(float x, float y, float width, float height) {
		objectRect.left = x;
		objectRect.top = y;
		objectRect.bottom = objectRect.top + height;
		objectRect.right = objectRect.left + width;
	}
	bool Update(float deltaTime);
	bool Render(ID2D1RenderTarget* pRenderTarget, ID2D1Bitmap* pObstacleBitmap, ID2D1SolidColorBrush* pCommonBrush);

	void Land(float groundTop);		// groundTop 위에 올려놓고 낙하를 멈춤
	void Destroy();					// 포탄에 맞음 -> 페이드 아웃 시작
	bool IsDestroyed() { return isDestroyed; }			// 파괴됨 (더 이상 충돌하지 않음)
	bool IsFinished() { return fadeTime >= fadeDuration; }	// 페이드 아웃이 끝나 제거해도 됨

	static constexpr float aspectRatio = 365.0f / 614.0f;	// 상자 이미지의 높이 / 너비

private:
	float speedY = 0;
	float gravity = 980;

	// 파괴 시 페이드 아웃
	bool isDestroyed = false;
	float fadeTime = 0;
	float fadeDuration = 0.4f;
	D2D1_COLOR_F flashColor = { 1.0f, 1.0f, 1.0f, 1.0f };

	// 이미지에서 실제 상자가 그려진 영역 (투명 여백 제외)
	const D2D1_RECT_F imageRect = { 461, 343, 1075, 708 };
};
