#include "SMainMenu.h"
#include <string.h>

bool SMainMenu::Update(float deltaTime)
{
	return 1;
}

bool SMainMenu::Render(ObjectResource* resource)
{
	ID2D1HwndRenderTarget* pRenderTarget = resource->pRenderTarget;
	ID2D1SolidColorBrush* pBrush = resource->pCommonBrush;
	D2D1_SIZE_F screenSize = pRenderTarget->GetSize();

	// 검은 배경
	pRenderTarget->Clear(backgroundColor);

	// 타이틀
	D2D1_RECT_F titleRect = { 0, screenSize.height * 0.15f, screenSize.width, screenSize.height * 0.35f };
	pBrush->SetColor(textColor);
	const wchar_t* title = L"TANK GAME";
	pRenderTarget->DrawText(title, (UINT32)wcslen(title), resource->pTitleTextFormat, titleRect, pBrush);

	// 버튼 (마우스가 올라가면 진회색으로 하이라이트)
	LayoutButtons(screenSize);
	for (int i = 0; i < BUTTON_COUNT; i++)
	{
		D2D1_ROUNDED_RECT roundRect = { buttonRect[i], 8.0f, 8.0f };
		pBrush->SetColor(i == hoverButton ? buttonHighlightColor : buttonColor);
		pRenderTarget->FillRoundedRectangle(roundRect, pBrush);

		pBrush->SetColor(textColor);
		pRenderTarget->DrawText(buttonText[i], (UINT32)wcslen(buttonText[i]), resource->pTextFormat, buttonRect[i], pBrush);
	}

	return 1;
}

void SMainMenu::OnKeyDown(WPARAM playerInput)
{
	switch (playerInput)
	{
	case VK_UP:
	{
		hoverButton = (hoverButton <= BUTTON_START) ? BUTTON_EXIT : hoverButton - 1;
		return;
	}
	case VK_DOWN:
	{
		hoverButton = (hoverButton == BUTTON_NONE || hoverButton >= BUTTON_EXIT) ? BUTTON_START : hoverButton + 1;
		return;
	}
	case VK_RETURN:
	{
		SelectButton(hoverButton);
		return;
	}
	}
}

void SMainMenu::OnKeyUp(WPARAM playerInput)
{
}

void SMainMenu::OnMouseMove(float x, float y)
{
	hoverButton = GetButtonAt(x, y);
}

void SMainMenu::OnMouseDown(float x, float y)
{
	SelectButton(GetButtonAt(x, y));
}

void SMainMenu::OnEnter()
{
	hoverButton = BUTTON_NONE;
}

// 화면 크기에 맞춰 버튼 위치를 계산함
void SMainMenu::LayoutButtons(D2D1_SIZE_F screenSize)
{
	float buttonWidth = 240.0f;
	float buttonHeight = 56.0f;
	float gap = 24.0f;
	float left = (screenSize.width - buttonWidth) / 2;
	float top = screenSize.height * 0.5f;

	for (int i = 0; i < BUTTON_COUNT; i++)
	{
		buttonRect[i].left = left;
		buttonRect[i].top = top + (buttonHeight + gap) * i;
		buttonRect[i].right = left + buttonWidth;
		buttonRect[i].bottom = buttonRect[i].top + buttonHeight;
	}
}

int SMainMenu::GetButtonAt(float x, float y)
{
	for (int i = 0; i < BUTTON_COUNT; i++)
	{
		if (x >= buttonRect[i].left && x <= buttonRect[i].right && y >= buttonRect[i].top && y <= buttonRect[i].bottom)
			return i;
	}
	return BUTTON_NONE;
}

void SMainMenu::SelectButton(int button)
{
	switch (button)
	{
	case BUTTON_START:
	{
		nextScene = SceneID::KeyMap;	// 게임 시작 -> 키 설명 화면
		return;
	}
	case BUTTON_EXIT:
	{
		nextScene = SceneID::Exit;		// 게임 종료
		return;
	}
	}
}
