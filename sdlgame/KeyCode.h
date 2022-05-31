#pragma once

enum class KeyCode
{
	None,
	A, B, C, D, E, F, G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
	Alpha1, Alpha2, Alpha3, Alpha4, Alpha5, Alpha6, Alpha7, Alpha8, Alpha9, Alpha0,
	F1, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,
	F13, F14, F15, F16, F17, F18, F19, F20, F21, F22, F23, F24,
	Return, Escape, Backspace, Tab, Space,
	Minus, Equals, LeftBracket, RightBracket, Backslash,
	Semicolon, Apostrophe, Grave,
	Comma, Period, Slash,
	CapsLock, ScrollLock, NumLock, Printscreen, Pause, Insert,
	PageUp, PageDown, Home, Delete, End, Right, Left, Up, Down,
	Application, Power,
	Execute, Help, Menu, Select, Stop, Undo, Redo, Cut, Copy, Paste, Find, Mute, VolumeUp, VolumeDown,
	AltErase, SysReq, Cancel, Clear, Prior, Return2, Separator, Out, Oper, ClearAgain, Crsel, Exsel,
	ThousandsSeparator, DecimalsSeparator, CurrencyUnit, CurrencySubUnit,
	LCtrl, LShift, LAlt, LGui, RCtrl, RShift, RAlt, RGui,
	AudioNext, AudioPrev, AudioStop, AudioPlay, AudioMute,
	MediaSelect, WWW, Mail, Calculator, Computer,
	ACSearch, ACHome, ACBack, ACForward, ACStop, ACRefresh, ACBookmarks,

	KeypadDivide, KeypadMultiply, KeypadMinuus, KeypadPlus, KeypadEnter, KeypadPeriod, KeypadEquals, KeypadComma,
	Keypad1, Keypad2, Keypad3, Keypad4, Keypad5, Keypad6, Keypad7, Keypad8, Keypad9, Keypad0, Keypad00, Keypad000,
	KeypadLeftParen, KeypadRightParen, KeypadLeftBrace, KeypadRightBrace, KeypadTab, KeypadBackspace,
	KeypadA, KeypadB, KeypadC, KeypadD, KeypadE, KeypadF,
	KeypadXOR, KeypadPower, KeypadPercent, KeypadLess, KeypadGreater,
	KeypadAmpersand, KeypadDoubleAmpersand, KeypadVerticalBar, KeypadDoubleVerticalBar,
	KeypadColon, KeypadHash, KeypadSpace, KeypadAt, KeypadExclam,
	KeypadMemStore, KeypadMemRecall, KeypadMemAdd, KeypadMemSubtract, KeypadMemMultiply, KeypadMemDivide,
	KeypadPlusMinus, KeypadClear, KeypadClearEntry, KeypadBinary, KeypadOctal, KeypadDecimal, KeypadHexadecimal,

	Length // This is not a key.
};