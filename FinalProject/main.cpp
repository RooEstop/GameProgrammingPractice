#include <windows.h>
#include <windowsx.h>
#include <d2d1.h>
#include <math.h>
#include <wincodec.h>
#include <dwrite.h>
#include "Actor.h"
#include "Tank.h"
#include "Obstacle.h"
#include "CannonBall.h"
#include "Scene.h"
#include "SMainMenu.h"
#include "SKeyMap.h"
#include "SInGame.h"

#pragma comment(lib, "d2d1")
#pragma comment(lib,"WindowsCodecs")
#pragma comment(lib, "dwrite")
#pragma comment(lib, "xaudio2")

#define SAFE_RELEASE(p) { if(p) { (p)->Release(); (p)=NULL; } }

HRESULT LoadBitmapFromResource(ID2D1RenderTarget* pRenderTarget, IWICImagingFactory* pIWICFactory, PCWSTR resourceName, PCWSTR resourceType, UINT destinationWidth, UINT destinationHeight, ID2D1Bitmap** ppBitmap);
HRESULT LoadSoundFromResource(PCWSTR resourceName, PCWSTR resourceType, WAVEFORMATEX* pWaveFormat, XAUDIO2_BUFFER* pBuffer);

class MyApp
{
public:
	MyApp() {};
	~MyApp() { DiscardDeviceResource(); DiscardAppResource(); delete pMainMenu; delete pKeyMap; delete pInGame; };
	bool Initialize(HINSTANCE hInstance);
	bool Update(float timeDelta);
	void Render();

private:
	static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
	void OnResize();
	bool CreateAppResource();
	void DiscardAppResource();
	bool CreateDeviceResource();
	void DiscardDeviceResource();
	void OnKeyDown(WPARAM wParam);
	void OnKeyUp(WPARAM wParam);
	void OnMouseMove(LPARAM lParam);
	void OnMouseDown(LPARAM lParam);
	void ChangeScene(SceneID sceneID);

private:
	HWND hWnd = NULL;
	ID2D1Factory* pD2DFactory = NULL;
	//ID2D1HwndRenderTarget* pRenderTarget = NULL;
	IWICImagingFactory* pWICFactory = NULL;
	IDWriteFactory* pDWriteFactory = NULL;
	IXAudio2* pXAudio2 = NULL;
	IXAudio2MasteringVoice* pMasteringVoice = NULL;
	SoundResource sound = {};
	//ID2D1SolidColorBrush* pCommonBrush = NULL;
	//ID2D1Bitmap* pTankBitmap = NULL;
	ObjectResource resource = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
	//ID2D1BitmapBrush* pBitmapBrush = NULL;

	// GameObject
	Actor* ground = NULL;
	Tank* playerTank = NULL;
	std::vector<Obstacle*> obstacles;
	CannonBall* playerCannonBall = NULL;

	// Scene
	Scene* pGameScreen = NULL;
	SMainMenu* pMainMenu = NULL;
	SKeyMap* pKeyMap = NULL;
	SInGame* pInGame = NULL;

	// Color
	D2D1_COLOR_F groundColor = { 0.48f, 0.32f, 0.19f, 1.0f };
	D2D1::ColorF skyColor = D2D1::ColorF(0x87CEEB);
};

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	MyApp myApp;
	if (!myApp.Initialize(hInstance)) return 1;

	// Time 선언
	LARGE_INTEGER nPrevTime;
	LARGE_INTEGER nFrequency;
	// Time 초기화
	QueryPerformanceFrequency(&nFrequency);
	QueryPerformanceCounter(&nPrevTime);

	MSG msg = {};
	while (msg.message != WM_QUIT)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE) != 0)
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		else
		{
			// Time 갱신
			LARGE_INTEGER CurrentTime;
			QueryPerformanceCounter(&CurrentTime);
			float timeDelta = (float)((double)(CurrentTime.QuadPart - nPrevTime.QuadPart) / (double)(nFrequency.QuadPart));
			nPrevTime = CurrentTime;

			// 갱신 함수를 호출한다. false가 리턴되면 종료한다.
			if (!myApp.Update(timeDelta)) break;

			myApp.Render();
		}
	}
	return 0;
}

