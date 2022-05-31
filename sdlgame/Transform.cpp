#include "Transform.h"

Vector2f Transform::GetPosition() const
{
	return m_Position;
}

void Transform::SetPosition(const Vector2f& t_position)
{
	m_Position = t_position;
}

float Transform::GetRotation() const
{
	return m_Rotation;
}

void Transform::SetRotation(const float& t_rotation)
{
	m_Rotation = t_rotation;
}

Vector2f Transform::GetScale() const
{
	return m_Scale;
}

void Transform::SetScale(const Vector2f& t_scale)
{
	m_Scale = t_scale;
}
