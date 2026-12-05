#pragma once
#include "Scene.h"

class SMainMenu : public Scene
{
public:
	bool Update(float deltaTIme);
	bool Render(ObjectResource* resource);
	void OnKeyDown(WPARAM playerInput) override;
	void OnKeyUp(WPARAM playerInput) override;
	void OnMouseMove(float x, float y) override;
	void OnMouseDown(float x, float y) override;
	void OnEnter() override;

private:
	enum MenuButton { BUTTON_NONE = -1, BUTTON_START = 0, BUTTON_EXIT = 1, BUTTON_COUNT = 2 };

	void LayoutButtons(D2D1_SIZE_F screenSize);
	int GetButtonAt(float x, float y);
	void SelectButton(int button);

	D2D1_RECT_F buttonRect[BUTTON_COUNT] = {};
	const wchar_t* buttonText[BUTTON_COUNT] = { L"게임 시작", L"게임 종료" };
	int hoverButton = BUTTON_NONE;

	// Color
	D2D1_COLOR_F backgroundColor = { 0.0f, 0.0f, 0.0f, 1.0f };
	D2D1_COLOR_F buttonColor = { 0.5f, 0.5f, 0.5f, 1.0f };
	D2D1_COLOR_F buttonHighlightColor = { 0.25f, 0.25f, 0.25f, 1.0f };
	D2D1_COLOR_F textColor = { 1.0f, 1.0f, 1.0f, 1.0f };
};
