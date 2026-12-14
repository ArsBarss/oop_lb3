#include "EnemyAi.h"

#include <vector>

#include "constants.h"

CellPosition EnemyAi::chooseMove(const Robot& bot,
							   const CellPosition& player_position,
							   const Field& field,
							   const std::set<CellPosition>& blocked) const {
	std::vector<CellPosition> path =
		path_finder_.findPath(bot.position(), player_position, field, blocked);
	if (path.size() < 2) {
		return bot.position();
	}
	path.pop_back();
	return path_finder_.farthestWithinBudget(path, field, bot.speed());
}

CellPosition EnemyAi::bestTeleportCell(const Robot& bot, const CellPosition& goal,
									   const AbilityContext& context) const {
	CellPosition best = bot.position();
	int best_distance = bot.position().manhattanDistanceTo(goal);
	for (int dr = -game::kTeleportRange; dr <= game::kTeleportRange; ++dr) {
		for (int dc = -game::kTeleportRange; dc <= game::kTeleportRange; ++dc) {
			const CellPosition candidate{bot.position().row + dr,
										 bot.position().col + dc};
			const int distance = candidate.manhattanDistanceTo(goal);
			if (distance < best_distance &&
				context.field().isPassable(candidate) &&
				context.robotAt(candidate) == nullptr) {
				best = candidate;
				best_distance = distance;
			}
		}
	}
	return best;
}

AbilityUse EnemyAi::chooseAbility(const Robot& bot,
								  const CellPosition& player_position,
								  const AbilityContext& context) const {
	AbilityUse use;
	for (std::size_t i = 0; i < bot.abilities().size(); ++i) {
		const Ability& ability = bot.abilities().at(i);
		if (bot.energy() < ability.energyCost()) {
			continue;
		}
		if (ability.kind() == AbilityKind::kHeal &&
			bot.health() * 2 <= bot.maxHealth()) {
			use.valid = true;
			use.index = i;
			return use;
		}
		if (ability.kind() == AbilityKind::kTeleport &&
			bot.position().manhattanDistanceTo(player_position) >
				game::kEnemyTeleportMinDistance) {
			const CellPosition target =
				bestTeleportCell(bot, player_position, context);
			if (target != bot.position()) {
				use.valid = true;
				use.index = i;
				use.target = target;
				return use;
			}
		}
	}
	return use;
}
