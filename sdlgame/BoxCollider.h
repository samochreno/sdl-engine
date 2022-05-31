#pragma once

#include "Component.h"
#include "Vector2f.h"
#include "PhysicsFixtureData.h"

class BoxCollider : public Component<BoxCollider>
{
public:
	Vector2f GetHalfExtents() const;
	void SetHalfExtents(const Vector2f& t_halfExtents);

	Vector2f GetSize() const;
	void SetSize(const Vector2f& t_size);

	Vector2f GetOffset() const;
	void SetOffset(const Vector2f& t_offset);

	PhysicsFixtureData GetFixtureData() const;
	void SetFixtureData(const PhysicsFixtureData& t_data);

private:
	Vector2f m_HalfExtents{ 0.5f, 0.5f };
	Vector2f m_Offset{};
	PhysicsFixtureData m_FixtureData{};
};