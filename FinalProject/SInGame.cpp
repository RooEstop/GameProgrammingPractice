#include "SInGame.h"
#include <algorithm>
#include <math.h>
#include <stdio.h>
#include <string.h>

bool SInGame::Update(float deltaTime)
{
	// 프레임이 크게 끊겼을 때 오브젝트가 서로 뚫고 지나가지 않도록 제한
	if (deltaTime > 0.05f) deltaTime = 0.05f;

	if (isClear) clearTime += deltaTime;
	else playTime += deltaTime;

	playerTank->Update(deltaTime);
	for (const auto& obj : obstacles)
	{
		obj->Update(deltaTime);
	}

	ResolveCollision();
	UpdateCannonBall(deltaTime);

	// 페이드 아웃이 끝난 상자 제거
	for (auto it = obstacles.begin(); it != obstacles.end();)
	{
		if ((*it)->IsFinished())
		{
			delete* it;
			it = obstacles.erase(it);
		}
		else ++it;
	}

	// 결승 지점에 도착하면 게임 종료
	D2D1_RECT_F tankRect = playerTank->GetHitBox();
	if (!isClear && tankRect.right >= finishX)
	{
		isClear = true;
		leftPressed = false;
		rightPressed = false;
		UpdateTankAccel();
	}

	// 카메라는 탱크를 따라감 (출발 지점보다 왼쪽은 많이 보이지 않도록 제한)
	cameraX = (tankRect.left + tankRect.right) / 2 - viewWidth / 3;
	if (cameraX < startX - 100) cameraX = startX - 100;

	// 땅은 항상 화면 전체를 덮도록 카메라를 따라감 -> 무한히 이어지는 것처럼 보임
	ground->SetCoordinate(cameraX - 100, groundTop, viewWidth + 200, groundHeight);
	ground->Update(deltaTime);

	return 1;
}

bool SInGame::Render(ObjectResource* resource)
{
	ID2D1HwndRenderTarget* pRenderTarget = resource->pRenderTarget;
	D2D1_SIZE_F screenSize = pRenderTarget->GetSize();
	viewWidth = screenSize.width;
	viewHeight = screenSize.height;

	pRenderTarget->Clear(skyColor);

	// 배경의 산 (멀리 있는 산일수록 느리게 움직임)
	RenderMountain(resource, 0, 0.15f, farMountainColor);
	RenderMountain(resource, 1, 0.4f, nearMountainColor);

	// 월드 좌표 -> 화면 좌표 (땅이 항상 화면 아래쪽에 위치하도록)
	D2D1::Matrix3x2F oldTransform;
	pRenderTarget->GetTransform(&oldTransform);
	float cameraY = groundTop + groundVisibleHeight - viewHeight;
	pRenderTarget->SetTransform(D2D1::Matrix3x2F::Translation(-cameraX, -cameraY) * oldTransform);

	ground->Render(pRenderTarget, resource->pCommonBrush);
	RenderFinishLine(resource);
	for (const auto& obj : obstacles)
	{
		obj->Render(pRenderTarget, resource->pObstacleBitmap, resource->pCommonBrush);
	}
	playerTank->Render(pRenderTarget, resource->pTankBitmap);
	if (playerCannonBall) playerCannonBall->Render(pRenderTarget, resource->pCommonBrush, resource->pCannonBitmap);

	pRenderTarget->SetTransform(oldTransform);

	RenderHUD(resource);
	if (isClear) RenderClear(resource);

	return true;
}

void SInGame::OnKeyDown(WPARAM playerInput)
{
	// 도착 후에는 Enter / ESC로 메인 화면으로 돌아감
	if (isClear)
	{
		if (clearTime > 0.5f && (playerInput == VK_RETURN || playerInput == VK_ESCAPE))
			nextScene = SceneID::MainMenu;
		return;
	}

	switch (playerInput)
	{
	case VK_LEFT:
	{
		leftPressed = true;
		UpdateTankAccel();
		return;
	}
	case VK_RIGHT:
	{
		rightPressed = true;
		UpdateTankAccel();
		return;
	}
	case VK_SPACE:
	{
		Fire();
		return;
	}
	case VK_ESCAPE:
	{
		nextScene = SceneID::MainMenu;
		return;
	}
	}
}

void SInGame::OnKeyUp(WPARAM playerInput)
{
	if (isClear) return;

	switch (playerInput)
	{
	case VK_LEFT:
	{
		leftPressed = false;
		UpdateTankAccel();
		return;
	}
	case VK_RIGHT:
	{
		rightPressed = false;
		UpdateTankAccel();
		return;
	}
	}
}

void SInGame::OnEnter()
{
	Initialize();
}

