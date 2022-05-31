#pragma once

#include "Component.h"

class Camera;

class CameraController : public Component<CameraController>
{
public:
	void OnInit() override;
	void OnUpdate(float t_timeStep) override;

private:
	Camera* m_Camera{};
};