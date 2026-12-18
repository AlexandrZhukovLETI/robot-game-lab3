#include "CampaignTests.h"
#include "Application.h"
#include "OverloadStatus.h"
#include "SaveFile.h"
#include "ConsoleRenderer.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <iostream>
#include <chrono>
#include "Bindings.h"
void CampaignTests::run() {
	auto check=[](bool ok) { if (!ok) throw std::logic_error("Ошибка проверки ЛР3"); };
	const auto original=std::filesystem::current_path();
	const auto temp=std::filesystem::temp_directory_path()/("robot-test-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
	std::filesystem::create_directory(temp);
	std::filesystem::current_path(temp);
	try {
		const std::string map = "PE... ..... ..... ..... .....";
		auto act = [](Session& session, const std::string& line) {
			ConsoleCommand command;
			if (!command.parse(line, session.choosing())) throw std::invalid_argument("Команда теста ЛР3");
			return session.act(command);
		};
		for (int mode=1;mode<=3;++mode) {
			Session session(mode, 42, mode == 1 ? map : "");
			SaveFile file;
			file.write(session);
			check(file.read().choosing());
			act(session, "4");
			act(session, "e");
			file.write(session);
			auto other=file.read();
			auto screen=[](const Session& s) {
				std::ostringstream output;
				ConsoleRenderer(output).render(s.game());
				return output.str();
			};
			check(screen(session)==screen(other));
			act(session, "e");
			act(other, "e");
			check(screen(session)==screen(other));
			std::ofstream("campaign.sav",std::ios::app)<<"broken";
			bool failed=false;
			try { other=file.read(); } catch(const std::exception&) { failed=true; }
			check(failed && screen(session)==screen(other));
		}
		bool transitioned=false;
		for (unsigned seed=0;seed<100 && !transitioned;++seed) {
			Session fixed(1, seed, map + "|" + map);
			act(fixed, "2");
			for (int step=0;step<100 && fixed.level()==1 && fixed.game().status()==Game::Status::Running;++step) {
				auto& game=fixed.game();
				auto pos=game.field().position(1);
				act(fixed, game.field().robot(0).energy()>=3 && game.field().distance(game.field().position(0).first,game.field().position(0).second,pos.first,pos.second)<=3
					? "2 "+std::to_string(pos.first)+" "+std::to_string(pos.second) : "e");
			}
			if (fixed.level()==2) {
				const auto& robot=fixed.game().field().robot(0);
				check(robot.energy() == GameRules::levelPlayerStartingEnergy && robot.ability(Ability::Kind::Ranged));
				check(robot.experience() == GameRules::killExperience);
				check(fixed.game().field().position(0) == std::make_pair(0, 0));
				transitioned=true;
			}
		}
		check(transitioned);
		GameField next(5, 5);
		next.addRobot(Robot(Robot::Team::Player), 0, 0);
		next.selectPlayer(0);
		Robot player = next.robot(0);
		player.learnAbility(Ability::Kind::Ranged);
		player.gainExperience(75);
		player.chooseAbility(Ability::Kind::Ranged);
		player.setHealth(73);
		player.setEnergy(0);
		player.addStatus(OverloadStatus());
		next.transferPlayer(0, player);
		const auto& transferred = next.robot(0);
		check(transferred.health() == 73 && transferred.rank() == player.rank());
		check(transferred.experience() == player.experience());
		check(transferred.energy() == GameRules::levelPlayerStartingEnergy);
		check(transferred.statusValue(StatusEffect::Kind::Overload) == 0);
		check(transferred.ability(Ability::Kind::Ranged)->level() == 2);

		RandomLevels<3> random("");
		RandomLevels<0> endless("");
		auto statusCells = [](const GameField& field) {
			int count = 0;
			for (int row = 0; row < field.height(); ++row) {
				for (int column = 0; column < field.width(); ++column) {
					if (field.cell(row, column).statusCount() > 0) ++count;
				}
			}
			return count;
		};
		for (int level = 1; level <= 3; ++level) {
			const auto world = random.create(level, 42);
			check(world.robot(1).rank() == level);
			check(statusCells(world) == 2 * level);
			check(random.last(level) == (level == 3));
			check(!endless.last(level));
		}

		Bindings bindings;
		std::ofstream("keys") << "w x\ns x\n";
		check(!bindings.load("keys"));
		auto readKey = [&](const std::string& line) {
			std::istringstream input(line);
			ConsoleCommand command;
			std::ostringstream output;
			check(bindings.read(input, output, command, false));
			return command;
		};
		check(readKey("w").action() == Game::Action::Up);
		std::ofstream("keys") << "w x\nw y\n";
		check(!bindings.load("keys"));
		std::ofstream("keys") << "w x\n";
		check(!bindings.load("keys"));

		std::filesystem::create_directory("config");
		std::ofstream("config/levels.txt") << map;
		std::ofstream keys("config/keys.txt");
		keys << "w x\n";
		for (char key : std::string("sade1234hnbiqkl")) keys << key << ' ' << key << '\n';
		keys.close();
		check(bindings.load("config/keys.txt"));
		check(readKey("x").kind() == ConsoleCommand::Kind::Move &&
			readKey("x").action() == Game::Action::Up);
		check(readKey("w").kind() == ConsoleCommand::Kind::Invalid);
		std::istringstream input("1\n1\nl\nk\n4\nl\nq\n2\nq\nq\n");
		std::ostringstream output;
		Application(input, output).run();
		check(output.str().find("Сохранение повреждено") != std::string::npos);
		check(output.str().find("Сохранено") != std::string::npos);
		check(output.str().find("Загружено") != std::string::npos);
		check(output.str().find("Способность выбрана") != std::string::npos);
	} catch (...) {
		std::filesystem::current_path(original);
		std::filesystem::remove_all(temp);
		throw;
	}
	std::filesystem::current_path(original);
	std::filesystem::remove_all(temp);
	std::cout<<"Lab3 campaign checks passed.\n";
}
