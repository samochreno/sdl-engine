#include "Game.h"

#include <vector>
#include <chrono>
#include <algorithm>
#include <box2d/b2_world.h>
#include <box2d/b2_body.h>
#include <box2d/b2_polygon_shape.h>
#include <box2d/b2_fixture.h>
#include <string>
#include <SDL2/SDL.h>

#include "Entity.h"
#include "Graphic.h"
#include "Comparator.h"
#include "Vector2f.h"
#include "RendererWindow.h"
#include "Component.h"
#include "Rigidbody.h"
#include "BoxCollider.h"
#include "Camera.h"
#include "Log.h"
#include "Input.h"
#include "CameraController.h"

static constexpr float DegToRad = 0.0174532925f;
static constexpr float RadToDeg = 57.2957795f;

void Game::Run()
{
	RendererWindow window("SDLGame", 1280, 720);

	OnRuntimeStart();

	bool isGameRunning = true;
	SDL_Event event{};

	while (isGameRunning)
	{
		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_QUIT)
				isGameRunning = false;
		}

		Input::OnUpdate();

		window.Clear();
		OnRuntimeUpdate();
		window.Display();
	}

	OnRuntimeEnd();
}

void Game::OnRuntimeStart()
{
	PhysicsWorld = new b2World({ 0.0f, -9.81f });

	InitEntities();

	auto& components = GetComponentsOfType<Rigidbody>();

	for (Rigidbody* rb : components)
	{
		Entity& entity = rb->GetEntity();
		Transform& transform = entity.GetTransform();
		Vector2f position = transform.GetPosition();
		Vector2f scale = transform.GetScale();

		b2BodyDef bodyDef{};

		bodyDef.type = RigidbodyTypeToBox2DBodyType(rb->GetType());
		bodyDef.position.Set(position.X, position.Y);
		bodyDef.angle = transform.GetRotation() * DegToRad;

		b2Body* body = PhysicsWorld->CreateBody(&bodyDef);

		body->SetFixedRotation(rb->GetIsRotationFixed());

		rb->SetRuntimeBody(body);

		if (entity.HasComponent<BoxCollider>())
		{
			BoxCollider& boxCollider = entity.GetComponent<BoxCollider>();

			Vector2f halfExtents = boxCollider.GetHalfExtents();
			PhysicsFixtureData fixtureData = boxCollider.GetFixtureData();

			b2PolygonShape boxShape{};
			boxShape.SetAsBox(abs(halfExtents.X * scale.X), abs(halfExtents.Y * scale.Y));

			b2FixtureDef fixtureDef{};

			fixtureDef.shape = &boxShape;
			fixtureDef.density = fixtureData.Density;
			fixtureDef.friction = fixtureData.Friction;
			fixtureDef.restitution = fixtureData.Restitution;
			fixtureDef.restitutionThreshold = fixtureData.RestitutionThreshold;

			body->CreateFixture(&fixtureDef);
		}
	}
}

void Game::OnRuntimeEnd()
{
	delete PhysicsWorld;
	PhysicsWorld = nullptr;

	for (Entity* entity : Entities)
	{
		delete entity;
	}

	Entities.clear();
}