bool MyApp::Initialize(HINSTANCE hInstance)
{
	WNDCLASS wc = {};
	wc.lpfnWndProc = MyApp::WndProc;
	wc.cbWndExtra = sizeof(LONG_PTR);
	wc.hInstance = hInstance;
	wc.lpszClassName = L"MyApp";
	RegisterClass(&wc);

	hWnd = CreateWindow(L"MyApp", L"MyApp", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 960, 600, NULL, NULL, hInstance, this);
	if (!hWnd) return false;

	ShowWindow(hWnd, SW_SHOWNORMAL);
	UpdateWindow(hWnd);

	// Initialize Scene
	pMainMenu = new SMainMenu();
	pKeyMap = new SKeyMap();
	pInGame = new SInGame();

	// Initialize GameObject
	pInGame->Initialize();

	if (!CreateAppResource()) return false;
	pInGame->SetSoundResource(&sound);

	// 메인 화면에서 시작
	ChangeScene(SceneID::MainMenu);
	return true;
}

LRESULT CALLBACK MyApp::WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if (uMsg == WM_CREATE)
	{
		CREATESTRUCT* pCreate = (CREATESTRUCT*)lParam;
		MyApp* pMyApp = (MyApp*)pCreate->lpCreateParams;
		SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)pMyApp);
		return 0;
	}

	MyApp* pMyApp = (MyApp*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
	if (!pMyApp)
	{
		return DefWindowProc(hWnd, uMsg, wParam, lParam);
	}

	switch (uMsg)
	{
	case WM_SIZE:
	{
		pMyApp->OnResize();
		return 0;
	}
	case WM_DESTROY:
	{
		PostQuitMessage(0);
		return 0;
	}
	case WM_KEYDOWN:
	{
		pMyApp->OnKeyDown(wParam);
		return 0;
	}
	case WM_KEYUP:
	{
		pMyApp->OnKeyUp(wParam);
		return 0;
	}
	case WM_MOUSEMOVE:
	{
		pMyApp->OnMouseMove(lParam);
		return 0;
	}
	case WM_LBUTTONDOWN:
	{
		pMyApp->OnMouseDown(lParam);
		return 0;
	}
	}
	return DefWindowProc(hWnd, uMsg, wParam, lParam);
}

void MyApp::OnResize()
{
	if (!resource.pRenderTarget) return;

	RECT rc;
	GetClientRect(hWnd, &rc);
	D2D1_SIZE_U size = D2D1::SizeU(rc.right - rc.left, rc.bottom - rc.top);
	resource.pRenderTarget->Resize(size);
}

bool MyApp::CreateAppResource()
{
	CoInitialize(NULL); 
	
	HRESULT hr = S_OK;
	hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &pD2DFactory);
	if (FAILED(hr)) return false;

	CoCreateInstance(CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&pWICFactory));

	// 텍스트 출력용 DirectWrite 팩토리 및 글꼴
	hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), reinterpret_cast<IUnknown**>(&pDWriteFactory));
	if (FAILED(hr)) return false;

	hr = pDWriteFactory->CreateTextFormat(L"Malgun Gothic", NULL, DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 48.0f, L"ko-kr", &(resource.pTitleTextFormat));
	if (FAILED(hr)) return false;
	hr = pDWriteFactory->CreateTextFormat(L"Malgun Gothic", NULL, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 22.0f, L"ko-kr", &(resource.pTextFormat));
	if (FAILED(hr)) return false;
	hr = pDWriteFactory->CreateTextFormat(L"Malgun Gothic", NULL, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 16.0f, L"ko-kr", &(resource.pSmallTextFormat));
	if (FAILED(hr)) return false;

	// 제목/일반 글꼴은 영역의 가운데에 출력
	resource.pTitleTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
	resource.pTitleTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
	resource.pTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
	resource.pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);

	// XAudio2 초기화 및 폭발음 로드 (사운드 장치가 없어도 게임은 실행되도록 실패 시 소리만 생략)
	hr = XAudio2Create(&pXAudio2, 0, XAUDIO2_DEFAULT_PROCESSOR);
	if (SUCCEEDED(hr)) hr = pXAudio2->CreateMasteringVoice(&pMasteringVoice);
	if (SUCCEEDED(hr))
	{
		WAVEFORMATEX waveFormat = {};
		hr = LoadSoundFromResource(L"ExplodeSound", L"WAVE", &waveFormat, &(sound.explodeBuffer));
		if (SUCCEEDED(hr)) pXAudio2->CreateSourceVoice(&(sound.pExplodeVoice), &waveFormat);
	}

	return true;
}

