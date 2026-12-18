#pragma once

#include "ConsoleCommand.h"

#include <istream>
#include <ostream>
#include <string>

class Bindings {
public:
	bool load(const std::string& path);
	bool read(std::istream& input, std::ostream& output, ConsoleCommand& command, bool choosing) const;
	std::string help() const;

private:
	const std::string defaults_ = "wsade1234hnbiqkl";
	std::string keys_ = defaults_;
};
