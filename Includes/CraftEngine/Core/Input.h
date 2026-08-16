#pragma once

#include <Core/Core.h>

namespace Craft
{
	//입력 관련을 기능을 제공.
	class CRAFT_API Input
	{
		//Engine클래스에서만 특정 함수에 접근 가능하도록.
		friend class Engine;

		//키 입력 상태 구조체.
		struct KeyState
		{
			//현재 프레임에 키가 눌렸는지 여부 플래그.
			bool isKeyDown = false;
			//이전 프레임에 키가 눌렸는지 여부 플래그.
			bool wasKeyDown = false;
		};

	public:
		Input();
		//소멸자는 해줄게 없기 때문에 기본 소멸자.
		~Input() = default;

		//이전 프레임에는 키가 안눌렸다가 현재 프레임에 눌렸을 대 1번만 호출.
		bool GetKeyDown(int KeyCode) const;

		//이전 프레임에는 키가 눌렸다가 현재 프레임에 키 입력이 해제되면 1번만 호출.
		bool GetKeyUp(int KeyCode) const;

		//현재 프레임에 입력이 눌리면 계속 호출
		bool GetKey(int KeyCode) const;

		//싱글톤 접근 함수.
		static Input& Get();

	private:
		//현재 프레임에 키 입력이 눌렸는지 여부 확인 함수.
		//이 위치 함수들은 엔진에서만 접근하면 됨. 액터나 다른 곳은 상관 x
		void ProcessInput();

		//현재 프레임의 입력 상태를 이전 프레임 상태로 저장하는 함수.
		void SavePreviousStates();

	private:
		//가상 키의 수.
		const int keyCount = 256;

		//키 입력 상태 관리 배열.
		KeyState keyStates[256] = {};

		//외부에서 접근이 쉽게 싱글톤 사용.
		static Input* instance;
	};

}
