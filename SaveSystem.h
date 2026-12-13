#pragma once

#include <cstdint>
#include <iosfwd>
#include <memory>

#include "Record.h"

class Campaign;

class SaveSystem {
public:
	void save(const Campaign& campaign) const;
	std::unique_ptr<Campaign> load() const;

private:
	Record readRecord(std::istream& input) const;
	std::unique_ptr<Campaign> loadLegacy(std::istream& input, Record record) const;
	void expectEnd(std::istream& input) const;
	std::uint64_t checksum(const std::string& data) const;
};
