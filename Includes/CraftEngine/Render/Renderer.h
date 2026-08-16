#pragma once

#include <Core/Core.h>
#include <Math/Vector2.h>
#include <Math/Color.h>
#include <vector>
#include <string>

namespace Craft
{
	//화면에 그리는 기능을 제공.
	class CRAFT_API Renderer
	{
		//화면에 그릴 데이터를 명령어로 모아둘 구조체.
		//액터의 모든 데이터를 다 받지 않고 액터로부터 그리는데 필요한 데이터만 따로 수집하는 구조체.
		struct RenderCommand
		{
			//화면에 그릴 글자 값.
			std::string image;

			//위치
			Vector2 position;

			//색상
			Color color = Color::White;

			//그리기 정렬 순서.
			int sortingOrder = -1;
		};

	public:
		Renderer();
		~Renderer();

		//액터를 그리는데 필요한 데이터만 수집할 수 있게
		void Submit(
		const std::string& image,
		const Vector2& position,
		Color Color = Color::White,
		int sortingOrder = 0
		);

		//Draw엔진에서 호출
		void Draw();

		//전역 접근 함수
		static Renderer& Get();

	private:
		//프레임을 시작할 때 화면을 지우는 함수.
		void Clear();

		//전달 받은 그리기 명령을 활용해 그리는 함수.
		void DrawRenderQueue();

		//이중 버퍼 구현 시 버퍼를 교환하는 함수.
		void Present();

	private:
		//싱글톤
		static Renderer* instance;

		//이번 프레임에 화면에 그릴 데이터를 모아둔 동적 배열(큐처럼 사용)
		//Draw할 때 사용.
		std::vector<RenderCommand> renderQueue;


	};

}
