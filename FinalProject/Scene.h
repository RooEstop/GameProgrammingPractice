#pragma once
#include <d2d1.h>
#include <dwrite.h>
#include <xaudio2.h>

struct ObjectResource
{
	ID2D1HwndRenderTarget* pRenderTarget;
	ID2D1SolidColorBrush* pCommonBrush;
	ID2D1Bitmap* pTankBitmap;
	ID2D1Bitmap* pCannonBitmap;
	ID2D1Bitmap* pObstacleBitmap;
	IDWriteTextFormat* pTitleTextFormat;	
	IDWriteTextFormat* pTextFormat;			
	IDWriteTextFormat* pSmallTextFormat;	
};

struct SoundResource
{
	IXAudio2SourceVoice* pExplodeVoice;	
	XAUDIO2_BUFFER explodeBuffer;		
};

enum class SceneID
{
	None,
	MainMenu,
	KeyMap,
	InGame,
	Exit
};

class Scene
{
public:
	virtual ~Scene() {};
	virtual bool Update(float deltaTIme) = 0;
	virtual bool Render(ObjectResource* resource) = 0;

	virtual void OnKeyDown(WPARAM playerInput) = 0;
	virtual void OnKeyUp(WPARAM playerInput) = 0;

	virtual void OnMouseMove(float x, float y) {};
	virtual void OnMouseDown(float x, float y) {};

	virtual void OnEnter() {};

	SceneID GetNextScene() { return nextScene; }
	void ResetNextScene() { nextScene = SceneID::None; }

protected:
	SceneID nextScene = SceneID::None;
};
