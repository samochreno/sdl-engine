#pragma once

#include "Log.h"

#define STATIC_ASSERT(condition, message) static_assert(condition, message)
#define	DYNAMIC_ASSERT(condition, message) if (!(condition)) { LOG_ERROR(message); }

#define STATIC_ASSERT_IS_BASE_OF(x, base, message) STATIC_ASSERT((std::is_base_of<base, x>::value), message)
