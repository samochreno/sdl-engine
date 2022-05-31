#pragma once

#include "Component.h"
#include "Vector2f.h"

class Transform : public Component<Transform>
{
public:
	Vector2f GetPosition() const;
	void SetPosition(const Vector2f& t_position);

	float GetRotation() const;
	void SetRotation(const float& t_rotation);

	Vector2f GetScale() const;
	void SetScale(const Vector2f& t_scale);

private:
	Vector2f m_Position{};
	float m_Rotation{};
	Vector2f m_Scale{ 1.0f };
};