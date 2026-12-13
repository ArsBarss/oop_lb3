#pragma once
#include "Event.h"
#include <fstream>
#include <stdexcept>
template<bool Split>
class Logger {
public:
	explicit Logger(int mask) : mask_(mask) {}
	bool write(const Event& event) const {
		if (!(mask_ & event.category)) return true;
		const char* path = "events.log";
		if constexpr (Split) path = event.category >= 4 ? "errors.log" : "info.log";
		std::ofstream out(path,std::ios::app);
		out << '[' << event.category << "] " << event.message << '\n';
		out.close();
		return bool(out);
	}
private:
	int mask_;
};