void MyApp::DiscardAppResource()
{
	if (sound.pExplodeVoice) { sound.pExplodeVoice->DestroyVoice(); sound.pExplodeVoice = NULL; }
	if (pMasteringVoice) { pMasteringVoice->DestroyVoice(); pMasteringVoice = NULL; }
	SAFE_RELEASE(pXAudio2);
	SAFE_RELEASE(pD2DFactory);
	SAFE_RELEASE(pWICFactory);
	SAFE_RELEASE(resource.pTitleTextFormat);
	SAFE_RELEASE(resource.pTextFormat);
	SAFE_RELEASE(resource.pSmallTextFormat);
	SAFE_RELEASE(pDWriteFactory);

	CoUninitialize();
}

bool MyApp::CreateDeviceResource()
{
	if (resource.pRenderTarget) return true;
	HRESULT hr = S_OK;
	RECT rc;
	GetClientRect(hWnd, &rc);
	D2D1_SIZE_U size = D2D1::SizeU(rc.right - rc.left, rc.bottom - rc.top);
	pD2DFactory->CreateHwndRenderTarget(
								D2D1::RenderTargetProperties(),
								D2D1::HwndRenderTargetProperties(hWnd, size),
								&(resource.pRenderTarget));

	if (resource.pTankBitmap) return true;
	hr = LoadBitmapFromResource(resource.pRenderTarget, pWICFactory, L"TankImage", L"Image", 0, 0, &(resource.pTankBitmap));
	if (SUCCEEDED(hr)) hr = LoadBitmapFromResource(resource.pRenderTarget, pWICFactory, L"CannonImage", L"Image", 0, 0, &(resource.pCannonBitmap));
	if (SUCCEEDED(hr)) hr = LoadBitmapFromResource(resource.pRenderTarget, pWICFactory, L"ObstacleImage", L"Image", 0, 0, &(resource.pObstacleBitmap));

	resource.pRenderTarget->CreateSolidColorBrush(D2D1::ColorF(255, 255, 255), &(resource.pCommonBrush));
	
	if (FAILED(hr)) return false;
	return true;
}

void MyApp::DiscardDeviceResource()
{
	SAFE_RELEASE(resource.pRenderTarget);
	SAFE_RELEASE(resource.pTankBitmap);
	SAFE_RELEASE(resource.pCannonBitmap);
	SAFE_RELEASE(resource.pObstacleBitmap);
	SAFE_RELEASE(resource.pCommonBrush);
}

void MyApp::OnKeyDown(WPARAM wParam)
{
	pGameScreen->OnKeyDown(wParam);
}

void MyApp::OnKeyUp(WPARAM wParam)
{
	pGameScreen->OnKeyUp(wParam);
}

void MyApp::OnMouseMove(LPARAM lParam)
{
	pGameScreen->OnMouseMove((float)GET_X_LPARAM(lParam), (float)GET_Y_LPARAM(lParam));
}

void MyApp::OnMouseDown(LPARAM lParam)
{
	pGameScreen->OnMouseDown((float)GET_X_LPARAM(lParam), (float)GET_Y_LPARAM(lParam));
}

void MyApp::ChangeScene(SceneID sceneID)
{
	switch (sceneID)
	{
	case SceneID::MainMenu:
	{
		pGameScreen = pMainMenu;
		break;
	}
	case SceneID::KeyMap:
	{
		pGameScreen = pKeyMap;
		break;
	}
	case SceneID::InGame:
	{
		pGameScreen = pInGame;
		break;
	}
	default:
		return;
	}
	pGameScreen->ResetNextScene();
	pGameScreen->OnEnter();
}

float GetPosInterp(float t, float s, float e)
{
	return 0;
}

bool MyApp::Update(float deltaTime)
{
	pGameScreen->Update(deltaTime);

	// Scene 전환 요청 처리
	SceneID nextScene = pGameScreen->GetNextScene();
	if (nextScene != SceneID::None)
	{
		pGameScreen->ResetNextScene();
		if (nextScene == SceneID::Exit)
		{
			DestroyWindow(hWnd);
			return false;	// 게임 종료
		}
		ChangeScene(nextScene);
	}
	return true;
}

