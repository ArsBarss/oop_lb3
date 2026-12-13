#include "SaveSystem.h"

#include <filesystem>
#include <fstream>
#include <locale>
#include <sstream>

#include "ActionNames.h"
#include "Campaign.h"
#include "LevelFile.h"
#include "SnapshotCodec.h"

void SaveSystem::save(const Campaign& campaign) const {
	const Record& data = campaign.record();
	std::ostringstream body;
	body.imbue(std::locale::classic());
	body << data.mode << ' ' << data.difficulty << ' ' << data.seed << ' ' << data.view << '\n';
	if (data.mode == 1) {
		body << data.maps.size() << '\n';
		for (const auto& map : data.maps) {
			for (const auto& row : map.rows) {
				body << row << '\n';
			}
		}
	}
	SnapshotCodec{}.write(body, campaign.game());
	const auto payload = body.str();
	std::ofstream out("game.tmp", std::ios::binary);
	out << "ROBOT3-V2 " << checksum(payload) << '\n' << payload;
	out.close();
	if (!out) {
		throw std::runtime_error("Cannot write game.tmp");
	}
	std::filesystem::rename("game.tmp", "game.sav");
}

std::unique_ptr<Campaign> SaveSystem::load() const {
	std::ifstream file("game.sav", std::ios::binary | std::ios::ate);
	if (!file) {
		throw std::runtime_error("Cannot open game.sav");
	}
	const auto size = file.tellg();
	if (size <= 0 || size > 16 * 1024 * 1024) {
		throw std::runtime_error("Invalid save size");
	}
	file.seekg(0);
	std::string contents(static_cast<std::size_t>(size), '\0');
	if (!file.read(contents.data(), size)) {
		throw std::runtime_error("Cannot read game.sav");
	}
	const auto split = contents.find('\n');
	if (split == std::string::npos) {
		throw std::runtime_error("Version or checksum mismatch");
	}
	const auto payload = contents.substr(split + 1);
	const auto check = std::to_string(checksum(payload));
	const auto header = contents.substr(0, split);
	const bool legacy = header == "ROBOT3-V1 " + check;
	if (!legacy && header != "ROBOT3-V2 " + check) {
		throw std::runtime_error("Version or checksum mismatch");
	}

	std::istringstream input(payload);
	input.imbue(std::locale::classic());
	auto record = readRecord(input);
	if (legacy) {
		return loadLegacy(input, std::move(record));
	}
	auto state = SnapshotCodec{}.read(input, record.seed, record.difficulty);
	expectEnd(input);
	return std::make_unique<Campaign>(std::move(record), std::move(state));
}

Record SaveSystem::readRecord(std::istream& input) const {
	Record data;
	if (!(input >> data.mode >> data.difficulty >> data.seed >> data.view) ||
		data.mode < 1 || data.mode > 3 || data.difficulty < 0 || data.difficulty > 2 ||
		data.view < 1 || data.view > 4 || data.seed < 0) {
		throw std::runtime_error("Invalid settings");
	}
	if (data.mode == 1) {
		data.maps = LevelFile{}.read(input);
	}
	return data;
}

// Старые сохранения воспроизводятся один раз. Следующая запись создаёт снимок.
std::unique_ptr<Campaign> SaveSystem::loadLegacy(std::istream& input, Record record) const {
	int count;
	if (!(input >> count) || count < 0 || count > 1000000) {
		throw std::runtime_error("Invalid legacy history size");
	}
	auto candidate = std::make_unique<Campaign>(std::move(record));
	const ActionNames names;
	for (int i = 0; i < count; ++i) {
		std::string name;
		Command command;
		bool expected;
		if (!(input >> name >> command.number >> command.target.row >> command.target.col >> expected)) {
			throw std::runtime_error("Invalid legacy command");
		}
		command.action = names.parse(name);
		if (!command.valid() || command.action == Action::kView || command.action == Action::kMenu ||
			command.action == Action::kSave || command.action == Action::kLoad) {
			throw std::runtime_error("Invalid legacy command");
		}
		const bool success = candidate->apply(command);
		candidate->drain();
		if (success != expected || candidate->game().finished()) {
			throw std::runtime_error("Invalid legacy replay result");
		}
	}
	expectEnd(input);
	return candidate;
}

void SaveSystem::expectEnd(std::istream& input) const {
	input >> std::ws;
	if (!input.eof()) {
		throw std::runtime_error("Extra save data");
	}
}

std::uint64_t SaveSystem::checksum(const std::string& data) const {
	std::uint64_t hash = 14695981039346656037ULL;
	for (unsigned char byte : data) {
		hash = (hash ^ byte) * 1099511628211ULL;
	}
	return hash;
}
