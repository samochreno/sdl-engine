#pragma once

#include <vector>
#include <string>

#include "Vector2f.h"
#include "Transform.h"
#include "Log.h"
#include "Assert.h"
#include "Game.h"

class IComponent;

template<typename T>
class Component;

class Entity
{
	friend class Game;

public:
	std::string GetName() const;
	void SetName(const std::string& t_name);

	template<typename T>
	T& AddComponent()
	{
		STATIC_ASSERT_IS_BASE_OF(T, Component<T>, "T is not derived from Component<T>.");

		T* t = new T();

		Component<T>* component = (Component<T>*)t;
		m_Components.push_back(component);

		t->m_Entity = this;
		t->OnInit();
		Component<T>::m_Components.push_back(t);

		return *t;
	}

	template<typename T>
	bool HasComponent() const
	{
		STATIC_ASSERT_IS_BASE_OF(T, Component<T>, "T is not derived from Component<T>.");

		const std::vector<T*>& components = Game::GetComponentsOfType<T>();
		for (size_t i = 0; i < components.size(); i++)
		{
			if (components[i]->m_Entity == this)
			{
				// Cache incase a GetComponent<T> will be used right after this.
				m_HasComponentIndexCache = i;
				return true;
			}
		}

		return false;
	}

	template<typename T>
	T& GetComponent() const
	{
		STATIC_ASSERT_IS_BASE_OF(T, Component<T>, "T is not derived from Component<T>.");
		DYNAMIC_ASSERT(HasComponent<T>(), "Entity '" + m_Name + "' does not have component of T.");

		const std::vector<T*>& components = Game::GetComponentsOfType<T>();

		size_t startIndex = (m_HasComponentIndexCache >= components.size()) ? 0 : m_HasComponentIndexCache;

		for (size_t i = startIndex; i < components.size(); i++)
		{
			if (components[i]->m_Entity == this)
				return *(components[i]);
		}

		if (startIndex > 0)
		{
			for (size_t i = 0; i < startIndex; i++)
			{
				if (components[i]->m_Entity == this)
					return *(components[i]);
			}
		}

		LOG_ERROR("Entity '" + m_Name + "' does not have component of T.");
	}

	Transform& GetTransform() const;

private:
	Entity(const std::string& t_name);
	Entity(const std::string& t_name, const Vector2f& t_position, const float& t_rotation, const Vector2f& t_scale);
	~Entity();

	void OnUpdate(float t_timeStep);

	std::string m_Name{};
	std::vector<IComponent*> m_Components{};
	Transform* m_Transform{};

	mutable size_t m_HasComponentIndexCache{};
};