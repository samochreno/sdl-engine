#pragma once

#include <string>

struct Vector2f
{
public:
	Vector2f();
	Vector2f(const float& t_x, const float& t_y);
	Vector2f(const float& t_value);
	~Vector2f() = default;

	float X{};
	float Y{};

	std::string ToString();

	Vector2f& operator+=(const Vector2f& t_rhs);
	Vector2f& operator-=(const Vector2f& t_rhs);
};

Vector2f operator+(const Vector2f& t_lhs, const Vector2f& t_rhs);
Vector2f operator-(const Vector2f& t_lhs, const Vector2f& t_rhs);
Vector2f operator*(const Vector2f& t_lhs, const float& t_rhs);
Vector2f operator/(const Vector2f& t_lhs, const float& t_rhs);
Vector2f operator*(const Vector2f& t_lhs, const Vector2f& t_rhs);
Vector2f operator/(const Vector2f& t_lhs, const Vector2f& t_rhs);