void Game::OnRuntimeUpdate()
{
	static bool isFirstUpdate{ true };
	static std::chrono::steady_clock::time_point lastUpdateTime{};

	float deltaTime{};

	if (isFirstUpdate)
	{
		deltaTime = 0.0f;
		lastUpdateTime = std::chrono::steady_clock::now();
		isFirstUpdate = false;
	}
	else
	{
		auto now{ std::chrono::steady_clock::now() };
		deltaTime = (float)(std::chrono::duration_cast<std::chrono::microseconds>(now - lastUpdateTime).count() * 0.000001);
		lastUpdateTime = now;
	}

	// Components.
	{
		for (Entity* entity : Entities)
		{
			entity->OnUpdate(deltaTime);
		}
	}

	// Physics.
	{
		constexpr int32_t VelocityIterations = 6;
		constexpr int32_t PositionIterations = 2;

		PhysicsStepTimer += deltaTime;

		while (PhysicsStepTimer >= PhysicsTimeStep)
		{
			PhysicsStepTimer -= PhysicsTimeStep;

			PhysicsWorld->Step(PhysicsTimeStep, VelocityIterations, PositionIterations);

			auto& rigidbodies = GetComponentsOfType<Rigidbody>();
			for (Rigidbody* rb : rigidbodies)
			{
				Entity& entity = rb->GetEntity();
				Transform& transform = entity.GetTransform();
				b2Body* body = rb->GetRuntimeBody();

				const b2Vec2& position = body->GetPosition();
				transform.SetPosition({ position.x, position.y });
				transform.SetRotation(body->GetAngle() * RadToDeg);
			}
		}
	}

	// Rendering.
	{
		if (MainCamera)
		{
			Vector2f cameraPosition = MainCamera->GetEntity().GetTransform().GetPosition();
			float ortographicSize = MainCamera->GetOrtographicSize();
			Vector2f screenSize = RendererWindow::Get()->GetResolution();
			Vector2f halfScreenSize = screenSize / 2.0f;

			for (Graphic* graphic : Graphics)
			{
				SDL_Texture* texture{ graphic->GetTexture() };

				if (!texture)
					return;

				Entity& entity = graphic->GetEntity();
				Transform& transform = entity.GetTransform();

				Vector2f scale{ transform.GetScale() };
				Vector2f position{ transform.GetPosition() };
				Vector2f graphicSize{ graphic->GetSize() };
				Vector2f scaledSize{ graphicSize.X * abs(scale.X), graphicSize.Y * abs(scale.Y) };
				float ppu{ halfScreenSize.Y / ortographicSize };

				SDL_RendererFlip flip{ SDL_FLIP_NONE };

				if (scale.X < 0)
					flip = (SDL_RendererFlip)(flip | SDL_FLIP_HORIZONTAL);

				if (scale.Y < 0)
					flip = (SDL_RendererFlip)(flip | SDL_FLIP_VERTICAL);

				SDL_Rect rect{};

				rect.x = (int)(((position.X - cameraPosition.X) - (scaledSize.X / 2.0f)) * ppu + halfScreenSize.X);
				rect.y = (int)(screenSize.Y - 1 - (((position.Y - cameraPosition.Y) + (scaledSize.Y / 2.0f)) * ppu + halfScreenSize.Y));
				rect.w = (int)(scaledSize.X * ppu);
				rect.h = (int)(scaledSize.Y * ppu);

				RendererWindow::Get()->Render(
					texture,
					rect,
					transform.GetRotation() * -1,
					flip
				);
			}
		}
	}
}

Entity& Game::CreateEntity(const std::string& t_name)
{
	Entity* entity{ new Entity(t_name) };
	Entities.push_back(entity);
	return *entity;
}

void Game::DestroyEntity(Entity& t_entity)
{
	Entity* entity{ &t_entity };

	auto it{ std::find(Entities.begin(), Entities.end(), entity) };

	if (it == Entities.end())
	{
		LOG_WARNING("Entity at " << (uintptr_t)entity << " was not found in entity list.");
		return;
	}

	Entities.erase(it);
	delete entity;
}

void Game::AddGraphic(Graphic& t_graphic)
{
	Graphic* graphic{ &t_graphic };
	Graphics.insert(
		std::upper_bound(Graphics.begin(), Graphics.end(), graphic, Comparator::Get()),
		graphic
	);
}

void Game::RemoveGraphic(Graphic& t_graphic)
{
	Graphic* graphic{ &t_graphic };

	auto it{ std::find(Graphics.begin(), Graphics.end(), graphic) };

	if (it == Graphics.end())
	{
		LOG_WARNING("Graphic at " << (uintptr_t)graphic << " was not found in graphic list.");
		return;
	}

	Graphics.erase(it);
}

void Game::InitEntities()
{
	Entity& cameraEntity = CreateEntity("Camera");
	MainCamera = &(cameraEntity.AddComponent<Camera>());
	cameraEntity.AddComponent<CameraController>();

	Entity& flower = CreateEntity("Flower");
	Graphic& flowerGraphic = flower.AddComponent<Graphic>();
	Transform& flowerTransform = flower.GetTransform();
	flowerGraphic.SetTexture(RendererWindow::Get()->LoadTexture("Images/test.png"));
	Rigidbody& rigidbody = flower.AddComponent<Rigidbody>();
	rigidbody.SetType(RigidbodyType::Static);
	flower.AddComponent<BoxCollider>();
	flowerTransform.SetScale({ 5.0f });

	Entity& smiley = CreateEntity("Smiley");
	Transform& smileyTransform = smiley.GetTransform();
	smileyTransform.SetPosition({ 2.5, 15 });
	smileyTransform.SetRotation(25);
	smileyTransform.SetScale({ 5.0f, 2.5f });
	Graphic& smileyGraphic = smiley.AddComponent<Graphic>();
	smileyGraphic.SetTexture(RendererWindow::Get()->LoadTexture("Images/test2.png"));
	smiley.AddComponent<Rigidbody>();
	smiley.AddComponent<BoxCollider>();

}
