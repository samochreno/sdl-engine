#include "RendererWindow.h"

#include <stdint.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include "Log.h"

RendererWindow::RendererWindow(const char* t_title, int32_t t_width, int32_t t_height)
{
	if (m_Instance)
	{
		LOG_WARNING("An instance of RendererWindow already exists.");
		return;
	}

	m_Instance = this;

	m_Window = SDL_CreateWindow(
		t_title,
		SDL_WINDOWPOS_UNDEFINED,
		SDL_WINDOWPOS_UNDEFINED,
		t_width,
		t_height, 
		SDL_WINDOW_SHOWN
	);

	if (!m_Window)
	{
		LOG_ERROR("SDL_CreateWindow failed: " << SDL_GetError());
	}

	m_Renderer = SDL_CreateRenderer(m_Window, -1, SDL_RENDERER_ACCELERATED);

	m_Resolution = { (float)t_width, (float)t_height };
}

RendererWindow::~RendererWindow()
{
	SDL_DestroyWindow(m_Window);
}

RendererWindow* RendererWindow::Get()
{
	return m_Instance;
}

void RendererWindow::Clear() const
{
	SDL_RenderClear(m_Renderer);
}

void RendererWindow::Render(
	SDL_Texture* t_texture, 
	const SDL_Rect& t_dst, 
	const float& t_rotation, 
	SDL_RendererFlip t_flip
) const
{
	SDL_Point point{};
	point.x = t_dst.w / 2;
	point.y = t_dst.h / 2;

	SDL_RenderCopyEx(
		m_Renderer, 
		t_texture, 
		nullptr, 
		&t_dst,
		t_rotation,
		&point,
		t_flip
	);
}

void RendererWindow::Display() const
{
	SDL_RenderPresent(m_Renderer);
}

SDL_Texture* RendererWindow::LoadTexture(const char* t_filePath) const
{
	SDL_Texture* texture = nullptr;
	texture = IMG_LoadTexture(m_Renderer, t_filePath);

	if (!texture)
	{
		LOG_ERROR("IMG_loadTexture failed: " << SDL_GetError());
	}

	return texture;
}

Vector2f RendererWindow::GetResolution() const
{
	return m_Resolution;
}
