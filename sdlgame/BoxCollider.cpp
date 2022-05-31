#include "BoxCollider.h"

#include "Vector2f.h"
#include "PhysicsFixtureData.h"

Vector2f BoxCollider::GetHalfExtents() const
{
	return m_HalfExtents;
}

void BoxCollider::SetHalfExtents(const Vector2f& t_halfExtents)
{
	m_HalfExtents = t_halfExtents;
}

Vector2f BoxCollider::GetSize() const
{
	return m_HalfExtents * 2.0f;
}

void BoxCollider::SetSize(const Vector2f& t_size)
{
	m_HalfExtents = t_size / 2.0f;
}

Vector2f BoxCollider::GetOffset() const
{
	return m_Offset;
}

void BoxCollider::SetOffset(const Vector2f& t_offset)
{
	m_Offset = t_offset;
}

PhysicsFixtureData BoxCollider::GetFixtureData() const
{
	return m_FixtureData;
}

void BoxCollider::SetFixtureData(const PhysicsFixtureData& t_data)
{
	m_FixtureData = t_data;
}
