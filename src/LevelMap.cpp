#include "LevelMap.h"
#include "StatusGenerator.h"
#include <sstream>
GameField LevelMap::build(const std::string& layout, int strength, unsigned seed) const {
	std::istringstream input(layout);
	std::vector<std::string> rows;
	std::string row;
	while (input >> row) rows.push_back(row);
	if (rows.empty()) throw std::runtime_error("Пустая карта");
	GameField field(rows.front().size(), rows.size());
	Robot player(Robot::Team::Player), enemy(Robot::Team::Enemy);
	player.setEnergy(GameRules::levelPlayerStartingEnergy);
	player.setVisionRadius(GameRules::levelPlayerVision);
	enemy.setMaximumHealth(GameRules::levelEnemyHealth);
	enemy.setHealth(GameRules::levelEnemyHealth);
	enemy.setEnergy(GameRules::levelStartingEnergy);
	enemy.setSpeed(GameRules::levelEnemySpeed);
	enemy.gainExperience(strength * enemy.experienceToNextRank());
	int players = 0;
	std::vector<std::pair<int,int>> enemies, factories;
	StatusGenerator effects(seed);
	for (int r = 0; r < field.height(); ++r) {
		if (rows[r].size() != rows.front().size()) throw std::runtime_error("Ширина карты");
		for (int c = 0; c < field.width(); ++c) {
			switch (char tile = rows[r][c]; tile) {
			case 'P': field.addRobot(player,r,c); ++players; break;
			case 'E': enemies.emplace_back(r,c); break;
			case 'F': factories.emplace_back(r,c); break;
			case '#': field.setPassable(r,c,false); break;
			case '*': field.addCellStatus(r,c,*effects.create()); break;
			case '.': break;
			default:
				if (tile < '1' || tile > '9') throw std::runtime_error("Неизвестная клетка");
				field.setMovementCost(r,c,tile-'0');
			}
		}
	}
	if (players != 1 || enemies.empty()) throw std::runtime_error("Нужны игрок и враг");
	for (auto pos : enemies) field.addRobot(enemy,pos.first,pos.second);
	for (auto pos : factories) field.addFactory(RobotFactory(pos.first,pos.second,GameRules::levelSpawnInterval,enemy));
	return field;
}
