#pragma once
#include <random>
#include "Scene.h"
#include "Actor.h"
#include "Tank.h"
#include "Obstacle.h"
#include "CannonBall.h"

class SInGame : public Scene
{
public:
	~SInGame() { Release(); }
	bool Update(float deltaTIme);
	bool Render(ObjectResource* resource);
	void Initialize();
	void Release();

	void OnKeyDown(WPARAM playerInput) override;
	void OnKeyUp(WPARAM playerInput) override;
	void OnEnter() override;
	void SetSoundResource(SoundResource* sound) { pSound = sound; }
protected:
	void UpdateTankAccel();
	void Fire();
	void SpawnObstacles();
	void SpawnObstacle(float x);
	void ResolveCollision();
	void UpdateCannonBall(float deltaTime);
	void PlayExplodeSound();
	float GetMountainHeight(int layer, float x);
	void RenderMountain(ObjectResource* resource, int layer, float parallax, D2D1_COLOR_F color);
	void RenderFinishLine(ObjectResource* resource);	
	void RenderHUD(ObjectResource* resource);
	void RenderClear(ObjectResource* resource);

	// GameObject
	Actor* ground = NULL;
	Tank* playerTank = NULL;
	std::vector<Obstacle*> obstacles;
	CannonBall* playerCannonBall = NULL;

	// Sound
	SoundResource* pSound = NULL;

	// World
	const float groundTop = 400.0f;			
	const float groundHeight = 2000.0f;
	const float groundVisibleHeight = 110.0f;	
	const float tankSize = 125.0f;
	const float tankBottomPadding = 27.0f;	
	const float startX = 0.0f;				
	const float tankStartX = 150.0f;		
	const float finishX = 6000.0f;			
	float tankAccel = 150.0f;

	// Camera
	float cameraX = 0;
	float viewWidth = 640;
	float viewHeight = 480;

	std::mt19937 random;

	// Input
	bool leftPressed = false;
	bool rightPressed = false;

	// Game State
	bool isClear = false;		
	float playTime = 0;			
	float clearTime = 0;		
	int destroyedBoxCount = 0;

	// Color
	D2D1_COLOR_F groundColor = { 0.48f, 0.32f, 0.19f, 1.0f };
	D2D1::ColorF skyColor = D2D1::ColorF(0x87CEEB);
	D2D1_COLOR_F farMountainColor = { 0.47f, 0.62f, 0.76f, 1.0f };
	D2D1_COLOR_F nearMountainColor = { 0.36f, 0.56f, 0.42f, 1.0f };
	D2D1_COLOR_F finishColor = { 0.85f, 0.1f, 0.1f, 1.0f };
	D2D1_COLOR_F hudColor = { 0.1f, 0.1f, 0.1f, 1.0f };
	D2D1_COLOR_F textColor = { 1.0f, 1.0f, 1.0f, 1.0f };
};
