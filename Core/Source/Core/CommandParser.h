#pragma once
#include <string>
#include <vector>
#include <functional>

namespace Core::Parser {

	// Public
	struct Command
	{
		std::string Format;
		char ArgumentCount;
		std::function<void(std::vector<std::string>)> Callback;

		Command(std::string fmt, char argc, std::function<void(std::vector<std::string>)> cb)
			: Format(std::move(fmt)), ArgumentCount(argc), Callback(std::move(cb)) { }
	};

	// Format = "throw * at *"
	void Bind(const Command& command);
	void Parse(std::string inputString);

	// Private
	inline std::vector<Command> m_Commands;

}