#include "Level.h"

namespace Craft
{
	Level::Level()
	{

	}

	Level::~Level()
	{

	}

	//레벨 초기화 함수
	void Level::OnInitialized()
	{
		//레벨 초기화 처리 플래그 설정.
		hasInitialized = true;
	}
	void Level::BeginPlay()
	{
		//액터 초기화시 1번만 호출되도록 처리.
		//모든 액터리스트를 순회하면서 BeginPlay를 호출.
		for (std::shared_ptr<Actor>& actor : actorList)
		{
			//이미 BeginPlay가 호출된 액터는 건너뜀.
			if (actor->HasBeganPlay())
			{
				continue;
			}

			actor->BeginPlay();
		}
	}

	//프레임 이벤트 함수.
	void Level::Tick(float deltaTime)
	{
		for (std::shared_ptr<Actor>& actor : actorList)
		{
			//비활성화된 액터는 건너뜀.
			if (!actor->IsActive())
			{
				continue;
			}

			//활성화된 액터들만
			actor->Tick(deltaTime);
		}
	}

	void Level::Draw()
	{
		for (std::shared_ptr<Actor>& actor : actorList)
		{
			//비활성화 액터는 건너뜀.
			if (!actor->IsActive())
			{
				continue;
			}

			actor->Draw();
		}
	}

	void Level::ProcessAddandDestroyActors()
	{
		//액터 제거 처리.
		//iterator는 포인터이기에 역참조해야함.
		for (auto iterator = actorList.begin(); iterator != actorList.end();)
		{
			//제거 요청 여부 확인.
			//for 루프 안에서는 이렇게 삭제처리 하는게 안전함.
			if ((*iterator)->HasExpired())
			{
				iterator = actorList.erase(iterator);
				continue;
			}

			//삭제 요청이 안되면 다음 액터로 넘어감.
			++ iterator;
		}

		//액터 추가 처리.

		//추가요청된 목록이 있는지 확인.
		//비어있으면 종료.
		if (addRequestedactorList.empty())
		{
			return;
		}

		//추가 요청 처리.
		//추가 요청된 액터 목록 순회하면서 처리.
		for (const std::shared_ptr<Actor>& actor : addRequestedactorList)
		{
			actorList.emplace_back(actor);
		}

		//정리
		addRequestedactorList.clear();
	}
}