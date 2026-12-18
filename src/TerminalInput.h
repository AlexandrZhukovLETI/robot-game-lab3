#pragma once

#include <istream>

class TerminalInput {
public:
	bool isInteractive(const std::istream& input) const;
	bool readKey(std::istream& input, char& key) const;
};
