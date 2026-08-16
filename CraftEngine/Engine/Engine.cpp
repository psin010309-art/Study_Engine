#include "Engine.h"
#include <Level/Level.h>
#include <Core/Input.h>
#include <Render/Renderer.h>
#include <Windows.h> //프레임 시간을 계산하기 위해
#include <stdint.h>
#include <iostream>
#include <cassert>

namespace Craft
{
	//전역 객체는 객체 초기화 구문을 사용할 수 없다.
	Engine* Engine::instance = nullptr;

	Engine::Engine()
	{
		//어써트
		//Engine객체가 만들어질 때는 instance가 없어야 하므로 null로 설정.
		assert(!instance);

		//전역 객체를 현재 객체로 설정
		instance = this;

		//입력 객체 생성.
		input = std::make_unique<Input>();

		//랜더러 객체 생성.
		renderer = std::make_unique<Renderer>(Vector2(setting.width, setting.height));
	}


	Engine::~Engine()
	{
		//소멸자에서 다시 nullptr로 설정하여 메모리 해제 후 접근 방지
		instance = nullptr;
	}

	//메인 게임 루프 실행 함수. -> 게임 루프를 실행하기 위해
	void Engine::Run()
	{
		//윈도우즈가 제공하는 고해상도 타이머(하드웨어)
		
		//QueryPerformanceFrequency: 타이머 해상도 
		//처음 한 번만 실행됨.
		LARGE_INTEGER frequency;
		QueryPerformanceFrequency(&frequency);

		//예: 밀리세컨드(1/1000) 해상도 = 1000
		//현재 시간 확인하기 위함.
		LARGE_INTEGER counter;
		QueryPerformanceCounter(&counter);

		//프레임 시간 계산을 위한 변수.
		int64_t currentTime = counter.QuadPart;
		int64_t previousTime = currentTime;

		// 프레임 고정.
		// 1/120초마다 화면에 그려주기 위해
		float oneFrameTime = 1.0f / setting.framerate;

		//입력을 처리해주고 초기화 함수들을 호출해주는 역할
		//isQuit이 true가 되는 순간 while문 종료
		while (!isQuit) 
		{
			//입력 처리.
			ProcessInput();

			// 시간 업데이트를 계속 해줘야함.
			QueryPerformanceCounter(&counter); 

			//현재 프레임 시간 업데이트.
			currentTime = counter.QuadPart; 

			//현재 프레임 시간 계산. 초단위로 변환하기 위해 해상도를 나눔.
			float deltaTime = static_cast<float>(currentTime - previousTime) 
				/ static_cast<float>(frequency.QuadPart); 

			// 고정 프레임 처리
			if(deltaTime >= oneFrameTime)
			{
				//레벨 초기화 함수.
				OnInitialized();

				//레벨의 액터 초기화.
				BeginPlay();

				//한 프레임의 속도는 1/120초로 설정  ->레벨 업데이트 함수
				Tick(deltaTime);

				// 1/120초마다 화면에 그려주기 위해
				Draw();

				//위 함수까지 프레임 처리를 끝내고
				//레벨 전환 처리.
				if(nextLevel)
				{
					if (mainLevel)
					{
						//레벨 전환 시 이전 레벨의 리소스 해제
						mainLevel.reset();
					}

					//이전 프레임에 전환 요청된 레벨을 메인 레벨로 설정.
					//두 스마트 포인터 간의 대입이 발생.
					mainLevel = std::move(nextLevel);

					//더 이상 이 포인터로는 관리를 하지 않으므로 정리.
					nextLevel.reset();
				}

				//레벨 정리.
				if (mainLevel)
				{
					//메인 레벨 안에 있는 액터들이 처리가 됨.
					mainLevel->ProcessAddandDestroyActors();
				}

				//화면까지 그리고 나서(프레임 처리는 끝남) 처리된 입력을 이전 프레임 입력으로 저장.
				SavePreviousInputStates();

				//이전 프레임 시간을 현재 프레임 시간으로 갱신.
				previousTime = currentTime;
			}
		}

		//Run함수 끝나기 전에 정리 작업.
		Shutdown();
	}

	void Engine::Quit()
	{
		isQuit = true;
	}

	Engine& Engine::Get()
	{
		//어써트를 통해 싱글톤 객체가 nullptr이 아닌지 확인.
		//필수로 통화해야하는데 활용.
		assert(instance);

		//전역 객체 반환.
		return *instance;
	}

	void Engine::ProcessInput()
	{
		assert(input);

		//입력 처리 함수 호출.
		input->ProcessInput();
	}

	void Engine::OnInitialized()
	{
		//레벨에 이벤트 전달.
		//메인 레벨이 처음에는 NULL일 수 있기 때문에
		if (!mainLevel)
		{
			return;
		}
		//레벨이 이미 초기화되었으면 처리 안함.
		if (mainLevel->HasInitialized())
		{
			return;
		}

		mainLevel->OnInitialized();
	}

	void Engine::BeginPlay()
	{
		//레벨에 이벤트 전달.
		if (!mainLevel)
		{
			return;
		}

		mainLevel->BeginPlay();
	}

	void Engine::Tick(float deltaTime)
	{
		//레벨에 이벤트 전달.
		if (!mainLevel)
		{
			return;
		}

		mainLevel->Tick(deltaTime);
	}

	void Engine::Draw()
	{
		//레벨에 이벤트 전달.
		if (!mainLevel)
		{
			return;
		}

		mainLevel->Draw();

		//랜더러에[ Draw이벤트 전달(호출)
		//랜더러가 null이라는 것은 엔진이 잘못된 것이기에 null체크는 안해도됨.
		renderer->Draw();
	}

	void Engine::SavePreviousInputStates()
	{
		assert(input);
		input->SavePreviousStates();
	}

	void Engine::Shutdown()
	{}

}