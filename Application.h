#pragma once
#include "Campaign.h"
#include "InputSystem.h"
#include "Logger.h"
#include "SaveSystem.h"
#include "Renderer.h"
#include "FileStyle.h"
#include <random>
#include <optional>

class Application {
public:
	void run();
private:
	int ask(const std::string& prompt, int low, int high);
	void start();
	void load();
	void handle(const Command& command);
	void play(const Command& command);
	void display();
	void log(int category, const std::string& text);
	void flush();
	InputSystem input_;
	SaveSystem saves_;
	std::unique_ptr<Campaign> current_;
	Renderer<StandardStyle> standard_;
	std::optional<Renderer<FileStyle>> custom_;
	int mask_ = 0;
	bool split_ = false;
};
