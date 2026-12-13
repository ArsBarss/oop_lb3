#pragma once
#include <string>
class StandardStyle {
public:
	std::string paint(int mode, char symbol, bool effect) const {
		if (mode == 2 && symbol == 'E') return color(symbol,31);
		if (mode == 3 && (symbol == '#' || symbol == 'F')) return color(symbol,33);
		if (mode == 4 && effect) return color(symbol,35);
		return std::string(1,symbol);
	}
protected:
	std::string color(char symbol, int code) const {
		if (!code) return std::string(1,symbol);
		return "\033[1;" + std::to_string(code) + "m" + symbol + "\033[0m";
	}
};