void SInGame::Initialize()
{
	Release();

	ground = new Actor(startX, groundTop, 1000, groundHeight, groundColor);
	playerTank = new Tank(tankStartX - tankSize / 2, groundTop - tankSize - 30, tankSize, tankSize);

	random.seed(std::random_device()());
	SpawnObstacles();

	leftPressed = false;
	rightPressed = false;
	isClear = false;
	playTime = 0;
	clearTime = 0;
	destroyedBoxCount = 0;
}

void SInGame::Release()
{
	delete ground;
	ground = NULL;
	delete playerTank;
	playerTank = NULL;
	delete playerCannonBall;
	playerCannonBall = NULL;
	for (auto& obj : obstacles)
	{
		delete obj;
	}
	obstacles.clear();
}

// 눌려있는 방향키에 따라 가속도를 정함 (좌/우 동시 입력 시 정지)
void SInGame::UpdateTankAccel()
{
	float direction = (rightPressed ? 1.0f : 0.0f) - (leftPressed ? 1.0f : 0.0f);
	playerTank->SetAccel(direction * tankAccel);
}

// 포탄은 한 번에 하나만 존재함 (이전 포탄이 폭발을 마쳐야 다시 발사 가능)
void SInGame::Fire()
{
	if (playerCannonBall) return;

	D2D1_POINT_2F firePoint = playerTank->GetFirePoint();
	playerCannonBall = new CannonBall(firePoint.x, firePoint.y, playerTank->GetDirection());
}

// 출발 지점과 결승 지점 사이에 상자를 배치함
void SInGame::SpawnObstacles()
{
	std::uniform_real_distribution<float> gap(350.0f, 700.0f);

	for (float x = tankStartX + 450; x < finishX - 300; x += gap(random))
	{
		SpawnObstacle(x);
	}
}

// x 위치에 상자를 1~2개 쌓아서 생성함
void SInGame::SpawnObstacle(float x)
{
	std::uniform_real_distribution<float> widthRange(85.0f, 110.0f);
	std::uniform_int_distribution<int> stackRange(1, 3);

	float width = widthRange(random);
	float height = width * Obstacle::aspectRatio;
	int stack = (stackRange(random) == 3) ? 2 : 1;
	for (int i = 0; i < stack; i++)
	{
		obstacles.push_back(new Obstacle(x - width / 2, groundTop - height * (i + 1), width, height));
	}
}

// 강체 충돌 처리. 땅 > 상자 > 탱크 순으로 강하므로 약한 쪽이 밀려남
void SInGame::ResolveCollision()
{
	// 상자 vs 땅, 상자 vs 상자 : 아래에 있는 상자부터 처리하여 위의 상자가 그 위에 올라가도록 함
	std::sort(obstacles.begin(), obstacles.end(), [](Obstacle* a, Obstacle* b) {
		return a->GetHitBox().bottom > b->GetHitBox().bottom;
	});
	for (size_t i = 0; i < obstacles.size(); i++)
	{
		Obstacle* box = obstacles[i];
		if (box->IsDestroyed()) continue;
		if (box->GetHitBox().bottom >= groundTop)
		{
			box->Land(groundTop);
		}
		for (size_t j = 0; j < i; j++)
		{
			if (obstacles[j]->IsDestroyed()) continue;
			D2D1_RECT_F below = obstacles[j]->GetHitBox();
			if (box->IsCollide(below))
			{
				box->Land(below.top);
			}
		}
	}

	// 탱크 vs 땅 : 탱크는 땅 위에서만 움직임
	D2D1_RECT_F tankRect = playerTank->GetHitBox();
	if (tankRect.bottom >= groundTop + tankBottomPadding)
	{
		playerTank->Translate(0, groundTop + tankBottomPadding - tankRect.bottom);
		playerTank->StopVertical();
	}

	// 출발 지점보다 왼쪽으로는 갈 수 없음
	tankRect = playerTank->GetHitBox();
	if (tankRect.left < startX)
	{
		playerTank->Translate(startX - tankRect.left, 0);
		playerTank->StopHorizontal();
	}

	// 탱크 vs 상자 : 탱크가 상자를 밀거나 넘어갈 수 없음 -> 탱크를 상자 밖으로 밀어냄
	for (const auto& obj : obstacles)
	{
		tankRect = playerTank->GetHitBox();
		if (obj->IsDestroyed() || !obj->IsCollide(tankRect)) continue;

		D2D1_RECT_F boxRect = obj->GetHitBox();
		float tankCenter = (tankRect.left + tankRect.right) / 2;
		float boxCenter = (boxRect.left + boxRect.right) / 2;
		float dx = (tankCenter < boxCenter) ? (boxRect.left - tankRect.right) : (boxRect.right - tankRect.left);
		playerTank->Translate(dx, 0);
		playerTank->StopHorizontal();
	}
}

