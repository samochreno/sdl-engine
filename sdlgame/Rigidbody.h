#pragma once

#include <box2d/b2_body.h>

#include "Component.h"

class b2Body;

enum class RigidbodyType
{
	Static,
	Dynamic,
	Kinematic,
};

b2BodyType RigidbodyTypeToBox2DBodyType(const RigidbodyType& t_type);

class Rigidbody : public Component<Rigidbody>
{
public:
	RigidbodyType GetType() const;
	void SetType(const RigidbodyType& t_type);

	bool GetIsRotationFixed() const;
	void SetIsRotationFixed(const bool& t_value);

	b2Body* GetRuntimeBody() const;
	void SetRuntimeBody(b2Body* t_body);

private:
	RigidbodyType m_Type{ RigidbodyType::Dynamic };
	bool m_IsRotationFixed{};

	b2Body* m_RuntimeBody{};
};
