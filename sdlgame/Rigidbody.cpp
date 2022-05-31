#include "Rigidbody.h"

class b2Body;

RigidbodyType Rigidbody::GetType() const
{
	return m_Type;
}

void Rigidbody::SetType(const RigidbodyType& t_type)
{
	m_Type = t_type;
}

bool Rigidbody::GetIsRotationFixed() const
{
	return m_IsRotationFixed;
}

void Rigidbody::SetIsRotationFixed(const bool& t_value)
{
	m_IsRotationFixed = t_value;
}

b2Body* Rigidbody::GetRuntimeBody() const
{
	return m_RuntimeBody;
}

void Rigidbody::SetRuntimeBody(b2Body* t_body)
{
	m_RuntimeBody = t_body;
}

b2BodyType RigidbodyTypeToBox2DBodyType(const RigidbodyType& t_type)
{
	switch (t_type)
	{
	case RigidbodyType::Static:
		return b2BodyType::b2_staticBody;
	case RigidbodyType::Dynamic:
		return b2BodyType::b2_dynamicBody;
	case RigidbodyType::Kinematic:
		return b2BodyType::b2_kinematicBody;
	default:
		throw t_type;
	}
}
