#pragma once

#include <algorithm>
#include <optional>

#include "MatchState.h"
#include "Session.h"

template<class Source>
class Game final : public Session {
public:
	Game(Source source, int seed, int difficulty)
		: source_(std::move(source)), rules_(difficulty, 0) {
		RandomGenerator random(seed);
		rules_ = Rules(difficulty, random);
		auto map = source_.next(0, random);
		level_.emplace(seed, map, std::move(random), rules_.enemyBonus());
		beginTurn();
	}

	Game(Source source, MatchState state)
		: source_(std::move(source)), rules_(state.rules),
		  level_(std::move(state.level)), index_(state.index), used_(state.ability_used) {
		if (!source_.hasNext(index_) || finished()) {
			throw std::runtime_error("Saved level is outside the campaign");
		}
	}

	const Level& level() const override { return *level_; }
	const Rules& rules() const override { return rules_; }
	int number() const override { return index_ + 1; }
	bool finished() const override { return level_->isFinished(); }
	bool abilityUsed() const override { return used_; }
	std::vector<Event> drain() override { return level_->drain(); }

	std::vector<AbilityOption> options() const override {
		if (!level_->player().pendingAbilityChoices()) {
			return {};
		}
		auto choices = level_->abilityOptions();
		if (rules_.noUpgrade()) {
			choices.erase(std::remove_if(choices.begin(), choices.end(),
				[](const AbilityOption& option) { return option.is_upgrade; }), choices.end());
		}
		return choices;
	}

	bool execute(const Command& command) override {
		if (finished() || !command.valid()) {
			return false;
		}
		if (level_->player().pendingAbilityChoices()) {
			return choose(command);
		}
		const int previous_rank = level_->player().rank();
		const ActionResult result = act(command);
		if (result == ActionResult::kRejected) {
			return false;
		}
		logRankChange(previous_rank);
		if (result == ActionResult::kEndsTurn) {
			completeTurn();
		}
		updateCampaign(result);
		discardUnavailableChoices();
		return true;
	}

private:
	enum class ActionResult { kRejected, kFree, kEndsTurn };

	void beginTurn() {
		used_ = false;
		if (rules_.status()) {
			level_->randomStatus();
		}
	}

	void completeTurn() {
		if (!finished()) {
			level_->advanceEnemyTurn();
			if (!level_->isDefeat()) {
				level_->endTurn();
			}
		}
	}

	void updateCampaign(ActionResult result) {
		if (level_->isVictory() && !level_->isDefeat() && source_.hasNext(index_ + 1)) {
			auto map = source_.next(index_ + 1, level_->random());
			++index_;
			// Level сохраняет объект игрока и заменяет окружение.
			level_->reset(map, index_ + rules_.enemyBonus(), rules_.keep());
			level_->log("Entering level " + std::to_string(number()));
			beginTurn();
		} else if (result == ActionResult::kEndsTurn && !finished()) {
			beginTurn();
		}
	}

	void logRankChange(int previous_rank) {
		if (previous_rank != level_->player().rank()) {
			level_->log("Rank raised to " + std::to_string(level_->player().rank()));
		}
	}

	void discardUnavailableChoices() {
		while (level_->player().pendingAbilityChoices() && options().empty()) {
			level_->dismissAbilityChoice();
		}
	}

	bool choose(const Command& command) {
		const auto choices = options();
		if (command.action != Action::kChoose || command.number > static_cast<int>(choices.size())) {
			return false;
		}
		const auto kind = choices[command.number - 1].kind;
		const auto all = level_->abilityOptions();
		for (std::size_t i = 0; i < all.size(); ++i) {
			if (all[i].kind == kind) {
				return level_->chooseAbilityOption(i);
			}
		}
		return false;
	}

	bool useAbility(const Command& command) {
		if (used_ && rules_.limit()) {
			level_->log("One ability per turn", false);
			return false;
		}
		const auto& abilities = level_->player().abilities();
		if (command.number <= static_cast<int>(abilities.size()) &&
			abilities.at(command.number - 1).requiresTarget() &&
			command.target == CellPosition{-1, -1}) {
			level_->log("Target coordinates required", false);
			return false;
		}
		const bool success = level_->usePlayerAbility(command.number - 1, command.target);
		used_ = used_ || success;
		return success;
	}

	ActionResult act(const Command& command) {
		auto position = level_->player().position();
		switch (command.action) {
			case Action::kUse:
				return useAbility(command) ? ActionResult::kFree : ActionResult::kRejected;
			case Action::kItem:
				return level_->usePlayerItem(command.number - 1) ?
					ActionResult::kFree : ActionResult::kRejected;
			case Action::kPass:
				level_->log("Player skips turn");
				return ActionResult::kEndsTurn;
			case Action::kUp: --position.row; break;
			case Action::kDown: ++position.row; break;
			case Action::kLeft: --position.col; break;
			case Action::kRight: ++position.col; break;
			case Action::kGo: position = command.target; break;
			default: return ActionResult::kRejected;
		}
		return level_->movePlayer(position) ? ActionResult::kEndsTurn : ActionResult::kRejected;
	}

	Source source_;
	Rules rules_;
	std::optional<Level> level_;
	int index_ = 0;
	bool used_ = false;
};
