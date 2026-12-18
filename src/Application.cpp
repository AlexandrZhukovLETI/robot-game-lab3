#include "Application.h"

#include <fstream>
#include <iterator>
#include <random>
#include <stdexcept>
#include <string>

Application::Application(std::istream& input, std::ostream& output)
	: input_(input), output_(output), renderer_(output, false) {}

void Application::run() {
	if (!bindings_.load("config/keys.txt")) {
		output_ << "Ошибка файла управления. Включены стандартные клавиши.\n";
	}
	std::string line;
	for (;;) {
		output_ << "Меню: 1 новая игра, 2 загрузить, q выход\n";
		if (!std::getline(input_, line) || line == "q") return;
		try {
			if (line == "2") {
				play(save_.read());
			} else if (line == "1") {
				output_ << "Режим: 1 карты из файла, 2 случайные, 3 бесконечный\n";
				if (!std::getline(input_, line)) return;
				if (line.size() != 1 || line.front() < '1' || line.front() > '3') {
					throw std::invalid_argument("Режим должен быть от 1 до 3");
				}
				play(startGame(line.front() - '0'));
			}
		} catch (const std::exception& error) {
			output_ << error.what() << '\n';
		}
	}
}

Session Application::startGame(int mode) const {
	std::string maps;
	if (mode == 1) {
		std::ifstream input("config/levels.txt");
		if (!input) throw std::runtime_error("Не удалось открыть файл уровней");
		maps.assign(std::istreambuf_iterator<char>(input), {});
	}
	return Session(mode, std::random_device{}(), std::move(maps));
}

void Application::play(Session session) {
	while (session.game().status() == Game::Status::Running) {
		output_ << "Уровень " << session.level() << '\n';
		renderer_.render(session.game());
		output_ << bindings_.help() << '\n';
		if (session.choosing()) output_ << "Выберите способность её клавишей\n";

		ConsoleCommand command;
		if (!bindings_.read(input_, output_, command, session.choosing())) return;
		try {
			switch (command.kind()) {
			case ConsoleCommand::Kind::Quit:
				return;
			case ConsoleCommand::Kind::Save:
				save_.write(session);
				output_ << "Сохранено\n";
				break;
			case ConsoleCommand::Kind::Load:
				session = save_.read();
				output_ << "Загружено\n";
				break;
			case ConsoleCommand::Kind::Inspect:
				break;
			case ConsoleCommand::Kind::Invalid:
				output_ << "Неверная команда. Для дальнего удара и телепортации укажите строку и столбец.\n";
				break;
			default:
				const auto result = session.act(command);
				if (!result.empty()) output_ << result << '\n';
				break;
			}
		} catch (const std::exception& error) {
			output_ << error.what() << '\n';
		}
	}
	renderer_.showResult(session.game().status());
}
