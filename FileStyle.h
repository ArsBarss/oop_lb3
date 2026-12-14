#pragma once
#include "StandardStyle.h"
#include <fstream>
#include <map>
#include <stdexcept>
class FileStyle : public StandardStyle {
public:
	FileStyle() {
		std::ifstream input("style.cfg");
		int mode, code;
		char key, symbol;
		for (int i = 0; i < 40; ++i) {
			if (!(input >> mode >> key >> symbol >> code) || mode < 1 || mode > 4 ||
				std::string("AE#F.?234*").find(key) == std::string::npos ||
				symbol < 33 || symbol > 126 || (code && (code < 30 || code > 37)) ||
				!styles_.emplace(std::make_pair(mode,key),color(symbol,code)).second)
				throw std::runtime_error("Invalid style.cfg");
		}
		input >> std::ws;
		if (!input.eof()) throw std::runtime_error("Extra style data");
	}
	std::string paint(int mode, char symbol, bool effect) const {
		if (effect && mode == 4 && symbol != 'A' && symbol != 'E') symbol = '*';
		return styles_.at({mode,symbol});
	}
private:
	std::map<std::pair<int,char>,std::string> styles_;
};
