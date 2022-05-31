#pragma once

#include "Graphic.h"

class Comparator
{
public:
	static Comparator Get();

	bool operator()(const Graphic* t_lhs, const Graphic* t_rhs);

private:
	Comparator() = default;
	~Comparator() = default;
};
