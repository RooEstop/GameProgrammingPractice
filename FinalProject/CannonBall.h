#pragma once
#include "Actor.h"

// 포탄. 포물선을 그리며 날아가고, 땅이나 상자에 닿으면 폭발함
class CannonBall :	public Actor
{
public:
	CannonBall(float centerX, float centerY, int direction) {
		objectRect.left = centerX - radius;
		objectRect.top = centerY - radius;
		objectRect.right = centerX + radius;
		objectRect.bottom = centerY + radius;
		speedX = launchSpeedX * direction;
		speedY = launchSpeedY;
	}
	bool Update(float deltaTime);
	bool Render(ID2D1RenderTarget* pRenderTarget, ID2D1SolidColorBrush* pCommonBrush, ID2D1Bitmap* pCannonBitmap);

	void Explode();
	bool IsFlying() { return state == STATE_FLYING; }
	bool IsFinished() { return state == STATE_FINISHED; }

private:
	enum BallState { STATE_FLYING, STATE_EXPLODING, STATE_FINISHED };

	BallState state = STATE_FLYING;
	float radius = 9;
	float speedX = 0;
	float speedY = 0;
	float launchSpeedX = 520;
	float launchSpeedY = -150;
	float gravity = 600;
	float flyTime = 0;
	float maxFlyTime = 5;

	// 폭발 효과
	float explosionTime = 0;
	float explosionDuration = 0.35f;
	float explosionRadius = 45;

	// 이미지에서 실제 포탄이 그려진 영역 (투명 여백 제외)
	const D2D1_RECT_F imageRect = { 546, 300, 988, 739 };

	// Color
	D2D1_COLOR_F explosionColor = { 1.0f, 0.55f, 0.1f, 1.0f };
	D2D1_COLOR_F explosionCoreColor = { 1.0f, 0.95f, 0.5f, 1.0f };
};
