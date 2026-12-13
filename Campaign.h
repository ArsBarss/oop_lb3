#pragma once

#include <optional>

#include "FileLevels.h"
#include "Game.h"
#include "RandomLevels.h"
#include "Record.h"

class Campaign {
public:
	explicit Campaign(Record record, std::optional<MatchState> state = std::nullopt)
		: record_(std::move(record)) {
		switch (record_.mode) {
			case 1: game_ = makeGame(FileLevels(record_.maps), std::move(state)); break;
			case 2: game_ = makeGame(RandomLevels<5>{}, std::move(state)); break;
			case 3: game_ = makeGame(InfiniteLevels{}, std::move(state)); break;
			default: throw std::runtime_error("Invalid campaign mode");
		}
	}

	const Record& record() const { return record_; }
	const Session& game() const { return *game_; }
	std::vector<Event> drain() { return game_->drain(); }

	bool apply(const Command& command) {
		if (!command.valid()) {
			return false;
		}
		if (command.action == Action::kView) {
			record_.view = command.number;
			return true;
		}
		return game_->execute(command);
	}

private:
	template<class Source>
	std::unique_ptr<Session> makeGame(Source source, std::optional<MatchState> state) const {
		if (state) {
			return std::make_unique<Game<Source>>(std::move(source), std::move(*state));
		}
		return std::make_unique<Game<Source>>(std::move(source), record_.seed, record_.difficulty);
	}

	Record record_;
	std::unique_ptr<Session> game_;
};
