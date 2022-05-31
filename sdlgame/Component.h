#pragma once

#include <vector>
#include <memory>

class Game;

class IComponent
{
public:
	virtual ~IComponent() = default;

	virtual void OnInit() = 0;
	virtual void OnDestroy() = 0;
	virtual void OnUpdate(float t_timeStep) = 0;
};

template<typename T>
class Component : public IComponent
{
	friend class Entity;
	friend class Game;

public:
	Entity& GetEntity() const
	{
		return *m_Entity;
	}
	
	virtual void OnInit()
	{
	}
	
	virtual void OnDestroy()
	{
	}

	virtual void OnUpdate(float t_timeStep)
	{
	}

private:
	inline static std::vector<T*> m_Components{};
	Entity* m_Entity{};
};