// 포탄 vs 상자/땅 : 닿으면 폭발. 상자는 없어지고 땅은 영향 없음
void SInGame::UpdateCannonBall(float deltaTime)
{
	if (!playerCannonBall) return;

	playerCannonBall->Update(deltaTime);

	if (playerCannonBall->IsFlying())
	{
		for (const auto& obj : obstacles)
		{
			if (obj->IsDestroyed()) continue;
			if (playerCannonBall->IsCollide(obj->GetHitBox()))
			{
				playerCannonBall->Explode();
				PlayExplodeSound();
				obj->Destroy();		// 바로 지우지 않고 페이드 아웃 후 제거
				destroyedBoxCount++;
				break;
			}
		}
	}

	if (playerCannonBall->IsFlying() && playerCannonBall->GetHitBox().bottom >= groundTop)
	{
		D2D1_RECT_F ballRect = playerCannonBall->GetHitBox();
		playerCannonBall->Translate(0, groundTop - (ballRect.top + ballRect.bottom) / 2);
		playerCannonBall->Explode();
		PlayExplodeSound();
	}

	if (playerCannonBall->IsFinished())
	{
		delete playerCannonBall;
		playerCannonBall = NULL;
	}
}

// 폭발음 재생 (이전 폭발음이 재생 중이면 처음부터 다시 재생)
void SInGame::PlayExplodeSound()
{
	if (!pSound || !pSound->pExplodeVoice) return;

	pSound->pExplodeVoice->Stop(0);
	pSound->pExplodeVoice->FlushSourceBuffers();
	pSound->pExplodeVoice->SubmitSourceBuffer(&(pSound->explodeBuffer));
	pSound->pExplodeVoice->Start(0);
}

// 여러 사인파를 합성한 파동 함수로 산의 높이를 구함 -> x가 어디든 끊김 없이 무한히 이어짐
float SInGame::GetMountainHeight(int layer, float x)
{
	if (layer == 0)
	{
		return 150.0f + 55.0f * sinf(x * 0.0040f) + 30.0f * sinf(x * 0.0110f + 1.3f) + 10.0f * sinf(x * 0.0270f + 0.5f);
	}
	return 75.0f + 35.0f * sinf(x * 0.0070f + 2.0f) + 18.0f * sinf(x * 0.0190f) + 6.0f * sinf(x * 0.0500f + 1.0f);
}

// PathGeometry로 산의 윤곽을 그림 (parallax : 카메라 이동 대비 배경 이동 비율)
void SInGame::RenderMountain(ObjectResource* resource, int layer, float parallax, D2D1_COLOR_F color)
{
	ID2D1HwndRenderTarget* pRenderTarget = resource->pRenderTarget;
	ID2D1Factory* pFactory = NULL;
	ID2D1PathGeometry* pPathGeometry = NULL;
	ID2D1GeometrySink* pSink = NULL;

	pRenderTarget->GetFactory(&pFactory);
	if (FAILED(pFactory->CreatePathGeometry(&pPathGeometry)))
	{
		pFactory->Release();
		return;
	}

	float baseY = viewHeight - groundVisibleHeight;	// 화면상의 땅 윗면
	float scroll = cameraX * parallax;
	float step = 8.0f;

	if (SUCCEEDED(pPathGeometry->Open(&pSink)))
	{
		pSink->BeginFigure(D2D1::Point2F(0, baseY), D2D1_FIGURE_BEGIN_FILLED);
		for (float x = 0; x <= viewWidth + step; x += step)
		{
			pSink->AddLine(D2D1::Point2F(x, baseY - GetMountainHeight(layer, x + scroll)));
		}
		pSink->AddLine(D2D1::Point2F(viewWidth + step, baseY));
		pSink->EndFigure(D2D1_FIGURE_END_CLOSED);
		pSink->Close();
		pSink->Release();

		resource->pCommonBrush->SetColor(color);
		pRenderTarget->FillGeometry(pPathGeometry, resource->pCommonBrush);
	}

	pPathGeometry->Release();
	pFactory->Release();
}

