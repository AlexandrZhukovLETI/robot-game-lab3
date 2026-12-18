#include "SaveFile.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iterator>
#include <sstream>
#include <stdexcept>

unsigned SaveFile::checksum(const std::string& data) const {
	unsigned hash = 2166136261u;
	for (unsigned char byte : data) hash = (hash ^ byte) * 16777619u;
	return hash;
}

void SaveFile::write(const Session& session) const {
	if (session.game().status() != Game::Status::Running) throw std::logic_error("Игра завершена");
	std::ostringstream data;
	data << session.mode_ << ' ' << session.seed_ << ' ' << std::quoted(session.maps_) << '\n';
	for (const auto& command : session.commands_) data << command << '\n';
	const auto payload = data.str();

	try {
		std::ofstream file("campaign.tmp", std::ios::binary);
		file << "ROBOTS3-BASE " << checksum(payload) << '\n' << payload;
		file.close();
		if (!file) throw std::runtime_error("Не удалось записать сохранение");
		std::filesystem::rename("campaign.tmp", "campaign.sav");
	} catch (...) {
		std::error_code error;
		std::filesystem::remove("campaign.tmp", error);
		throw;
	}
}

Session SaveFile::read() const {
	std::ifstream file("campaign.sav", std::ios::binary);
	if (!file) throw std::runtime_error("Не удалось открыть сохранение");

	std::string header, version, extra;
	unsigned signature;
	std::getline(file, header);
	std::istringstream prefix(header);
	if (!(prefix >> version >> signature) || version != "ROBOTS3-BASE" || (prefix >> extra)) {
		throw std::runtime_error("Некорректный формат сохранения");
	}
	std::string payload((std::istreambuf_iterator<char>(file)), {});
	if (file.bad() || checksum(payload) != signature) {
		throw std::runtime_error("Сохранение повреждено");
	}

	std::istringstream data(payload);
	int mode;
	unsigned seed;
	std::string maps, line;
	if (!(data >> mode) || (data >> std::ws).peek() == '-' || !(data >> seed) ||
		(data >> std::ws).peek() != '"' || !(data >> std::quoted(maps)) ||
		!std::getline(data, line) || !line.empty()) {
		throw std::runtime_error("Некорректные параметры партии");
	}
	Session restored(mode, seed, std::move(maps));
	while (std::getline(data, line)) {
		ConsoleCommand command;
		if (!command.parse(line, restored.choosing()) || command.text() != line) {
			throw std::runtime_error("Некорректная команда в сохранении");
		}
		restored.act(command);
	}
	if (restored.game().status() != Game::Status::Running) {
		throw std::runtime_error("Сохранение содержит завершённую партию");
	}
	return restored;
}
