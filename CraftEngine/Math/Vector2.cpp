#include "Vector2.h"
#include <cassert>

namespace Craft
{
	//전역 변수 초기화
	Vector2 Vector2::Zero(0, 0);
	Vector2 Vector2::One(1, 1);
	Vector2 Vector2::Right(1, 0);
	Vector2 Vector2::Up(0, -1);
	
	Craft::Vector2::Vector2(int x, int y)
		:x(x), y(y)
	{
	}
	Vector2::~Vector2()
	{
	}
	Vector2 Vector2::operator+(const Vector2 & other) const
	{
		return Vector2(x + other.x, y + other.y);
	}
	Vector2 Vector2::operator-(const Vector2& other) const
	{
		return Vector2(x - other.x, y - other.y);
	}
	Vector2 Vector2::operator*(const Vector2& other) const
	{
		return Vector2(x * other.x, y * other.y);
	}
	Vector2 Vector2::operator*(int value) const
	{
		return Vector2(x * value, y * value);
	}
	Vector2 Vector2::operator/(const Vector2& other) const
	{
		//나눗셈의 경우 분모가 0이면 안되기 때문에
		//검증하기 위함
		assert(other.x != 0);
		assert(other.y != 0);
		return Vector2(x / other.x, y / other.y);
	}
	Vector2& Vector2::operator=(const Vector2& other)
	{
		x = other.x;
		y = other.y;

		//나를 반환하면 참조로 반환이 됨.
		return *this;
	}
	bool Vector2::operator==(const Vector2& other) const
	{
		return (x == other.x) && (y == other.y);
	}
	bool Vector2::operator!=(const Vector2& other) const
	{
		return (x != other.x) || (y != other.y);
	}
}