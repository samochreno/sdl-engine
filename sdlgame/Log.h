#pragma once

#include <iostream>

#define LOG_INFO(...) std::cout << "Info: " << __VA_ARGS__ << "\n";
#define LOG_WARNING(...) std::cout << "Warning: " << __VA_ARGS__ << "\n";
#define LOG_ERROR(...) std::cout << "Error: " << __VA_ARGS__ << "\n"; throw;