#pragma once

#include "Component.h"

class Camera : public Component<Camera>
{
public:
	float GetOrtographicSize() const;
	void SetOrtographicSize(const float& t_size);

private:
	float m_OrtographicSize{ 10.0f };
};