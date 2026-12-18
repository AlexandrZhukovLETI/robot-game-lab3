#include "TerminalInput.h"

#include <iostream>

#if defined(_WIN32)
#include <conio.h>
#include <cstdio>
#include <io.h>
#elif defined(__unix__) || defined(__APPLE__)
#include <termios.h>
#include <unistd.h>
#endif

bool TerminalInput::isInteractive(const std::istream& input) const {
	if (&input != &std::cin) return false;
#if defined(_WIN32)
	return _isatty(_fileno(stdin)) != 0;
#elif defined(__unix__) || defined(__APPLE__)
	termios settings{};
	return tcgetattr(STDIN_FILENO, &settings) == 0;
#else
	return false;
#endif
}

bool TerminalInput::readKey(std::istream& input, char& key) const {
	int value;
#if defined(_WIN32)
	value = _getch();
	if (value == 0 || value == 224) {
		_getch();
		key = '\0';
		return true;
	}
#elif defined(__unix__) || defined(__APPLE__)
	termios saved{};
	if (tcgetattr(STDIN_FILENO, &saved) != 0) return false;

	termios settings = saved;
	settings.c_lflag &= ~(ICANON | ECHO | ISIG);
	settings.c_cc[VMIN] = 1;
	settings.c_cc[VTIME] = 0;
	if (tcsetattr(STDIN_FILENO, TCSANOW, &settings) != 0) return false;
	try {
		value = input.get();
	} catch (...) {
		tcsetattr(STDIN_FILENO, TCSANOW, &saved);
		throw;
	}
	tcsetattr(STDIN_FILENO, TCSANOW, &saved);
#else
	value = input.get();
#endif
	if (value == 3 || value == 4) {
		input.setstate(std::ios::eofbit);
		return false;
	}
	if (value == std::istream::traits_type::eof()) return false;
	key = static_cast<char>(value);
	return true;
}
