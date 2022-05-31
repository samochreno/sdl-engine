#pragma once

#include <stdint.h>
#include <SDL2/SDL_image.h>

#include "Component.h"
#include "Vector2f.h"

class Graphic : public Component<Graphic>
{
public:
	void OnInit() override;
	void OnDestroy() override;

	void SetRenderingOrder(const int32_t& t_order);
	int32_t GetRenderingOrder() const;

	void SetTexture(SDL_Texture* const t_texture);
	SDL_Texture* GetTexture() const;

	void SetSize(const Vector2f& t_size);
	Vector2f GetSize() const;

	SDL_Rect GetRect() const;

private:
	int32_t m_RenderingOrder{};
	SDL_Texture* m_Texture{};
	Vector2f m_Size{ 1.0f };
};