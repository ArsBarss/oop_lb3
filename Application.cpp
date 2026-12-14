#include "Application.h"

#include "LevelFile.h"

int Application::ask(const std::string& prompt, int low, int high) {
	while (std::cin) {
		std::cout << prompt << std::flush;
		int answer = input_.number();
		if (answer >= low && answer <= high) return answer;
	}
	return low;
}

void Application::log(int category, const std::string& text) {
	Event event{category,text};
	bool written = split_ ? Logger<true>(mask_).write(event) : Logger<false>(mask_).write(event);
	if (!written) std::cerr << "Cannot write log file\n";
}

void Application::flush() {
	for (const auto& event : current_->drain()) log(event.category,event.message);
}

void Application::start() {
	Record record;
	record.mode = ask("1 fixed, 2 random (5), 3 infinite > ",1,3);
	record.difficulty = ask("0 easy, 1 normal, 2 hard > ",0,2);
	record.seed = std::random_device{}() & 0x7fffffff;
	if (record.mode == 1) {
		std::ifstream file("levels.txt");
		if (!file) throw std::runtime_error("Cannot open levels.txt");
		record.maps = LevelFile{}.read(file);
		file >> std::ws;
		if (!file.eof()) throw std::runtime_error("Extra level data");
	}
	current_ = std::make_unique<Campaign>(std::move(record));
	log(1,"New game mode " + std::to_string(current_->record().mode));
	log(2,"Level 1 " + current_->game().rules().describe());
	flush();
}

void Application::load() {
	log(1,"Loading game.sav");
	// Активную партию заменяем после полной проверки файла.
	auto candidate = saves_.load();
	current_.swap(candidate);
	log(1,"Loaded game.sav");
	std::cout << "Loaded\n";
}

void Application::display() {
	const Session& game = current_->game();
	auto mode = static_cast<RenderMode>(current_->record().view-1);
	std::cout << "Level " << game.number() << " | " << game.rules().describe() << '\n';
	if (custom_) {
		custom_->setMode(mode);
		std::cout << custom_->render(game.level());
	} else {
		standard_.setMode(mode);
		std::cout << standard_.render(game.level());
	}
	if (game.finished()) return;
	// Подсказка строится из действующих назначений клавиш.
	std::cout << input_.help() << '\n';
	int index = 1;
	for (const auto& option : game.options())
		std::cout << index++ << ") " << option.text << '\n';
	if (index > 1) std::cout << "Choose ability first. Save/load/menu available.\n";
	std::cout << "> " << std::flush;
}

void Application::handle(const Command& command) {
	switch (command.action) {
		case Action::kMenu:
			current_.reset();
			log(1, "Return to menu");
			return;
		case Action::kSave:
			log(1, "Saving game.sav");
			saves_.save(*current_);
			log(1, "Saved game.sav");
			std::cout << "Saved\n";
			return;
		case Action::kLoad:
			load();
			return;
		case Action::kInvalid:
			log(8, "Invalid command or arguments");
			std::cout << "Invalid command or arguments\n";
			return;
		default:
			play(command);
			return;
	}
}

void Application::play(const Command& command) {
	const bool success = current_->apply(command);
	flush();
	const std::string detail = std::string(ActionNames{}.name(command.action)) +
		" " + std::to_string(command.number) + " " + std::to_string(command.target.row) +
		" " + std::to_string(command.target.col);
	log(success ? 2 : 8, detail);
	if (!success) {
		std::cout << "Action rejected\n";
	}
	if (!current_->game().finished()) {
		return;
	}

	display();
	const std::string result = current_->game().level().isDefeat() ? "Defeat" : "Victory";
	std::cout << result << '\n';
	log(2, result);
	current_.reset();
	log(1, "Return to menu");
}

void Application::run() {
	mask_ = ask("Log mask 0-15 (sum: 1 program, 2 game, 4 program errors, 8 game errors) > ",0,15);
	split_ = ask("Logs: 0 single, 1 split > ",0,1);
	if (!input_.configure()) {
		std::cerr << "Invalid keys.cfg, using defaults\n";
		log(4,"Invalid keys.cfg");
	}
	if (ask("Style: 0 standard, 1 style.cfg > ",0,1)) {
		try { custom_.emplace(); }
		catch (const std::exception& error) {
			log(4,error.what());
			std::cerr << error.what() << ", using standard style\n";
		}
	}
	while (std::cin) {
		try {
			if (current_) {
				display();
				handle(input_.read());
			} else {
				int choice = ask("0 exit, 1 new game, 2 load > ",0,2);
				if (!choice) break;
				if (choice == 1) start();
				else load();
			}
		} catch (const std::exception& error) {
			log(4,error.what());
			std::cerr << "Error: " << error.what() << '\n';
		}
	}
	log(1,"Exit");
}
