#pragma once
#include <algorithm>
#include "Actor.h"

class Tank : public Actor
{
public:
	Tank(float x, float y, float width, float height) {
		objectRect.left = x;
		objectRect.top = y;
		objectRect.bottom = objectRect.top + height;
		objectRect.right = objectRect.left + width;
	}
	bool Update(float deltaTime);
	bool Render(ID2D1RenderTarget* pRenderTarget, ID2D1Bitmap* pTankBitmap);

	void SetAccel(float a);
	void Move(float speed);

	D2D1_POINT_2F GetFirePoint();	// 포탄 발사 위치 (바라보는 쪽 끝)
	int GetDirection() { return direction; }
	void StopHorizontal();			
	void StopVertical();			

private:
	int frameNum = 0;
	float frameDistance = 0;		// 바퀴 애니메이션용 이동 거리 누적
	float accel = 0;
	float speed = 0;
	float friction = 4;
	float maxSpeed = 200;
	float speedY = 0;
	float gravity = 980;
	int direction = 1;				// 1 : 오른쪽, -1 : 왼쪽
};