void MyApp::Render()
{
	if (!CreateDeviceResource()) return;

	resource.pRenderTarget->BeginDraw(); // 그리기를 준비함.
	resource.pRenderTarget->SetTransform(D2D1::Matrix3x2F::Identity()); // 변환을 항등행렬로 리셋함.
	resource.pRenderTarget->Clear(skyColor); // 렌더타겟을 클리어함.

	// 그리기 영역
	pGameScreen->Render(&resource);
	// 그리기 영역 끝

	HRESULT hr = resource.pRenderTarget->EndDraw();
	if (hr == D2DERR_RECREATE_TARGET) DiscardDeviceResource();
}

HRESULT LoadBitmapFromResource(ID2D1RenderTarget* pRenderTarget, IWICImagingFactory* pIWICFactory, PCWSTR resourceName, PCWSTR resourceType, UINT destinationWidth, UINT destinationHeight, ID2D1Bitmap** ppBitmap)
{
	// 이 함수는 응용 프로그램의 리소스로부터 이미지를 로드하여 D2D 비트맵 ID2D1Bitmap 객체를 생성함.
	IWICBitmapDecoder* pDecoder = NULL;
	IWICBitmapFrameDecode* pSource = NULL;
	IWICStream* pStream = NULL;
	IWICFormatConverter* pConverter = NULL;
	IWICBitmapScaler* pScaler = NULL;

	HRSRC imageResHandle = NULL;
	HGLOBAL imageResDataHandle = NULL;
	void* pImageFile = NULL;
	DWORD imageFileSize = 0;

	// 리소스를 찾음.
	imageResHandle = FindResourceW(NULL, resourceName, resourceType);
	HRESULT hr = imageResHandle ? S_OK : E_FAIL;
	if (FAILED(hr)) return hr;

	// 리소스를 로드함.
	imageResDataHandle = LoadResource(NULL, imageResHandle);
	hr = imageResDataHandle ? S_OK : E_FAIL;
	if (FAILED(hr)) return hr;

	// 리소스를 잠그고 메모리 포인터를 얻어옴.
	pImageFile = LockResource(imageResDataHandle);
	hr = pImageFile ? S_OK : E_FAIL;
	if (FAILED(hr)) return hr;

	// 이미지 크기를 계산함
	imageFileSize = SizeofResource(NULL, imageResHandle);
	hr = imageFileSize ? S_OK : E_FAIL;
	if (FAILED(hr)) return hr;

	// 리소스를 메모리에 매핑하기 위해서 WIC 스트림 객체를 생성함.
	hr = pIWICFactory->CreateStream(&pStream);
	if (FAILED(hr)) return hr;

	// 스트림을 초기화함.
	hr = pStream->InitializeFromMemory(reinterpret_cast<BYTE*>(pImageFile), imageFileSize);
	if (FAILED(hr)) return hr;

	// 스트림에 대한 디코더를 생성함.
	hr = pIWICFactory->CreateDecoderFromStream(pStream, NULL, WICDecodeMetadataCacheOnLoad, &pDecoder);
	if (FAILED(hr)) return hr;

	// 첫 번째 프레임을 얻음.
	hr = pDecoder->GetFrame(0, &pSource);
	if (FAILED(hr)) return hr;

	// 이미지 포맷을 32bppPBGRA로 변환함 (DXGI_FORMAT_B8G8R8A8_UNORM + D2D1_ALPHA_MODE_PREMULTIPLIED).
	hr = pIWICFactory->CreateFormatConverter(&pConverter);
	if (FAILED(hr)) return hr;

	// 너비와 높이 중에 하나 이상이 명시되어 있으면, IWICBitmapScaler를 생성하고 이를 사용해서 이미지를 리사이즈함.
	if (destinationWidth != 0 || destinationHeight != 0)
	{
		UINT originalWidth, originalHeight;
		hr = pSource->GetSize(&originalWidth, &originalHeight);
		if (FAILED(hr)) return hr;

		if (destinationWidth == 0) // 높이가 명시된 값으로 정해지고, 너비는 비율만큼 자동으로 계산됨.
		{
			FLOAT scalar = static_cast<FLOAT>(destinationHeight) / static_cast<FLOAT>(originalHeight);
			destinationWidth = static_cast<UINT>(scalar * static_cast<FLOAT>(originalWidth));
		}
		else if (destinationHeight == 0) // 너비가 명시된 값으로 정해지고, 높이는 비율만큼 자동으로 계산됨.
		{
			FLOAT scalar = static_cast<FLOAT>(destinationWidth) / static_cast<FLOAT>(originalWidth);
			destinationHeight = static_cast<UINT>(scalar * static_cast<FLOAT>(originalHeight));
		}

		hr = pIWICFactory->CreateBitmapScaler(&pScaler);
		if (FAILED(hr)) return hr;

		hr = pScaler->Initialize(pSource, destinationWidth, destinationHeight, WICBitmapInterpolationModeCubic);
		if (FAILED(hr)) return hr;

		hr = pConverter->Initialize(pScaler, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, NULL, 0.f, WICBitmapPaletteTypeMedianCut);
		if (FAILED(hr)) return hr;
	}
	else // 너비와 높이가 모두 0이면, 크기 변화가 없음을 의미하며, 이미지를 스케일하지 않고 원본 크기로 생성함.
	{
		hr = pConverter->Initialize(pSource, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, NULL, 0.f, WICBitmapPaletteTypeMedianCut);
		if (FAILED(hr)) return hr;
	}

	// WIC 비트맵으로부터 D2D 비트맵인 ID2D1Bitmap 객체를 생성함.
	hr = pRenderTarget->CreateBitmapFromWicBitmap(pConverter, NULL, ppBitmap);
	if (FAILED(hr)) return hr;

	SAFE_RELEASE(pDecoder);
	SAFE_RELEASE(pSource);
	SAFE_RELEASE(pStream);
	SAFE_RELEASE(pConverter);
	SAFE_RELEASE(pScaler);

	return hr;
}

