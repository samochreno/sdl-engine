#pragma once

#include <array>
#include <stdint.h>
#include <SDL2/SDL_keyboard.h>

#include "KeyCode.h"

class Game;

class Input
{
	friend class Game;

public:
	static bool GetKey(const KeyCode& t_keyCode);
	static bool GetKeyDown(const KeyCode& t_keyCode);
	static bool GetKeyUp(const KeyCode& t_keyCode);

private:
	static void OnUpdate();

	inline static uint8_t m_PreviousKeyStates[SDL_Scancode::SDL_NUM_SCANCODES];
	inline static uint8_t m_KeyStates[SDL_Scancode::SDL_NUM_SCANCODES];
};