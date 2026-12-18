#include "Lab2Tests.h"
#include "Game.h"
#include "GameController.h"
#include "ConsoleCommand.h"
#include "StatusGenerator.h"
#include "SlowStatus.h"
#include "OverloadStatus.h"
#include "BurningStatus.h"
#include "ShieldStatus.h"
#include "PickupStatus.h"
#include "AttackBoostStatus.h"
#include "AreaAbility.h"
#include "RangedAbility.h"
#include "HealingAbility.h"
#include "TeleportAbility.h"
#include "Lab2Rules.h"
#include <climits>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <type_traits>

void Lab2Tests::check(bool condition, const std::string& message) {
	++checks_;
	if (!condition) throw std::runtime_error("Lab2: " + message);
}
void Lab2Tests::statuses() {
	static_assert(std::is_abstract<Ability>::value, "Ability is an interface");
	static_assert(std::is_abstract<StatusEffect>::value, "Status is an interface");
	Robot robot(Robot::Team::Player);
	robot.addStatus(SlowStatus());
	robot.addStatus(SlowStatus());
	check(robot.statusValue(StatusEffect::Kind::Slow) == 2, "slow stacks");
	Robot copy = robot;
	copy.endTurn();
	check(copy.statusValue(StatusEffect::Kind::Slow) == 1 && robot.statusValue(StatusEffect::Kind::Slow) == 2, "status copy independent");
	copy.endTurn();
	check(!copy.isSlowed(), "slow expires");
	robot.addStatus(OverloadStatus());
	robot.addStatus(OverloadStatus());
	check(robot.consumeOverload() && !robot.consumeOverload(), "overload collapses into one");
	robot.addStatus(BurningStatus(2));
	robot.addStatus(BurningStatus(3));
	check(robot.statusValue(StatusEffect::Kind::Burning) == 5, "burn duration stacks");
	for (int turn = 0; turn < 5; ++turn) robot.endTurn();
	check(robot.health() == 75 && robot.statusValue(StatusEffect::Kind::Burning) == 0, "burn ticks and expires");
	robot.endTurn();
	check(robot.health() == 75, "expired burn does no damage");
	robot.addStatus(ShieldStatus(10));
	robot.addStatus(ShieldStatus(5));
	robot.takeDamage(15);
	check(robot.health() == 75 && robot.statusValue(StatusEffect::Kind::Shield) == 15, "equal hit does not break shield");
	robot.takeDamage(20);
	check(robot.health() == 70 && robot.statusValue(StatusEffect::Kind::Shield) == 0, "shield absorbs threshold and breaks");
	robot.addStatus(ShieldStatus(3));
	robot.addStatus(BurningStatus(1));
	robot.endTurn();
	check(robot.health() == 68, "burn breaks shield safely during status iteration");
	Robot attacker(Robot::Team::Enemy);
	Robot target(Robot::Team::Player);
	target.setHealth(1);
	target.addStatus(ShieldStatus(100));
	check(attacker.interact(target) == Robot::Interaction::BlockedAttack && target.health() == 1 && attacker.experience() == 0, "shield prevents false kill");
	bool rejected = false;
	try { BurningStatus invalid(0); } catch (const std::invalid_argument&) { rejected = true; }
	check(rejected, "invalid duration rejected");
	robot.addStatus(SlowStatus(INT_MAX));
	rejected = false;
	try { robot.addStatus(SlowStatus()); } catch (const std::overflow_error&) { rejected = true; }
	check(rejected && robot.statusValue(StatusEffect::Kind::Slow) == INT_MAX, "stack overflow preserves value");
}
void Lab2Tests::abilities() {
	GameField field(10, 10);
	Robot player(Robot::Team::Player);

	player.setMaximumEnergy(100);
	player.setEnergy(100);
	for (int kind = 0; kind < 4; ++kind) player.learnAbility(static_cast<Ability::Kind>(kind));
	field.addRobot(player, 3, 3);
	field.selectPlayer(0);
	field.addRobot(Robot(Robot::Team::Enemy), 4, 4);
	field.addRobot(Robot(Robot::Team::Player), 2, 2);
	field.addRobot(Robot(Robot::Team::Enemy), 3, 6);
	check(field.useAbility(0, Ability::Kind::Area, 0, 0) == GameField::AbilityResult::Applied, "area used");
	check(field.robot(1).health() == 86 && field.robot(2).health() == 86 && field.robot(3).health() == 100, "area hits all nearby robots including allies");
	check(field.robot(0).health() == 100 && field.robot(0).energy() == 96, "area excludes caster and charges energy");
	check(field.robot(1).statusValue(StatusEffect::Kind::Overload) == 1, "area overload");
	check(field.useAbility(0, Ability::Kind::Ranged, 3, 6) == GameField::AbilityResult::Applied, "ranged boundary");
	check(field.robot(3).health() == 80 && field.robot(3).statusValue(StatusEffect::Kind::Burning) == 3, "ranged burns");
	const int beforeInvalid = field.robot(0).energy();
	check(field.useAbility(0, Ability::Kind::Ranged, INT_MAX, INT_MIN) == GameField::AbilityResult::InvalidTarget, "extreme coordinates rejected");
	check(field.useAbility(0, Ability::Kind::Ranged, 3, 3) == GameField::AbilityResult::InvalidTarget && field.robot(0).energy() == beforeInvalid, "self target rejected without energy cost");
	field.addRobotStatus(0, OverloadStatus());
	check(field.useAbility(0, Ability::Kind::Healing, 0, 0) == GameField::AbilityResult::Overloaded && field.robot(0).energy() == beforeInvalid, "overload cancels without cost");
	check(field.useAbility(0, Ability::Kind::Healing, 0, 0) == GameField::AbilityResult::Applied && field.robot(0).statusValue(StatusEffect::Kind::Shield) == 25, "overhealing becomes shield");
	field.setPassable(3, 4, false);
	check(field.useAbility(0, Ability::Kind::Teleport, 3, 4) == GameField::AbilityResult::InvalidTarget, "teleport wall rejected");
	check(field.useAbility(0, Ability::Kind::Teleport, 4, 4) == GameField::AbilityResult::InvalidTarget, "teleport occupied rejected");
	check(field.useAbility(0, Ability::Kind::Teleport, 9, 3) == GameField::AbilityResult::InvalidTarget, "teleport outside radius");
	field.addCellStatus(8, 3, BurningStatus(2));
	check(field.useAbility(0, Ability::Kind::Teleport, 8, 3) == GameField::AbilityResult::Applied && field.position(0) == std::make_pair(8, 3), "teleport at radius five");
	check(field.robot(0).statusValue(StatusEffect::Kind::Burning) == 2 && field.cell(8, 3).statusCount() == 0, "teleport activates destination cell");
	field.addRobotStatus(0, SlowStatus());
	check(field.useAbility(0, Ability::Kind::Teleport, 7, 3) == GameField::AbilityResult::InvalidTarget, "slow prevents teleport");
	check(field.useAbility(0, Ability::Kind::Healing, 0, 0) == GameField::AbilityResult::Applied, "slow allows nonmovement ability");
	GameField learningField(5, 5);
	learningField.addRobot(Robot(Robot::Team::Player), 0, 0);
	learningField.selectPlayer(0);
	Robot learner = learningField.robot(0);
	learner.learnAbility(Ability::Kind::Area);
	learner.gainExperience(250);
	check(learner.pendingChoices() == 5, "one choice per rank");
	learner.chooseAbility(Ability::Kind::Area);
	learner.chooseAbility(Ability::Kind::Ranged);
	learner.chooseAbility(Ability::Kind::Healing);
	learner.chooseAbility(Ability::Kind::Teleport);
	learner.chooseAbility(Ability::Kind::Teleport);
	check(learner.abilityCount() == 4 && learner.pendingChoices() == 0 && learner.ability(Ability::Kind::Area)->level() == 2, "learn and upgrade choices");
	check(learner.ability(Ability::Kind::Teleport)->energyCost() == 4, "teleport cost upgrade");
	for (int i = 0; i < 10; ++i) learner.upgradeAbility(Ability::Kind::Teleport);
	check(learner.ability(Ability::Kind::Teleport)->energyCost() == 1, "teleport retains positive cost");
	Robot copied = learner;
	copied.upgradeAbility(Ability::Kind::Area);
	check(learner.ability(Ability::Kind::Area)->level() == 2 && copied.ability(Ability::Kind::Area)->level() == 3, "ability upgrades independent after copy");
	GameField upgraded(7, 7);
	Robot skilled(Robot::Team::Player);
	skilled.learnAbility(Ability::Kind::Area);
	skilled.learnAbility(Ability::Kind::Ranged);
	skilled.learnAbility(Ability::Kind::Healing);
	skilled.upgradeAbility(Ability::Kind::Area);
	skilled.upgradeAbility(Ability::Kind::Ranged);
	skilled.upgradeAbility(Ability::Kind::Healing);
	skilled.setHealth(50);
	upgraded.addRobot(skilled, 0, 0);
	upgraded.addRobot(Robot(Robot::Team::Enemy), 2, 2);
	upgraded.useAbility(0, Ability::Kind::Area, 0, 0);
	check(upgraded.robot(1).health() == 86, "area upgrade extends radius to two");
	upgraded.useAbility(0, Ability::Kind::Ranged, 2, 2);
	check(upgraded.robot(1).health() == 56, "ranged upgrade adds damage");
	upgraded.useAbility(0, Ability::Kind::Healing, 0, 0);
	check(upgraded.robot(0).health() == 85 && upgraded.robot(0).energy() == 0, "healing upgrade adds healing");
	GameField poor(5, 5);
	Robot exhausted(Robot::Team::Player);
	exhausted.learnAbility(Ability::Kind::Healing);
	exhausted.setEnergy(2);
	poor.addRobot(exhausted, 0, 0);
	check(poor.useAbility(0, Ability::Kind::Healing, 0, 0) == GameField::AbilityResult::NoEnergy && poor.robot(0).energy() == 2, "insufficient energy no side effects");
}
void Lab2Tests::cellsAndInventory() {
	GameField field(5, 5);
	Robot player(Robot::Team::Player);

	player.setHealth(50);
	player.setEnergy(0);
	field.addRobot(player, 2, 1);
	field.selectPlayer(0);
	field.addCellStatus(2, 2, SlowStatus());
	field.addCellStatus(2, 2, PickupStatus(Inventory::Item::Health));
	field.setMovementCost(2, 2, 2);
	int budget = 4;
	check(field.moveRobot(0, 2, 2, budget), "enter status cell");
	check(field.robot(0).isSlowed() && field.robot(0).itemCount(Inventory::Item::Health) == 1 && field.cell(2, 2).statusCount() == 1, "both effects applied and exactly one removed");
	check(!field.moveRobot(0, 2, 3, budget) && budget == 2, "slow blocks further movement");
	field.endRobotTurn(0);
	check(field.moveRobot(0, 2, 3, budget), "movement restored after turn");
	check(field.useItem(0, Inventory::Item::Health) && field.robot(0).health() == 80, "health item");
	check(!field.useItem(0, Inventory::Item::Health), "no item reuse");
	field.addRobotStatus(0, PickupStatus(Inventory::Item::Energy));
	check(field.useItem(0, Inventory::Item::Energy) && field.robot(0).energy() == 6, "energy item");
	field.addRobotStatus(0, PickupStatus(Inventory::Item::Attack));
	const int base = field.robot(0).attack();
	check(field.useItem(0, Inventory::Item::Attack) && field.robot(0).attack() == base + 10, "attack potion");
	for (int i = 0; i < 3; ++i) field.endRobotTurn(0);
	check(field.robot(0).attack() == base, "attack bonus expires");
	Robot enemy(Robot::Team::Enemy);
	enemy.addStatus(PickupStatus(Inventory::Item::Health));
	check(!enemy.hasInventory() && enemy.itemCount(Inventory::Item::Health) == 0, "enemy cannot receive inventory item");
	bool rejected = false;
	try { field.selectPlayer(field.addRobot(enemy, 0, 0)); } catch (const std::logic_error&) { rejected = true; }
	check(rejected, "enemy inventory rejected");
	int counts[3]{};
	for (unsigned int seed = 0; seed < 40; ++seed) {
		GameField generated(30, 30);
		StatusGenerator(seed).populate(generated);
		for (int row = 0; row < 30; ++row) {
			for (int column = 0; column < 30; ++column) {
				const auto amount = generated.cell(row, column).statusCount();
				check(amount <= 2, "at most two cell effects");
				++counts[amount];
			}
		}
	}
	check(counts[0] > counts[1] && counts[1] > counts[2] && counts[2] > 0, "decreasing probabilities of zero one two effects");
	bool removedSlow = false, removedBurn = false;
	for (unsigned int seed = 0; seed < 30; ++seed) {
		Cell cell;
		cell.addStatus(SlowStatus());
		cell.addStatus(BurningStatus());
		std::mt19937 generator(seed);
		Robot first(Robot::Team::Player), second(Robot::Team::Player);
		cell.enter(first, generator);
		cell.enter(second, generator);
		removedSlow = removedSlow || !second.isSlowed();
		removedBurn = removedBurn || second.statusValue(StatusEffect::Kind::Burning) == 0;
		check(cell.statusCount() == 0, "second visit consumes final effect");
	}
	check(removedSlow && removedBurn, "different random effects can be removed");
}
void Lab2Tests::commandsAndGame() {
	ConsoleCommand command;
	check(command.parse("2 1 3") && command.kind() == ConsoleCommand::Kind::Ability && command.row() == 1 && command.column() == 3, "target parser");
	for (const auto& invalid : {"2", "2 1", "2 1 3 extra", "4 999999999999999999 0", "w d", "5", ""})
		check(!command.parse(invalid), "invalid command rejected");
	GameField field(7, 7);
	field.addRobot(Robot(Robot::Team::Player), 0, 0);
	field.addRobot(Robot(Robot::Team::Enemy), 6, 6);
	Game game(field, 0, 42);
	game.chooseInitialAbility(Ability::Kind::Healing);
	check(game.field().robot(1).abilityCount() == 1 && !game.field().robot(1).hasInventory(), "enemy gets random ability and no inventory");
	for (int i = 0; i < 3; ++i) check(game.useAbility(Ability::Kind::Healing) == GameField::AbilityResult::Applied, "repeat ability same turn");
	check(game.turn() == 0 && game.remainingMovement() == 4 && game.field().robot(0).energy() == 1, "abilities do not consume turn or movement");
	check(game.useAbility(Ability::Kind::Healing) == GameField::AbilityResult::NoEnergy, "repeat stops on energy");
	game.performAction(Game::Action::EndTurn);
	check(game.field().robot(0).energy() == 3, "end turn restores energy");
	GameField victory(5, 5);
	Robot weak(Robot::Team::Enemy);
	weak.setHealth(15);
	victory.addRobot(Robot(Robot::Team::Player), 0, 0);
	victory.addRobot(weak, 0, 3);
	std::istringstream input("2\n2 0 3\n");
	std::ostringstream output;
	GameController(input, output, Game(victory, 0, 3)).run();
	check(output.str().find("Победа!") != std::string::npos, "CLI ability victory");
	GameField ranks(5, 5);
	Robot learner(Robot::Team::Player);
	learner.setExperienceToNextRank(10);
	ranks.addRobot(learner, 0, 0);
	ranks.addRobot(weak, 0, 1);
	ranks.addRobot(Robot(Robot::Team::Enemy), 4, 4);
	std::istringstream choiceInput("2\n2 0 1\n1\n3\ni\nq\n");
	std::ostringstream choiceOutput;
	GameController(choiceInput, choiceOutput, Game(ranks, 0, 3)).run();
	check(choiceOutput.str().find("Новый ранг") != std::string::npos && choiceOutput.str().find("1 - Удар вокруг [уровень 1") != std::string::npos, "CLI rank choices");
	GameField factory(7, 7);
	factory.addFactory(RobotFactory(2, 2, 1, Robot(Robot::Team::Enemy)));
	factory.advanceFactories();
	check(factory.robot(0).abilityCount() == 1, "factory spawn gets ability");
}
void Lab2Tests::randomGames() {
	std::mt19937 generator(772);
	for (unsigned int seed = 0; seed < 30; ++seed) {
		GameField field(10, 8);
		Robot player(Robot::Team::Player);
		player.setMaximumHealth(10000);
		player.setHealth(10000);
		player.setMaximumEnergy(100);
		player.setEnergy(100);
		for (int kind = 0; kind < 4; ++kind) player.learnAbility(static_cast<Ability::Kind>(kind));
		field.addRobot(player, 7, 0);
		field.addRobot(Robot(Robot::Team::Enemy), 0, 9);
		field.addFactory(RobotFactory(2, 6, 3, Robot(Robot::Team::Enemy)));
		StatusGenerator(seed).populate(field);
		Game game(field, 0, seed);
		for (int step = 0; step < 200 && game.status() == Game::Status::Running; ++step) {
			const int command = static_cast<int>(generator() % 12);
			if (command < 5) game.performAction(static_cast<Game::Action>(command));
			else if (command < 9) game.useAbility(static_cast<Ability::Kind>(command - 5), static_cast<int>(generator() % 10) - 1, static_cast<int>(generator() % 12) - 1);
			else game.useItem(static_cast<Inventory::Item>(command - 9));
			while (game.field().robot(0).pendingChoices() > 0) game.chooseRankAbility(static_cast<Ability::Kind>(generator() % 4));
			std::vector<bool> occupied(80, false);
			for (std::size_t i = 0; i < game.field().robotCount(); ++i) {
				const auto& robot = game.field().robot(i);
				check(robot.health() >= 0 && robot.health() <= robot.maximumHealth(), "random health invariant");
				check(robot.energy() >= 0 && robot.energy() <= robot.maximumEnergy(), "random energy invariant");
				if (!robot.isAlive()) continue;
				const auto position = game.field().position(i);
				check(game.field().cell(position.first, position.second).isPassable(), "random passability");
				const auto cell = static_cast<std::size_t>(position.first * 10 + position.second);
				check(!occupied[cell], "random no overlapping robots");
				occupied[cell] = true;
			}
		}
	}
}
void Lab2Tests::run() {
	statuses();
	abilities();
	cellsAndInventory();
	commandsAndGame();
	randomGames();
	regressions();
	std::cout << "Lab2 passed: " << checks_ << " checks.\n";
}

