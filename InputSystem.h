#pragma once
#include "KeyBindings.h"
#include "Command.h"
#include <iostream>
#include <sstream>
#ifdef __linux__
#include <termios.h>
#include <unistd.h>
#endif

class InputSystem {
public:
	bool configure() { return keys_.load(); }
	std::string help() const { return keys_.help(); }
	std::string line() const {
		std::string result;
		std::getline(std::cin, result);
		return result;
	}
	int number() const {
		std::istringstream input(line());
		int value;
		char tail;
		if (!(input >> value) || (input >> tail)) return -1;
		return value;
	}
	Command read() const {
		std::string text;
#ifdef __linux__
		// Для команд с параметрами режим терминала восстанавливается до чтения строки.
		termios previous{};
		if (tcgetattr(STDIN_FILENO, &previous) == 0) {
			auto raw = previous;
			raw.c_lflag &= ~(ICANON | ECHO);
			raw.c_cc[VMIN] = 1;
			raw.c_cc[VTIME] = 0;
			if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) == 0) {
				int ch = std::cin.get();
				tcsetattr(STDIN_FILENO, TCSANOW, &previous);
				if (ch == EOF || ch == 4) return {Action::kMenu};
				text += static_cast<char>(ch);
				Command selected{keys_.action(text.front())};
				if (selected.needsNumber() || selected.acceptsTarget()) {
					std::cout << text << ' ' << std::flush;
					text += " " + line();
				}
			}
		}
#endif
		if (text.empty()) text = line();
		if (!std::cin && text.empty()) return {Action::kMenu};
		std::istringstream input(text);
		char key;
		if (!(input >> key)) return {};
		Command cmd{keys_.action(key)};
		if (cmd.action == Action::kInvalid) return {};
		if (cmd.needsNumber() && !(input >> cmd.number)) {
			return {};
		}
		input >> std::ws;
		const bool has_target = cmd.action == Action::kGo ||
								(cmd.action == Action::kUse && !input.eof());
		if (has_target && !(input >> cmd.target.row >> cmd.target.col)) {
			return {};
		}
		char tail;
		if (input >> tail || !cmd.valid()) return {};
		return cmd;
	}
private:
	KeyBindings keys_;
};
