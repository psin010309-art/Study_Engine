#pragma once

#include <Core/Core.h>
#include <Math/Vector2.h>
#include <Math/Color.h>
#include <vector>
#include <string>
#include <memory>

namespace Craft
{
	//화면에 그리는 기능을 제공.
	
	//전방선언
	class ScreenBuffer;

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

		//화면 프레임(글자 2차원 배열)
		struct Frame
		{
			//화면의 가로 x 세로 크기를 배열의 크기로 설정.
			Frame(int bufferCount);
			~Frame();

			//프레임 초기화 함수
			void Clear(const Vector2& screenSize);

			//문자 2차원 배열
			//charInfo에는 글자값, 글자 색상 값이 들어감.
			std::unique_ptr<CHAR_INFO[]> charInfoArray;

			//그리기 정렬 값 2차원 배열
			//액터들이 가지고 있는 우선순위를 부가적으로 저장.
			//문자 2차원 배열과 크기가 같아야함 -> 제대로 유지가 됨.
			std::unique_ptr<int[]> sortingOrderArray;
 		};

	public:
		Renderer(const Vector2& screenSize);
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

		//현재 프레임을 그릴 버퍼 반환 함수.
		const ScreenBuffer* const GetCurrentBuffer() const;

	private:
		//싱글톤
		static Renderer* instance;

		//이번 프레임에 화면에 그릴 데이터를 모아둔 동적 배열(큐처럼 사용)
		//Draw할 때 사용.
		std::vector<RenderCommand> renderQueue;

		//화면 크기.
		//콘솔을 관리하는 매니저 격의 클래스가 랜더러이기에 화면 크기는 랜더러가 관리.
		Vector2 screenSize;

		//글자/ 그리기 순서 2차원 배열을 관리하는 프레임 객체.
		std::unique_ptr<Frame> frame;

		//화면 콘솔 버퍼(이중 버퍼)
		//0 -> 1 -> 0 -> 1 번갈아가며 화면에 송출.
		std::unique_ptr<ScreenBuffer> screenBufferArray[2] = {};

		//백버퍼 인덱스
		//모니터에 보이지 않는 버퍼에 그림을 그림
		int currentBufferIndex = 0;
	};

}
