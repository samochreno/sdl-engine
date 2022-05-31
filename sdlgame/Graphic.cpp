#include "Graphic.h"

#include <stdint.h>

#include "Game.h"

void Graphic::OnInit()
{
	m_RenderingOrder = 0;
	Game::AddGraphic(*this);
}

void Graphic::OnDestroy()
{
	Game::RemoveGraphic(*this);
}

void Graphic::SetRenderingOrder(const int32_t& t_order)
{
	Game::RemoveGraphic(*this);
	m_RenderingOrder = t_order;
	Game::AddGraphic(*this); // Insert at new rendering order position.
}

int32_t Graphic::GetRenderingOrder() const
{
	return m_RenderingOrder;
}

void Graphic::SetTexture(SDL_Texture* const t_texture)
{
	m_Texture = t_texture;
}

SDL_Texture* Graphic::GetTexture() const
{
	return m_Texture;
}

void Graphic::SetSize(const Vector2f& t_size)
{
	m_Size = t_size;
}

Vector2f Graphic::GetSize() const
{
	return m_Size;
}
