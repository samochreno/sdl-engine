#include "Vector2f.h"

#include <string>

Vector2f::Vector2f()
{
}

Vector2f::Vector2f(const float& t_x, const float& t_y)
	: X(t_x), Y(t_y)
{
}

Vector2f::Vector2f(const float& t_value)
	: Vector2f(t_value, t_value)
{
}

std::string Vector2f::ToString()
{
	return "(" + std::to_string(X) + ", " + std::to_string(Y) + ")";
}

Vector2f& Vector2f::operator+=(const Vector2f& t_rhs)
{
	(*this) = (*this) + t_rhs;
	return (*this);
}

Vector2f& Vector2f::operator-=(const Vector2f& t_rhs)
{
	(*this) = (*this) - t_rhs;
	return (*this);
}

Vector2f operator+(const Vector2f& t_lhs, const Vector2f& t_rhs)
{
	return Vector2f(t_lhs.X + t_rhs.X, t_lhs.Y + t_rhs.Y);
}

Vector2f operator-(const Vector2f& t_lhs, const Vector2f& t_rhs)
{
	return Vector2f(t_lhs.X - t_rhs.X, t_lhs.Y - t_rhs.Y);
}

Vector2f operator*(const Vector2f& t_lhs, const float& t_rhs)
{
	return Vector2f(t_lhs.X * t_rhs, t_lhs.Y * t_rhs);
}

Vector2f operator/(const Vector2f& t_lhs, const float& t_rhs)
{
	return Vector2f(t_lhs.X / t_rhs, t_lhs.Y / t_rhs);
}

Vector2f operator*(const Vector2f& t_lhs, const Vector2f& t_rhs)
{
	return Vector2f(t_lhs.X * t_rhs.X, t_lhs.Y * t_rhs.Y);
}

Vector2f operator/(const Vector2f& t_lhs, const Vector2f& t_rhs)
{
	return Vector2f(t_lhs.X / t_rhs.X, t_lhs.Y / t_rhs.Y);
}

