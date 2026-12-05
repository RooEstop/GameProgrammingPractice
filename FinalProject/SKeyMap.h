#pragma once
#include "Scene.h"

class SKeyMap : public Scene
{
public:
	bool Update(float deltaTIme);
	bool Render(ObjectResource* resource);
	void OnKeyDown(WPARAM playerInput) override;
	void OnKeyUp(WPARAM playerInput) override;
	void OnMouseDown(float x, float y) override;
	void OnEnter() override;

private:
	void DrawKey(ObjectResource* resource, D2D1_RECT_F keyRect, const wchar_t* keyText);
	void StartGame();

	float elapsedTime = 0;		
	float inputDelay = 0.3f;	

	// Color
	D2D1_COLOR_F backgroundColor = { 0.0f, 0.0f, 0.0f, 1.0f };
	D2D1_COLOR_F keyColor = { 0.5f, 0.5f, 0.5f, 1.0f };
	D2D1_COLOR_F textColor = { 1.0f, 1.0f, 1.0f, 1.0f };
};
