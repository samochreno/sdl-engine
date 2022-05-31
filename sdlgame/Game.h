#pragma once

#include <vector>
#include <string>
#include <box2d/b2_world.h>

#include "Graphic.h"
#include "Camera.h"
#include "Component.h"

class Game
{
public:
	static void Run();

	static Entity& CreateEntity(const std::string& t_name);
	static void DestroyEntity(Entity& t_entity);

	template<typename T>
	static const std::vector<T*>& GetComponentsOfType()
	{
		return Component<T>::m_Components;
	}

	static void OnRuntimeStart();
	static void OnRuntimeEnd();
	static void OnRuntimeUpdate();

	static void AddGraphic(Graphic& t_graphic);
	static void RemoveGraphic(Graphic& t_graphic);

private:
	// TODO: Scene class.
	static void InitEntities();

	inline static std::vector<Entity*> Entities{};
	inline static std::vector<Graphic*> Graphics{};

	inline static Camera* MainCamera{};

	inline static b2World* PhysicsWorld{};
	inline static constexpr float PhysicsTimeStep{ 1.0f / 100.0f };
	inline static float PhysicsStepTimer{};
};
