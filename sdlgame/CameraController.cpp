#include "CameraController.h"

#include "Entity.h"
#include "Input.h"
#include "Vector2f.h"
#include "Camera.h"

void CameraController::OnInit()
{
	m_Camera = &(GetEntity().GetComponent<Camera>());
}

void CameraController::OnUpdate(float t_timeStep)
{
	Transform& transform = GetEntity().GetTransform();
	float horizontal{};
	float vertical{};

	if (Input::GetKey(KeyCode::A))
		horizontal -= 1;

	if (Input::GetKey(KeyCode::D))
		horizontal += 1;

	if (Input::GetKey(KeyCode::W))
		vertical += 1;

	if (Input::GetKey(KeyCode::S))
		vertical -= 1;

	float speed = Input::GetKey(KeyCode::LShift) ? 25.0f : 10.0f;
	transform.SetPosition(transform.GetPosition() + (Vector2f{ horizontal, vertical } *t_timeStep * speed));

	float horizontal2{};

	if (Input::GetKey(KeyCode::Q))
		horizontal2 -= 1;

	if (Input::GetKey(KeyCode::E))
		horizontal2 += 1;

	m_Camera->SetOrtographicSize(m_Camera->GetOrtographicSize() + horizontal2 * t_timeStep * 10.0f);
}
