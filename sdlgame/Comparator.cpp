#include "Comparator.h"

#include "Graphic.h"

Comparator Comparator::Get()
{
	static Comparator instance{};
	return instance;
}

bool Comparator::operator()(const Graphic* t_lhs, const Graphic* t_rhs)
{
	return t_lhs->GetRenderingOrder() < t_rhs->GetRenderingOrder();
}