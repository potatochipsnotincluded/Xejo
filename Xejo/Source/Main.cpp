#include <iostream>
#include <print>

#include "Core/Core.h"
#include "TextAdventureApplication.h"
#include "TestApplication.h"

#include "WinSpecific.h"

int main()
{
	SET_FONT(L"Terminal");
	std::print("\033[37;44m\033[2J\033[H"); // Windows finally implemented this.
	
	// If your text adventure game is split into Acts, each act can be it's own Application and you may switch between them.
	// The inventory carries over across acts unless specifically cleared. Each act can have it's own rooms, items, and bindings.
	// For this demo, we will just use one application.

	Core::Application* currentApplication = nullptr;
	currentApplication = new TextAdventureApplication();
	//currentApplication = new TestApplication();

	uint32_t time = 0;

	std::string name;

	std::print("Safe file (or none): \n");
	std::getline(std::cin, name);

	currentApplication->BindCommands();
	currentApplication->Init();

	if (name != "none" && !name.empty())
	{
		Core::LoadGame(name);
		for (const auto& cmd : Core::GetCommandsToReplay())
		{
			Core::Parser::Parse(cmd);
			currentApplication->OnUpdate(time);
			time++;
		}
		std::print("\033[2J\033[H");
		Look({});
	}

	bool isRunning = true;
	std::string line;

	while (isRunning)
	{
		time++;

		std::print("> ");
		std::getline(std::cin, line);

		if (line == "quit" || line == "exit")
		{
			isRunning = false;
		}
		else
		{
			Core::RegisterCommand(line);
			Core::Parser::Parse(line);
		}

		currentApplication->OnUpdate(time);
	}

	delete currentApplication;
}