void Lab2Tests::regressions() {
	for (int kind = 0; kind < 4; ++kind) {
		Game game;
		const auto abilityKind = static_cast<Ability::Kind>(kind);
		game.chooseInitialAbility(abilityKind);
		const Robot& player = game.field().robot(game.playerIndex());
		check(player.energy() >= player.ability(abilityKind)->energyCost(), "every initial ability is affordable");
		if (abilityKind == Ability::Kind::Teleport) {
			check(game.useAbility(abilityKind, 7, 3) == GameField::AbilityResult::Applied, "initial teleport works before first end turn");
			check(game.turn() == 0 && game.field().position(game.playerIndex()) == std::make_pair(7, 3), "initial teleport preserves turn");
		}
	}
	GameField field(5, 5);
	field.addRobot(Robot(Robot::Team::Player), 2, 2);
	field.addRobot(Robot(Robot::Team::Player), 4, 0);
	field.addRobot(Robot(Robot::Team::Enemy), 4, 4);
	field.selectPlayer(0);
	field.addRobotStatus(0, PickupStatus(Inventory::Item::Health));
	field.selectPlayer(0);
	check(field.robot(0).itemCount(Inventory::Item::Health) == 1, "reselecting same player preserves items");
	bool rejected = false;
	try { field.selectPlayer(1); } catch (const std::logic_error&) { rejected = true; }
	check(rejected && !field.robot(1).hasInventory(), "ally cannot become second inventory owner");
	field.addRobotStatus(1, PickupStatus(Inventory::Item::Health));
	check(field.robot(1).itemCount(Inventory::Item::Health) == 0, "ally cannot receive pickups");
	const auto copiedIndex = field.addRobot(field.robot(0), 0, 0);
	check(!field.robot(copiedIndex).isPlayerControlled() && !field.robot(copiedIndex).hasInventory(), "placing copied player does not duplicate control or inventory");
	field.setMovementCost(2, 3, 3);
	field.addCellStatus(2, 3, SlowStatus());
	field.addCellStatus(2, 1, BurningStatus());
	Game game(field, 0, 7);
	std::ostringstream output;
	ConsoleRenderer renderer(output);
	renderer.render(game);
	const auto rowStart = output.str().find("\n  2 ");
	check(rowStart != std::string::npos, "rendered row is present");
	std::istringstream renderedRow(output.str().substr(rowStart));
	int rowNumber;
	std::string first, normalStatus, playerSymbol, costlyStatus;
	renderedRow >> rowNumber >> first >> normalStatus >> playerSymbol >> costlyStatus;
	check(rowNumber == 2 && normalStatus == ".*" && playerSymbol == "P" && costlyStatus == "3*", "map shows terrain cost and status together");
	check(game.field().robot(0).hasInventory() && !game.field().robot(1).hasInventory(), "game retains sole inventory owner");
	GameField copy = field;
	copy.addRobotStatus(0, PickupStatus(Inventory::Item::Energy));
	check(copy.robot(0).itemCount(Inventory::Item::Energy) == 1 && field.robot(0).itemCount(Inventory::Item::Energy) == 0, "copied field owns independent inventory");
	GameField reuse(5, 5);
	reuse.addRobot(Robot(Robot::Team::Player), 0, 0);
	reuse.addRobot(Robot(Robot::Team::Enemy), 0, 1);
	reuse.selectPlayer(0);
	reuse.damageRobot(1, 0, 100);
	const auto replacement = reuse.addRobot(Robot(Robot::Team::Enemy), 0, 0);
	check(replacement != 0 && reuse.robot(0).isPlayerControlled() && !reuse.robot(replacement).hasInventory(), "dead controlled slot is not replaced by factory enemy");
	GameField battle(5, 5);
	battle.addRobot(Robot(Robot::Team::Player), 0, 0);
	battle.addRobot(Robot(Robot::Team::Enemy), 0, 1);
	battle.addRobotStatus(1, ShieldStatus(14));
	Game duel(battle, 0, 3);
	const auto event = duel.performAction(Game::Action::Right);
	check(event == Game::Event::BlockedAttack && duel.field().robot(1).health() == 100, "blocked hit becomes distinct game event");
	std::ostringstream message;
	ConsoleRenderer(message).showEvent(event);
	check(message.str().find("Враг получил урон") == std::string::npos && message.str().find("не уменьшила") != std::string::npos, "blocked attack message is truthful");
	Robot attacker(Robot::Team::Player), victim(Robot::Team::Enemy);
	victim.addStatus(ShieldStatus(10));
	check(attacker.interact(victim) == Robot::Interaction::Attack && victim.health() == 96, "partial absorption still reports actual damage");
	attacker.setAttack(0);
	check(attacker.interact(victim) == Robot::Interaction::BlockedAttack && victim.health() == 96, "zero attack does not claim damage");
	std::vector<std::unique_ptr<StatusEffect>> effects;
	effects.push_back(std::make_unique<SlowStatus>(INT_MAX));
	effects.push_back(std::make_unique<BurningStatus>(INT_MAX));
	effects.push_back(std::make_unique<ShieldStatus>(INT_MAX));
	effects.push_back(std::make_unique<AttackBoostStatus>(INT_MAX));
	for (auto& effect : effects) {
		rejected = false;
		try { effect->merge(*effect); } catch (const std::overflow_error&) { rejected = true; }
		check(rejected && effect->value() == INT_MAX, "shared merge check preserves value on overflow");
		rejected = false;
		try { effect->merge(OverloadStatus()); } catch (const std::invalid_argument&) { rejected = true; }
		check(rejected && effect->value() == INT_MAX, "shared merge rejects different kind");
	}
	std::vector<std::shared_ptr<const Ability>> abilities;
	abilities.push_back(std::make_shared<AreaAbility>(INT_MAX));
	abilities.push_back(std::make_shared<RangedAbility>(INT_MAX));
	abilities.push_back(std::make_shared<HealingAbility>(INT_MAX));
	abilities.push_back(std::make_shared<TeleportAbility>(INT_MAX));
	for (const auto& ability : abilities) {
		rejected = false;
		try { ability->upgraded(); } catch (const std::overflow_error&) { rejected = true; }
		check(rejected && ability->level() == INT_MAX, "shared level increase rejects overflow");
	}
}
