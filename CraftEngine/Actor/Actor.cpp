#include "Actor.h"
#include <Engine/Engine.h>
#include <Level/Level.h>
#include <Render/Renderer.h>

namespace Craft
{
	Actor::Actor(
		const std::string& image,
		const Vector2& position,
		Color color)
		: image(image), position(position), color(color),
		width(static_cast<int>(image.length()))
	{

	}

	Actor::~Actor()
	{

	}

	void Actor::BeginPlay()
	{
		//중복 호출 방지를 위해 설정함.
		//1번만 액터가 이벤트를 받으면 1번만 호출돼야함.
		hasBeganPlay = true;
	}
	void Actor::Tick(float deltaTime)
	{

	}

	void Actor::Draw()
	{
		//비활성화 상태라면 처리 안함.
		if (!IsActive())
		{
			return;
		}

		//랜더러에 그릴 데이터 전달.
		//랜더러는 액터라는 존재는 모르지만 이 4개의 데이터를 기반으로 그림.
		Renderer::Get().Submit(image, position, color, sortingOrder);
	}

	void Actor::Destroy()
	{
		//액터 삭제 예약
		//다음 프레임에 액터가 레벨에서 제거됨.
		hasExpired = true;
	}
	void Actor::QuitGame()
	{
		//엔진 종료 요청.
		//Quit 호출 -> isQuit호출 -> While(isQuit:true) -> Run함수 종료 -> Shutdown함수 호출 -> 프로그램 종료
		Engine::Get().Quit();
	}
	std::shared_ptr<Level> Actor::GetOwner()
	{
		//lock은 실제로 있는지와 진짜 포인터를 얻을 수 있게해줌.
		return owner.lock();
	}
	void Actor::SetOwner(std::weak_ptr<Level> newOwner)
	{
		owner = newOwner;
	}
	void Actor::SetPosition(const Vector2& newPosition)
	{
		//변경하려는 위치 값이 현재 위치와 같은지 비교.
		if (position == newPosition)
		{
			return;
		}
		
		//위치 업데이트
		//같은지만 비교하고 같지않으면 업데이트.
		position = newPosition;
	}
}