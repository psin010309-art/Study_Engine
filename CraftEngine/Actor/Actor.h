#pragma once

#include <Core/Core.h>
#include <Math/Color.h>
#include <Math/Vector2.h>
#include <memory>
#include <string>

namespace Craft
{
	//전방 선언
	class Level;
	//모든 게임 액터의 기반 클래스.
	class CRAFT_API Actor
	{
	public:
		Actor(const std::string& image = "",
			  const Vector2& position = Vector2::Zero,
			  Color color = Color::White);
		virtual ~Actor();

		//프레임 이벤트 함수.
		virtual void BeginPlay();
		virtual void Tick(float de1ltaTime);
		virtual void Draw();

		//액터를 레벨에서 제거할 때 사용할 함수.
		void Destroy();

		//게임(엔진) 종료 요청 함수.
		void QuitGame();

		//Getter/Setter
		inline bool HasBeganPlay() const { return hasBeganPlay; }
		//액터 활성화 여부 및 삭제요청이 안되어있어야함.
		inline bool IsActive() const { return isActive && !hasExpired;}
		inline bool HasExpired() const { return hasExpired; }

		std::shared_ptr<Level> GetOwner();
		void SetOwner(std::weak_ptr<Level> newOwner);

		//위치를 반환해주는 함수.
		inline Vector2 GetPosition() const { return position; }
		//위치 설정해주는 함수.
		void SetPosition(const Vector2& newPosition);

	protected:
		//BeginPlay가 호출되었는지 여부를 나타내는 플래그.
		bool hasBeganPlay = false;

		//액터 활성화 여부 플래그.
		bool isActive = true;

		//액터 삭제 예약 설정 플래그.
		//액터의 삭제처리는 한 프레임 뒤로 밀어야 함.
		//현재 처리되고 있는 프레임이 모두 처리된 후에 액터를 삭제해야함.
		bool hasExpired = false;

		//오너십 - 액터를 소유하는 레벨 객체.
		std::weak_ptr<Level> owner;


		//화면에 그릴 글자(이미지)
		std::string image;

		//글자 색상
		Color color = Color::White;

		//글자 길이.
		int width = 0;

		//그리기 정렬 순서
		int sortingOrder = 0;

		//액터 위치
		Vector2 position;

	};
}
	


