#pragma once

#include <stdint.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "Vector2f.h"

class RendererWindow
{
public:
	RendererWindow(const char* t_title, int32_t t_width, int32_t t_height);
	~RendererWindow();

	static RendererWindow* Get();

	void Clear() const;
	void Render(
		SDL_Texture* t_texture, 
		const SDL_Rect& t_dst, 
		const float& t_rotation, 
		SDL_RendererFlip t_flip
	) const;
	void Display() const;

	SDL_Texture* LoadTexture(const char* t_filePath) const;

	Vector2f GetResolution() const;

private:
	inline static RendererWindow* m_Instance{};

	SDL_Window* m_Window{};
	SDL_Renderer* m_Renderer{};

	Vector2f m_Resolution{};
};