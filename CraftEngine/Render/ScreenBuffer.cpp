#include "ScreenBuffer.h"
#include <cassert>

namespace Craft
{
	Craft::ScreenBuffer::ScreenBuffer(const Vector2& screenSize)
		:screenSize(screenSize)
	{
		//콘솔 버퍼 생성
		//모드만 설정하는 함수.
		/* 파라미터
		   _In_ DWORD dwDesiredAccess,
           _In_ DWORD dwShareMode,
           _In_opt_ CONST SECURITY_ATTRIBUTES* lpSecurityAttributes,
           _In_ DWORD dwFlags,
           _Reserved_ LPVOID lpScreenBufferData
		*/
		screenBuffer =CreateConsoleScreenBuffer(
			GENERIC_READ | GENERIC_WRITE,
			FILE_SHARE_READ | FILE_SHARE_WRITE,
			nullptr, //자식 프로세스에서 어떻게 설정이 될지 지정
			CONSOLE_TEXTMODE_BUFFER, //유일한 지원되는 모드가 텍스트 모드 버퍼.
			nullptr //마지막에는 널을 넣어줘야함.
		);

		//제대로 생성됐는지 확인
		assert(screenBuffer != INVALID_HANDLE_VALUE);

		//화면 창 크기 설정.
		SMALL_RECT rect = {};
		rect.Top = 0; 
		rect.Left = 0; //왼쪽 상단 (0,0)
		rect.Right = static_cast<short>(screenSize.x - 1); 
		rect.Bottom = static_cast<short>(screenSize.y - 1);
		BOOL result = SetConsoleWindowInfo(screenBuffer, TRUE, &rect);

		//창 크기 설정 확인
		assert(result == TRUE);

		//화면 버퍼 크기 설정 및 예외처리.
		//여기서 설정을 하고 실제 창 크기는 -1된 사이즈로
		//msdn에서 확인
		COORD coord = {};
		coord.X = static_cast<short>(screenSize.x);
		coord.Y = static_cast<short>(screenSize.y);
		result = SetConsoleScreenBufferSize(screenBuffer, coord);
		assert(result == TRUE);

		//커서 끄기(커서 깜빡임 방지)
		CONSOLE_CURSOR_INFO info;
		GetConsoleCursorInfo(screenBuffer, &info);

		info.bVisible = FALSE;
		SetConsoleCursorInfo(screenBuffer, &info);

	}
	ScreenBuffer::~ScreenBuffer()
	{
		//버퍼 해제.
		if (screenBuffer)
		{
			CloseHandle(screenBuffer);
		}
	}
	void ScreenBuffer::Clear() const
	{
		//콘솔 지우는 함수.
		//공백 문자를 화면 크기 전체에 한 번에 설정.
		//msdn에서 확인

		//글자 채울 시작 위치.
		COORD coord = {};
		coord.X = 0;
		coord.Y = 0;
		
		//화면에 설정된 글자 수 (출력용)
		DWORD writtenCount = 0;
		//콘솔 출력에 문자를 한 번에 채울 때 사용.
		BOOL result = FillConsoleOutputCharacterA(
			screenBuffer,
			' ',
			screenSize.x * screenSize.y,
			coord,
			&writtenCount
		);

		assert(result == TRUE);
	}
	void ScreenBuffer::Draw(const CHAR_INFO* const charInfo) const
	{
		//전달된 글자 배열을 화면에 한 번에 설정.
		//msdn에서 확인

		//버퍼 크기(2차원 배열의 크기).
		COORD bufferSize = {};
		bufferSize.X = static_cast<short>(screenSize.x);
		bufferSize.Y = static_cast<short>(screenSize.y);

		COORD bufferPosition = {};
		bufferPosition.X = 0;
		bufferPosition.Y = 0;

		//설정할 글자 영역.
		SMALL_RECT writeRegion = {};
		writeRegion.Top = 0;
		writeRegion.Left = 0;
		writeRegion.Right = static_cast<short>(screenSize.x);
		writeRegion.Bottom = static_cast<short>(screenSize.y);

		BOOL result = WriteConsoleOutputA(
			screenBuffer,
			charInfo,
			bufferSize,
			bufferPosition,
			&writeRegion
		);
		//제대로 실행됐는지 여부 확인.
		assert(result == TRUE);
	}
}