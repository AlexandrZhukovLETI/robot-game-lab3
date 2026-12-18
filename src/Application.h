#pragma once

#include "Bindings.h"
#include "ConsoleRenderer.h"
#include "SaveFile.h"

#include <iosfwd>

class Application {
public:
	Application(std::istream& input, std::ostream& output);
	void run();

private:
	std::istream& input_;
	std::ostream& output_;
	Bindings bindings_;
	ConsoleRenderer renderer_;
	SaveFile save_;

	Session startGame(int mode) const;
	void play(Session session);
};
