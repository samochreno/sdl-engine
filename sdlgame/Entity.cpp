#include "Entity.h"

#include <vector>
#include <string>

#include "Game.h"
#include "Component.h"
#include "Vector2f.h"
#include "Transform.h"

Entity::Entity(const std::string& t_name) 
	: Entity(t_name, { 0 }, 0, { 1 })
{
}

Entity::Entity(const std::string& t_name, const Vector2f& t_position, const float& t_rotation, const Vector2f& t_scale)
	: m_Name(t_name), m_Components(std::vector<IComponent*>{})
{
	Transform& transform = AddComponent<Transform>();

	transform.SetPosition(t_position);
	transform.SetRotation(t_rotation);
	transform.SetScale(t_scale);

	m_Transform = &transform;
}

Entity::~Entity()
{
	for (IComponent* component : m_Components)
	{
		component->OnDestroy();
	}

	m_Components.clear();
}

std::string Entity::GetName() const
{
	return m_Name;
}

void Entity::SetName(const std::string& t_name)
{
	m_Name = t_name;
}

Transform& Entity::GetTransform() const
{
	return *m_Transform;
}

void Entity::OnUpdate(float t_timeStep)
{
	for (IComponent* component : m_Components)
	{
		component->OnUpdate(t_timeStep);
	}
}
