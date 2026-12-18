#include "Bindings.h"
#include "TerminalInput.h"

#include <fstream>
#include <set>
#include <sstream>

bool Bindings::load(const std::string& path) {
	keys_ = defaults_;
	std::ifstream file(path);
	std::set<char> actions, keys;
	std::string line, candidate = defaults_;
	while (std::getline(file, line)) {
		std::istringstream row(line);
		char action, key;
		std::string extra;
		if (!(row >> action >> key) || (row >> extra) || key < '!' || key > '~') return false;
		const auto position = defaults_.find(action);
		if (position == std::string::npos || !actions.insert(action).second || !keys.insert(key).second) {
			return false;
		}
		candidate[position] = key;
	}
	if (file.bad() || actions.size() != defaults_.size()) return false;
	keys_ = candidate;
	return true;
}

bool Bindings::read(std::istream& input, std::ostream& output, ConsoleCommand& command, bool choosing) const {
	const TerminalInput terminal;
	std::string line;
	if (terminal.isInteractive(input)) {
		output.flush();
		char key;
		if (!terminal.readKey(input, key)) return false;
		const auto position = keys_.find(key);
		if (!choosing && position != std::string::npos && (defaults_[position] == '2' || defaults_[position] == '4')) {
			output << "Строка и столбец цели: " << std::flush;
			if (!std::getline(input, line)) return false;
			line.insert(0, std::string(1, key) + " ");
		} else {
			line = key;
		}
	} else if (!std::getline(input, line)) {
		return false;
	}
	const auto first = line.find_first_not_of(" \t");
	const auto key = first == std::string::npos ? std::string::npos : keys_.find(line[first]);
	if (key == std::string::npos) {
		command = ConsoleCommand();
	} else {
		line[first] = defaults_[key];
		command.parse(line, choosing);
	}
	return true;
}

std::string Bindings::help() const {
	const char* names[] = {"вверх", "вниз", "влево", "вправо", "конец хода",
		"удар вокруг", "дальний удар", "лечение", "телепорт", "аптечка",
		"энергия", "усиление", "осмотр", "меню", "сохранить", "загрузить"};
	std::string text;
	for (std::size_t index = 0; index < keys_.size(); ++index) {
		if (!text.empty()) text += " | ";
		text += std::string(1, keys_[index]) + " — " + names[index];
	}
	return text;
}
