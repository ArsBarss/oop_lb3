#pragma once

#include <string>

#include "Level.h"
#include "RenderMode.h"
#include "Robot.h"
#include "VisibilitySystem.h"

template<class Style>
class Renderer {
public:
	RenderMode mode() const { return mode_; }
	void setMode(RenderMode mode) { mode_ = mode; }

	std::string render(const Level& game) const;

private:
	char cellSymbol(const Level& game, const CellPosition& position,
					const Robot* robot, bool visible) const;
	char symbolForType(Cell::Type type, int difficulty) const;
	std::string renderRobotInfo(const Robot& robot) const;
	std::string renderPlayerPanel(const Robot& player) const;
	std::string renderStatuses(const Robot& robot) const;
	std::string modeTitle() const;

	Style style_;
	RenderMode mode_ = RenderMode::kStandard;
	VisibilitySystem visibility_;
};

#include <sstream>
template<class Style>
char Renderer<Style>::symbolForType(Cell::Type type, int difficulty) const {
	switch (type) {
		case Cell::Type::kWall:
			return '#';
		case Cell::Type::kFactory:
			return 'F';
		case Cell::Type::kEmpty:
			if (difficulty > 1) {
				return static_cast<char>('0' + difficulty);
			}
			return '.';
	}
	return '.';
}

template<class Style>
char Renderer<Style>::cellSymbol(const Level& game, const CellPosition& position,
						  const Robot* robot, bool visible) const {
	const Field& field = game.field();

	if (visible && robot != nullptr && robot->isAlive()) {
		return robot->isEnemy() ? 'E' : 'A';
	}
	if (!visible && !field.isExplored(position)) {
		return '?';
	}
	return symbolForType(field.type(position), field.difficulty(position));
}

template<class Style>
std::string Renderer<Style>::modeTitle() const {
	switch (mode_) {
		case RenderMode::kStandard:
			return "standard";
		case RenderMode::kHighlightEnemies:
			return "enemies";
		case RenderMode::kHighlightImpassable:
			return "impassable";
		case RenderMode::kHighlightStatusCells:
			return "status cells";
	}
	return "";
}

template<class Style>
std::string Renderer<Style>::renderStatuses(const Robot& robot) const {
	return robot.statuses().describe();
}

template<class Style>
std::string Renderer<Style>::renderRobotInfo(const Robot& robot) const {
	std::stringstream stream;
	stream << '[' << robot.name() << "] rank " << robot.rank() << " HP: " << robot.health() << '/'
		   << robot.maxHealth() << " | POS: (" << robot.position().row << ", "
		   << robot.position().col << ") | STATUSES: " << renderStatuses(robot)
		   << " | ABILITY:";
	for (std::size_t i = 0; i < robot.abilities().size(); ++i) {
		stream << ' ' << robot.abilities().at(i).name();
	}
	stream << '\n';
	return stream.str();
}

template<class Style>
std::string Renderer<Style>::renderPlayerPanel(const Robot& player) const {
	std::stringstream stream;
	stream << "HP: " << player.health() << '/' << player.maxHealth()
		   << " | DMG: " << player.attack()
		   << " | MP: " << player.energy() << '/' << player.maxEnergy()
		   << " | SPD: " << player.speed()
		   << " | XP: " << player.experience() << "/" << player.requiredExperience()
		   << " | LVL: " << player.rank() << " | ID: 1\n";
	stream << "STATUSES: " << renderStatuses(player) << '\n';

	stream << "ABILITIES:";
	for (std::size_t i = 0; i < player.abilities().size(); ++i) {
		const Ability& ability = player.abilities().at(i);
		stream << " [" << i + 1 << "] " << ability.name() << " ("
			   << ability.energyCost() << " MP"
			   << (ability.requiresTarget() ? ", target" : "") << ')';
	}
	stream << '\n';

	stream << "ITEMS:";
	for (std::size_t i = 0; i < player.inventory().size(); ++i) {
		stream << " [" << i + 1 << "] " << player.inventory().at(i).name();
	}
	stream << '\n';
	return stream.str();
}

template<class Style>
std::string Renderer<Style>::render(const Level& game) const {
	std::stringstream stream;

	const Robot& player = game.player();
	const std::vector<Robot>& enemies = game.enemies();
	const Field& field = game.field();

	stream << "=== TURN " << game.turn() << " | SEED: " << game.seed()
		   << " | VIEW: " << modeTitle() << " ===\n";
	stream << "ALLIES ALIVE: " << game.allyCount()
		   << " | ENEMIES ALIVE: " << enemies.size() << '\n';

	for (int row = 0; row < field.height(); ++row) {
		for (int col = 0; col < field.width(); ++col) {
			const CellPosition position{row, col};
			const bool visible = visibility_.isVisible(
				player.position(), position, player.vision(), field);

			const Robot* robot_here = nullptr;
			if (player.position() == position) {
				robot_here = &player;
			} else {
				for (const Robot& enemy : enemies) {
					if (enemy.position() == position) {
						robot_here = &enemy;
						break;
					}
				}
			}
			const char symbol = cellSymbol(game, position, robot_here, visible);
			bool effect = symbol != '?' && field.hasStatuses(position);
			stream << style_.paint(static_cast<int>(mode_)+1,symbol,effect) << ' ';
		}
		stream << '\n';
	}

	stream << renderPlayerPanel(player);

	for (const Robot& enemy : enemies) {
		if (visibility_.isVisible(player.position(), enemy.position(),
								  player.vision(), field)) {
			stream << renderRobotInfo(enemy);
		}
	}

	for (const std::string& entry : game.combatLog().entries()) {
		stream << entry << '\n';
	}

	return stream.str();
}
