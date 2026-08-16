#include "Input.h"
#include <cassert>
#include <Windows.h>

namespace Craft
{
	//전역 변수 초기화.
	Input* Input::instance = nullptr;

	Input::Input()
	{
		//입력 객체가 생성될 때 자시 자신으로 초기화함.
		//처음에는 null이어야함.
		assert(!instance);
		instance = this;
	}
	bool Input::GetKeyDown(int keyCode) const
	{
		//이전 프레임에는 키 입력이 없었다가 눌렸을 때 한 번 호출.
		return keyStates[keyCode].isKeyDown && !keyStates[keyCode].wasKeyDown;
	}
	bool Input::GetKeyUp(int keyCode) const
	{
		//이전 프레임은 키 입력이 있었는데 현재 프레임에는 없을 때
		return !keyStates[keyCode].isKeyDown && keyStates[keyCode].wasKeyDown;
	}
	bool Input::GetKey(int keyCode) const
	{
		//현재 프레임에 키 상태가 눌렸으면 이전 프레임 키 상태 상관없이 반복적으로 처리.
		return keyStates[keyCode].isKeyDown;
	}
	Input& Input::Get()
	{
		assert(instance);
		return *instance;
	}
	void Input::ProcessInput()
	{
		for (int ix = 0; ix < keyCount; ++ix)
		{
			//인덱스에 해당하는 키 입력이 현재 프레임에 눌렸는지 확인
			//and연산을 통해 0이 아니면 키 입력이 들어옴.
			keyStates[ix].isKeyDown = (GetAsyncKeyState(ix) & 0x8000) != 0;
		}
	}
	void Input::SavePreviousStates()
	{
		//현재 프레임 처리를 다 한 후에 이전 프레임에 값을 넘겨줘야함.
		for (KeyState& state : keyStates)
		{
			state.wasKeyDown = state.isKeyDown;
		}
	}
}