HRESULT LoadSoundFromResource(PCWSTR resourceName, PCWSTR resourceType, WAVEFORMATEX* pWaveFormat, XAUDIO2_BUFFER* pBuffer)
{
	// 이 함수는 응용 프로그램의 리소스로부터 PCM WAV 파일을 찾아 XAudio2 버퍼로 사용할 수 있게 함.
	// 리소스 메모리는 프로그램이 끝날 때까지 유지되므로 데이터를 복사하지 않고 그대로 가리킴.

	// 리소스를 찾고 로드함.
	HRSRC soundResHandle = FindResourceW(NULL, resourceName, resourceType);
	if (!soundResHandle) return E_FAIL;
	HGLOBAL soundResDataHandle = LoadResource(NULL, soundResHandle);
	if (!soundResDataHandle) return E_FAIL;
	BYTE* pSoundFile = (BYTE*)LockResource(soundResDataHandle);
	DWORD soundFileSize = SizeofResource(NULL, soundResHandle);
	if (!pSoundFile || soundFileSize < 12) return E_FAIL;

	// RIFF / WAVE 헤더 확인
	if (memcmp(pSoundFile, "RIFF", 4) != 0 || memcmp(pSoundFile + 8, "WAVE", 4) != 0) return E_FAIL;

	// 청크를 순회하며 fmt (포맷)와 data (PCM 데이터)를 찾음.
	bool foundFormat = false;
	bool foundData = false;
	DWORD offset = 12;
	while (offset + 8 <= soundFileSize)
	{
		BYTE* pChunk = pSoundFile + offset;
		DWORD chunkSize = *(DWORD*)(pChunk + 4);
		if (offset + 8 + chunkSize > soundFileSize) break;

		if (memcmp(pChunk, "fmt ", 4) == 0 && chunkSize >= 16)
		{
			memcpy(pWaveFormat, pChunk + 8, 16);
			pWaveFormat->cbSize = 0;
			foundFormat = true;
		}
		else if (memcmp(pChunk, "data", 4) == 0)
		{
			*pBuffer = {};
			pBuffer->pAudioData = pChunk + 8;
			pBuffer->AudioBytes = chunkSize;
			pBuffer->Flags = XAUDIO2_END_OF_STREAM;
			foundData = true;
		}
		offset += 8 + chunkSize + (chunkSize & 1);	// 청크는 2바이트 단위로 정렬됨
	}

	return (foundFormat && foundData) ? S_OK : E_FAIL;
}
