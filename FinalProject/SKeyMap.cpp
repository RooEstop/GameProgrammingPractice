#include "SKeyMap.h"
#include <string.h>
#include <math.h>

bool SKeyMap::Update(float deltaTime)
{
	elapsedTime += deltaTime;
	return 1;
}

bool SKeyMap::Render(ObjectResource* resource)
{
	ID2D1HwndRenderTarget* pRenderTarget = resource->pRenderTarget;
	ID2D1SolidColorBrush* pBrush = resource->pCommonBrush;
	D2D1_SIZE_F screenSize = pRenderTarget->GetSize();
	float centerX = screenSize.width / 2;

	pRenderTarget->Clear(backgroundColor);

	// 제목
	D2D1_RECT_F titleRect = { 0, screenSize.height * 0.08f, screenSize.width, screenSize.height * 0.25f };
	pBrush->SetColor(textColor);
	const wchar_t* title = L"조작법";
	pRenderTarget->DrawText(title, (UINT32)wcslen(title), resource->pTitleTextFormat, titleRect, pBrush);

	float keySize = 56.0f;
	float descLeft = centerX - 20;
	float descRight = centerX + 260;

	// 좌/우 방향키 : 이동
	float rowTop = screenSize.height * 0.32f;
	DrawKey(resource, { centerX - 200, rowTop, centerX - 200 + keySize, rowTop + keySize }, L"←");
	DrawKey(resource, { centerX - 130, rowTop, centerX - 130 + keySize, rowTop + keySize }, L"→");
	const wchar_t* moveText = L"탱크 좌 / 우 이동";
	pBrush->SetColor(textColor);
	pRenderTarget->DrawText(moveText, (UINT32)wcslen(moveText), resource->pTextFormat, { descLeft, rowTop, descRight, rowTop + keySize }, pBrush);

	// 스페이스바 : 포탄 발사
	rowTop = screenSize.height * 0.50f;
	DrawKey(resource, { centerX - 200, rowTop, centerX - 74, rowTop + keySize }, L"Space");
	const wchar_t* fireText = L"포탄 발사";
	pBrush->SetColor(textColor);
	pRenderTarget->DrawText(fireText, (UINT32)wcslen(fireText), resource->pTextFormat, { descLeft, rowTop, descRight, rowTop + keySize }, pBrush);

	// 시작 문구 (깜빡임)
	float alpha = 0.55f + 0.45f * cosf(elapsedTime * 4.0f);
	D2D1_RECT_F startRect = { 0, screenSize.height * 0.75f, screenSize.width, screenSize.height * 0.85f };
	pBrush->SetColor(D2D1::ColorF(textColor.r, textColor.g, textColor.b, alpha));
	const wchar_t* startText = L"Press Any Button to Start";
	pRenderTarget->DrawText(startText, (UINT32)wcslen(startText), resource->pTextFormat, startRect, pBrush);

	return 1;
}

void SKeyMap::OnKeyDown(WPARAM playerInput)
{
	// 아무 키나 누르면 인게임 화면으로 넘어감
	StartGame();
}

void SKeyMap::OnKeyUp(WPARAM playerInput)
{
}

void SKeyMap::OnMouseDown(float x, float y)
{
	StartGame();
}

void SKeyMap::OnEnter()
{
	elapsedTime = 0;
}

void SKeyMap::DrawKey(ObjectResource* resource, D2D1_RECT_F keyRect, const wchar_t* keyText)
{
	ID2D1HwndRenderTarget* pRenderTarget = resource->pRenderTarget;
	ID2D1SolidColorBrush* pBrush = resource->pCommonBrush;

	D2D1_ROUNDED_RECT roundRect = { keyRect, 6.0f, 6.0f };
	pBrush->SetColor(keyColor);
	pRenderTarget->FillRoundedRectangle(roundRect, pBrush);
	pBrush->SetColor(textColor);
	pRenderTarget->DrawRoundedRectangle(roundRect, pBrush, 2.0f);
	pRenderTarget->DrawText(keyText, (UINT32)wcslen(keyText), resource->pTextFormat, keyRect, pBrush);
}

void SKeyMap::StartGame()
{
	if (elapsedTime < inputDelay) return;
	nextScene = SceneID::InGame;
}
