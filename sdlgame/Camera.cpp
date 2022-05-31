#include "Camera.h"

float Camera::GetOrtographicSize() const
{
    return m_OrtographicSize;
}

void Camera::SetOrtographicSize(const float& t_size)
{
    m_OrtographicSize = t_size;
}
