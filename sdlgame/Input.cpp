#include "Input.h"

#include <SDL2/SDL_keyboard.h>
#include <algorithm>

#include "KeyCode.h"
#include "Log.h"

// TODO: Finish switch statement.
static SDL_Scancode KeyCodeToSDLScancode(const KeyCode& t_keyCode)
{
	switch (t_keyCode)
	{
	case KeyCode::None:
	case KeyCode::Length:
	default:
		return SDL_SCANCODE_UNKNOWN;

	case KeyCode::A:
		return SDL_SCANCODE_A;
	case KeyCode::B:
		return SDL_SCANCODE_B;
	case KeyCode::C:
		return SDL_SCANCODE_C;
	case KeyCode::D:
		return SDL_SCANCODE_D;
	case KeyCode::E:
		return SDL_SCANCODE_E;
	case KeyCode::F:
		return SDL_SCANCODE_F;
	case KeyCode::G:
		return SDL_SCANCODE_G;
	case KeyCode::H:
		return SDL_SCANCODE_H;
	case KeyCode::I:
		return SDL_SCANCODE_I;
	case KeyCode::J:
		return SDL_SCANCODE_J;
	case KeyCode::K:
		return SDL_SCANCODE_K;
	case KeyCode::L:
		return SDL_SCANCODE_L;
	case KeyCode::M:
		return SDL_SCANCODE_M;
	case KeyCode::N:
		return SDL_SCANCODE_N;
	case KeyCode::O:
		return SDL_SCANCODE_O;
	case KeyCode::P:
		return SDL_SCANCODE_P;
	case KeyCode::Q:
		return SDL_SCANCODE_Q;
	case KeyCode::R:
		return SDL_SCANCODE_R;
	case KeyCode::S:
		return SDL_SCANCODE_S;
	case KeyCode::T:
		return SDL_SCANCODE_T;
	case KeyCode::U:
		return SDL_SCANCODE_U;
	case KeyCode::V:
		return SDL_SCANCODE_V;
	case KeyCode::W:
		return SDL_SCANCODE_W;
	case KeyCode::X:
		return SDL_SCANCODE_X;
	case KeyCode::Y:
		return SDL_SCANCODE_Y;
	case KeyCode::Z:
		return SDL_SCANCODE_Z;

	case KeyCode::Alpha1:
		return SDL_SCANCODE_1;
	case KeyCode::Alpha2:
		return SDL_SCANCODE_2;
	case KeyCode::Alpha3:
		return SDL_SCANCODE_3;
	case KeyCode::Alpha4:
		return SDL_SCANCODE_4;
	case KeyCode::Alpha5:
		return SDL_SCANCODE_5;
	case KeyCode::Alpha6:
		return SDL_SCANCODE_6;
	case KeyCode::Alpha7:
		return SDL_SCANCODE_7;
	case KeyCode::Alpha8:
		return SDL_SCANCODE_8;
	case KeyCode::Alpha9:
		return SDL_SCANCODE_9;
	case KeyCode::Alpha0:
		return SDL_SCANCODE_0;

	case KeyCode::F1:
		return SDL_SCANCODE_F1;
	case KeyCode::F2:
		return SDL_SCANCODE_F2;
	case KeyCode::F3:
		return SDL_SCANCODE_F3;
	case KeyCode::F4:
		return SDL_SCANCODE_F4;
	case KeyCode::F5:
		return SDL_SCANCODE_F5;
	case KeyCode::F7:
		return SDL_SCANCODE_F6;
	case KeyCode::F8:
		return SDL_SCANCODE_F8;
	case KeyCode::F9:
		return SDL_SCANCODE_F9;
	case KeyCode::F10:
		return SDL_SCANCODE_F10;
	case KeyCode::F11:
		return SDL_SCANCODE_F11;
	case KeyCode::F12:
		return SDL_SCANCODE_F12;
	case KeyCode::F13:
		return SDL_SCANCODE_F13;
	case KeyCode::F14:
		return SDL_SCANCODE_F14;
	case KeyCode::F15:
		return SDL_SCANCODE_F15;
	case KeyCode::F16:
		return SDL_SCANCODE_F16;
	case KeyCode::F17:
		return SDL_SCANCODE_F17;
	case KeyCode::F18:
		return SDL_SCANCODE_F18;
	case KeyCode::F19:
		return SDL_SCANCODE_F19;
	case KeyCode::F20:
		return SDL_SCANCODE_F20;
	case KeyCode::F21:
		return SDL_SCANCODE_F21;
	case KeyCode::F22:
		return SDL_SCANCODE_F22;
	case KeyCode::F23:
		return SDL_SCANCODE_F23;
	case KeyCode::F24:
		return SDL_SCANCODE_F24;

	case KeyCode::Return:
		return SDL_SCANCODE_RETURN;
	case KeyCode::Escape:
		return SDL_SCANCODE_ESCAPE;
	case KeyCode::Backspace:
		return SDL_SCANCODE_BACKSPACE;
	case KeyCode::Tab:
		return SDL_SCANCODE_TAB;
	case KeyCode::Space:
		return SDL_SCANCODE_SPACE;

	case KeyCode::Minus:
		return SDL_SCANCODE_MINUS;
	case KeyCode::Equals:
		return SDL_SCANCODE_EQUALS;
	case KeyCode::LeftBracket:
		return SDL_SCANCODE_LEFTBRACKET;
	case KeyCode::RightBracket:
		return SDL_SCANCODE_RIGHTBRACKET;
	case KeyCode::Backslash:
		return SDL_SCANCODE_BACKSLASH;

	case KeyCode::Semicolon:
		return SDL_SCANCODE_SEMICOLON;
	case KeyCode::Apostrophe:
		return SDL_SCANCODE_APOSTROPHE;
	case KeyCode::Grave:
		return SDL_SCANCODE_GRAVE;

	case KeyCode::Comma:
		return SDL_SCANCODE_COMMA;
	case KeyCode::Period:
		return SDL_SCANCODE_PERIOD;
	case KeyCode::Slash:
		return SDL_SCANCODE_SLASH;

	case KeyCode::CapsLock:
		return SDL_SCANCODE_CAPSLOCK;
	case KeyCode::ScrollLock:
		return SDL_SCANCODE_SCROLLLOCK;
	case KeyCode::NumLock:
		return SDL_SCANCODE_NUMLOCKCLEAR;
	case KeyCode::Printscreen:
		return SDL_SCANCODE_PRINTSCREEN;
	case KeyCode::Pause:
		return SDL_SCANCODE_PAUSE;
	case KeyCode::Insert:
		return SDL_SCANCODE_INSERT;

	case KeyCode::PageUp:
		return SDL_SCANCODE_PAGEUP;
	case KeyCode::PageDown:
		return SDL_SCANCODE_PAGEDOWN;
	case KeyCode::Home:
		return SDL_SCANCODE_HOME;
	case KeyCode::Delete:
		return SDL_SCANCODE_DELETE;
	case KeyCode::End:
		return SDL_SCANCODE_END;
	case KeyCode::Right:
		return SDL_SCANCODE_RIGHT;
	case KeyCode::Left:
		return SDL_SCANCODE_LEFT;
	case KeyCode::Up:
		return SDL_SCANCODE_UP;
	case KeyCode::Down:
		return SDL_SCANCODE_DOWN;

	case KeyCode::Application:
		return SDL_SCANCODE_APPLICATION;
	case KeyCode::Power:
		return SDL_SCANCODE_POWER;

	case KeyCode::Execute:
		return SDL_SCANCODE_EXECUTE;
	case KeyCode::Help:
		return SDL_SCANCODE_HELP;
	case KeyCode::Menu:
		return SDL_SCANCODE_MENU;
	case KeyCode::Select:
		return SDL_SCANCODE_SELECT;
	case KeyCode::Stop:
		return SDL_SCANCODE_STOP;
	case KeyCode::Undo:
		return SDL_SCANCODE_UNDO;
	case KeyCode::Redo:
		return SDL_SCANCODE_AGAIN;
	case KeyCode::Cut:
		return SDL_SCANCODE_CUT;
	case KeyCode::Copy:
		return SDL_SCANCODE_COPY;
	case KeyCode::Paste:
		return SDL_SCANCODE_PASTE;
	case KeyCode::Find:
		return SDL_SCANCODE_FIND;
	case KeyCode::Mute:
		return SDL_SCANCODE_MUTE;
	case KeyCode::VolumeUp:
		return SDL_SCANCODE_VOLUMEUP;
	case KeyCode::VolumeDown:
		return SDL_SCANCODE_VOLUMEDOWN;

	case KeyCode::AltErase:
		return SDL_SCANCODE_ALTERASE;
	case KeyCode::SysReq:
		return SDL_SCANCODE_SYSREQ;
	case KeyCode::Cancel:
		return SDL_SCANCODE_CANCEL;
	case KeyCode::Clear:
		return SDL_SCANCODE_CLEAR;
	case KeyCode::Prior:
		return SDL_SCANCODE_PRIOR;
	case KeyCode::Return2:
		return SDL_SCANCODE_RETURN2;
	case KeyCode::Separator:
		return SDL_SCANCODE_SEPARATOR;
	case KeyCode::Out:
		return SDL_SCANCODE_OUT;
	case KeyCode::Oper:
		return SDL_SCANCODE_OPER;
	case KeyCode::ClearAgain:
		return SDL_SCANCODE_CLEARAGAIN;
	case KeyCode::Crsel:
		return SDL_SCANCODE_CRSEL;
	case KeyCode::Exsel:
		return SDL_SCANCODE_EXSEL;

	case KeyCode::ThousandsSeparator:
		return SDL_SCANCODE_THOUSANDSSEPARATOR;
	case KeyCode::DecimalsSeparator:
		return SDL_SCANCODE_DECIMALSEPARATOR;
	case KeyCode::CurrencyUnit:
		return SDL_SCANCODE_CURRENCYUNIT;
	case KeyCode::CurrencySubUnit:
		return SDL_SCANCODE_CURRENCYSUBUNIT;

	case KeyCode::LCtrl:
		return SDL_SCANCODE_LCTRL;
	case KeyCode::LShift:
		return SDL_SCANCODE_LSHIFT;
	case KeyCode::LAlt:
		return SDL_SCANCODE_LALT;
	case KeyCode::LGui:
		return SDL_SCANCODE_LGUI;
	case KeyCode::RCtrl:
		return SDL_SCANCODE_RCTRL;
	case KeyCode::RShift:
		return SDL_SCANCODE_RSHIFT;
	case KeyCode::RAlt:
		return SDL_SCANCODE_RALT;
	case KeyCode::RGui:
		return SDL_SCANCODE_RGUI;

	case KeyCode::AudioNext:
		return SDL_SCANCODE_AUDIONEXT;
	case KeyCode::AudioPrev:
		return SDL_SCANCODE_AUDIOPREV;
	case KeyCode::AudioStop:
		return SDL_SCANCODE_AUDIOSTOP;
	case KeyCode::AudioPlay:
		return SDL_SCANCODE_AUDIOPLAY;
	case KeyCode::AudioMute:
		return SDL_SCANCODE_AUDIOMUTE;

	case KeyCode::MediaSelect:
		return SDL_SCANCODE_MEDIASELECT;
	case KeyCode::WWW:
		return SDL_SCANCODE_WWW;
	case KeyCode::Mail:
		return SDL_SCANCODE_MAIL;
	case KeyCode::Calculator:
		return SDL_SCANCODE_CALCULATOR;
	case KeyCode::Computer:
		return SDL_SCANCODE_COMPUTER;

	case KeyCode::ACSearch:
		return SDL_SCANCODE_AC_SEARCH;
	case KeyCode::ACHome:
		return SDL_SCANCODE_AC_HOME;
	case KeyCode::ACBack:
		return SDL_SCANCODE_AC_BACK;
	case KeyCode::ACForward:
		return SDL_SCANCODE_AC_FORWARD;
	case KeyCode::ACStop:
		return SDL_SCANCODE_AC_STOP;
	case KeyCode::ACRefresh:
		return SDL_SCANCODE_AC_REFRESH;
	case KeyCode::ACBookmarks:
		return SDL_SCANCODE_AC_BOOKMARKS;
	}
}

bool Input::GetKey(const KeyCode& t_keyCode)
{
	const SDL_Scancode scancode = KeyCodeToSDLScancode(t_keyCode);
	return m_KeyStates[scancode] == 1;
}

bool Input::GetKeyDown(const KeyCode& t_keyCode)
{
	const SDL_Scancode scancode = KeyCodeToSDLScancode(t_keyCode);
	return (m_PreviousKeyStates[scancode] == 0) && (m_KeyStates[scancode] == 1);
}

bool Input::GetKeyUp(const KeyCode& t_keyCode)
{
	const SDL_Scancode scancode = KeyCodeToSDLScancode(t_keyCode);
	return (m_PreviousKeyStates[scancode] == 1) && (m_KeyStates[scancode] == 0);
}

void Input::OnUpdate()
{
	const uint8_t* currentKeyStates = SDL_GetKeyboardState(nullptr);

	std::copy_n(m_KeyStates, SDL_Scancode::SDL_NUM_SCANCODES, m_PreviousKeyStates);
	std::copy_n(currentKeyStates, SDL_Scancode::SDL_NUM_SCANCODES, m_KeyStates);
}