// 결승 지점 : 땅을 가리키는 화살표와 Finish 글자
void SInGame::RenderFinishLine(ObjectResource* resource)
{
	ID2D1HwndRenderTarget* pRenderTarget = resource->pRenderTarget;
	ID2D1SolidColorBrush* pBrush = resource->pCommonBrush;
	ID2D1Factory* pFactory = NULL;
	ID2D1PathGeometry* pArrow = NULL;
	ID2D1GeometrySink* pSink = NULL;

	// 화살표가 위아래로 살짝 움직이도록 함
	float bounce = 8.0f * sinf(playTime * 4.0f);
	float tipY = groundTop - 10.0f + bounce;
	float shaftWidth = 14.0f;
	float headWidth = 40.0f;
	float headHeight = 40.0f;
	float arrowLength = 110.0f;

	pRenderTarget->GetFactory(&pFactory);
	if (SUCCEEDED(pFactory->CreatePathGeometry(&pArrow)))
	{
		if (SUCCEEDED(pArrow->Open(&pSink)))
		{
			pSink->BeginFigure(D2D1::Point2F(finishX, tipY), D2D1_FIGURE_BEGIN_FILLED);
			pSink->AddLine(D2D1::Point2F(finishX - headWidth / 2, tipY - headHeight));
			pSink->AddLine(D2D1::Point2F(finishX - shaftWidth / 2, tipY - headHeight));
			pSink->AddLine(D2D1::Point2F(finishX - shaftWidth / 2, tipY - arrowLength));
			pSink->AddLine(D2D1::Point2F(finishX + shaftWidth / 2, tipY - arrowLength));
			pSink->AddLine(D2D1::Point2F(finishX + shaftWidth / 2, tipY - headHeight));
			pSink->AddLine(D2D1::Point2F(finishX + headWidth / 2, tipY - headHeight));
			pSink->EndFigure(D2D1_FIGURE_END_CLOSED);
			pSink->Close();
			pSink->Release();

			pBrush->SetColor(finishColor);
			pRenderTarget->FillGeometry(pArrow, pBrush);
		}
		pArrow->Release();
	}
	pFactory->Release();

	D2D1_RECT_F textRect = { finishX - 150, tipY - arrowLength - 70, finishX + 150, tipY - arrowLength - 5 };
	const wchar_t* finishText = L"Finish";
	pBrush->SetColor(finishColor);
	pRenderTarget->DrawText(finishText, (UINT32)wcslen(finishText), resource->pTitleTextFormat, textRect, pBrush);
}

void SInGame::RenderHUD(ObjectResource* resource)
{
	ID2D1HwndRenderTarget* pRenderTarget = resource->pRenderTarget;
	ID2D1SolidColorBrush* pBrush = resource->pCommonBrush;

	D2D1_RECT_F tankRect = playerTank->GetHitBox();
	float remain = (finishX - tankRect.right) / 50.0f;
	if (remain < 0) remain = 0;

	wchar_t hudText[128];
	swprintf_s(hudText, L"결승까지 : %.0f m    시간 : %.1f 초    부순 상자 : %d", remain, playTime, destroyedBoxCount);
	pBrush->SetColor(hudColor);
	pRenderTarget->DrawText(hudText, (UINT32)wcslen(hudText), resource->pSmallTextFormat, { 12, 10, viewWidth - 12, 40 }, pBrush);

	const wchar_t* helpText = L"← → : 이동    Space : 발사    ESC : 메인 메뉴";
	pRenderTarget->DrawText(helpText, (UINT32)wcslen(helpText), resource->pSmallTextFormat, { 12, 34, viewWidth - 12, 64 }, pBrush);
}

// 결승 지점 도착 화면
void SInGame::RenderClear(ObjectResource* resource)
{
	ID2D1HwndRenderTarget* pRenderTarget = resource->pRenderTarget;
	ID2D1SolidColorBrush* pBrush = resource->pCommonBrush;

	pBrush->SetColor(D2D1::ColorF(0, 0, 0, 0.55f));
	pRenderTarget->FillRectangle({ 0, 0, viewWidth, viewHeight }, pBrush);

	pBrush->SetColor(textColor);
	const wchar_t* title = L"FINISH!";
	pRenderTarget->DrawText(title, (UINT32)wcslen(title), resource->pTitleTextFormat, { 0, viewHeight * 0.25f, viewWidth, viewHeight * 0.4f }, pBrush);

	wchar_t recordText[128];
	swprintf_s(recordText, L"기록 : %.1f 초    부순 상자 : %d", playTime, destroyedBoxCount);
	pRenderTarget->DrawText(recordText, (UINT32)wcslen(recordText), resource->pTextFormat, { 0, viewHeight * 0.45f, viewWidth, viewHeight * 0.55f }, pBrush);

	const wchar_t* backText = L"Press Enter to Main Menu";
	pRenderTarget->DrawText(backText, (UINT32)wcslen(backText), resource->pTextFormat, { 0, viewHeight * 0.65f, viewWidth, viewHeight * 0.75f }, pBrush);
}
