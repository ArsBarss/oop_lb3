#pragma once
#include "ActionNames.h"
#include <map>
#include <fstream>
#include <set>
class KeyBindings {
public:
	bool load() {
		std::ifstream file("keys.cfg");
		std::map<char, Action> candidate;
		std::set<Action> missing;
		for (const auto& entry : keys_) missing.insert(entry.second);
		std::string line;
		while (std::getline(file,line)) {
			if (!line.empty() && line.back() == '\r') line.pop_back();
			auto pos = line.find('=');
			if (pos == std::string::npos || pos + 2 != line.size() ||
				line.back() < 33 || line.back() > 126 ||
				!missing.erase(names_.parse(line.substr(0, pos))) ||
				!candidate.emplace(line.back(), names_.parse(line.substr(0, pos))).second) return false;
		}
		if (!missing.empty() || !file.eof()) return false;
		keys_.swap(candidate);
		return true;
	}
	Action action(char key) const {
		auto it = keys_.find(key);
		return it == keys_.end() ? Action::kInvalid : it->second;
	}
	std::string help() const {
		std::string result;
		for (const auto& entry : keys_) {
			const Action action = entry.second;
			result += entry.first + std::string("=") + std::string(names_.name(action));
			switch (action) {
				case Action::kUse: result += " N [ROW COL]"; break;
				case Action::kGo: result += " ROW COL"; break;
				case Action::kItem:
				case Action::kChoose: result += " N"; break;
				case Action::kView: result += " 1-4"; break;
				default: break;
			}
			result += ' ';
		}
		return result;
	}
private:
	ActionNames names_;
	std::map<char, Action> keys_{{'w',Action::kUp},{'s',Action::kDown},{'a',Action::kLeft},{'d',Action::kRight},
		{'p',Action::kPass},{'g',Action::kGo},{'u',Action::kUse},{'i',Action::kItem},{'v',Action::kView},
		{'k',Action::kSave},{'l',Action::kLoad},{'q',Action::kMenu},{'c',Action::kChoose}};
};
