#pragma once

#include <memory>
#include <Core/Core.h>

namespace Craft
{
	//전방선언
	//포인터류를 다룰 때 선언만 해줌.(컴파일 시간을 단축시켜줌)
	//포인터류 변수는 선언만 해도 되지만, 실제 객체를 생성할 때는 정의가 필요함.
	class Level;
	class Input;
	class Renderer;
	class CRAFT_API Engine
	{
		//엔진 설정 구조체
		struct EngineSetting
		{
			//타겟 프레임 속도.
			//1초에 120프레임을 목표로한다.
			float framerate = 120.0f;

			//화면의 가로 크기.
			int width = 60;

			//화면 세로 크기
			int height = 25;
		};

	public:
		Engine();
		virtual ~Engine();

		//게임 루프 실행 함수
		void Run();

		//엔진 종료 함수
		void Quit();

		//레벨 추가 요청 함수.
		template<typename T,
			typename = std::enable_if_t<std::is_base_of_v<Level, T>>>
		void AddNewLevel()
		{
			nextLevel = std::make_shared<T>();
		}

		//전역 객체 접근 함수. -> 싱글톤 패턴을 위해
		static Engine& Get();

	protected: //상속 레벨에서 접근 가능한 protected 멤버 변수 및 함수 선언
		//입력 처리 함수.
		void ProcessInput();

		//초기화 함수. -> 액터들이 레벨에 처음 배치가 됐을 때 초기화하기 위해
		//레벨 초기화 함수.
		void OnInitialized();

		//액터 초기화 함수.
		void BeginPlay();

		//업데이트 함수. -> 액터들이 매 프레임마다 업데이트 되도록 하기 위해
		void Tick(float deltaTime);

		//화면에 그리는 함수. -> 액터들이 매 프레임마다 화면에 그려지도록 하기 위해
		void Draw();

		//이전 입력을 저장하는 함수. -> 이전 입력을 저장하여 현재 입력과 비교하기 위해
		void SavePreviousInputStates();

		//엔진 종료 시 정리 함수.
		void Shutdown();

	protected:
		//엔진 설정.
		EngineSetting setting;

		//엔진 종료 여부를 나타내는 플래그
		bool isQuit = false;

		//엔진 객체를 싱글톤으로 만들기 위함.
		//싱글톤을 위한 전역 객체.
		static Engine* instance;


		//메인 레벨.
	    std::shared_ptr<Level> mainLevel;

		//추가 요청된 레벨
		//프레임 처리를 유지하면서 안정적으로 레벨을 전환하기 위해
		std::shared_ptr<Level> nextLevel;
		
		//입력 시스템
		std::unique_ptr<Input> input;

		//랜더러
		std::unique_ptr<Renderer> renderer;
	};
}

