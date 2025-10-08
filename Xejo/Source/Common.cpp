#include "Common.h"
#include <print>

void Look(std::vector<std::string> arguments)
{
	std::print("{}\n", Core::GetRoom()->Description);
	if (!Core::GetRoom()->Items.empty())
	{
		std::print("You see here:\n");
		for (Core::Item* item : Core::GetRoom()->Items)
		{
			std::print(" - a {}\n", item->DisplayName);
		}
	}
}

void GoDirection(const std::string& direction)
{
	if (direction == "north")
	{
		if (!Core::GetRoom()->CanGoNorth)
		{
			std::print("You can't go north from here.\n");
			return;
		}

		Core::ChangeRoom(Core::GetRoom()->North);
	}
	else if (direction == "south")
	{
		if (!Core::GetRoom()->CanGoSouth)
		{
			std::print("You can't go south from here.\n");
			return;
		}

		Core::ChangeRoom(Core::GetRoom()->South);
	}
	else if (direction == "east")
	{
		if (!Core::GetRoom()->CanGoEast)
		{
			std::print("You can't go east from here.\n");
			return;
		}

		Core::ChangeRoom(Core::GetRoom()->East);
	}
	else if (direction == "west")
	{
		if (!Core::GetRoom()->CanGoWest)
		{
			std::print("You can't go west from here.\n");
			return;
		}

		Core::ChangeRoom(Core::GetRoom()->West);
	}
	else
	{
		std::print("That's not a direction. Try North, East, South, or West, and maybe it will work!\n");
		return;
	}

	std::print("You go {}.\n\n", direction);

	std::print("{}\n", Core::GetRoom()->Name);
	Look({});
}

void North(std::vector<std::string> arguments)
{
	GoDirection("north");
}
void South(std::vector<std::string> arguments)
{
	GoDirection("south");
}

void East(std::vector<std::string> arguments)
{
	GoDirection("east");
}

void West(std::vector<std::string> arguments)
{
	GoDirection("west");
}

void Go(std::vector<std::string> arguments)
{
	GoDirection(arguments[0]);
}

void TakeObject(std::vector<std::string> arguments)
{
	Core::Item* item = nullptr;

	for (size_t i = 0; i < Core::GetRoom()->Items.size(); ++i)
	{
		Core::Item* roomItem = Core::GetRoom()->Items[i];
		if (Core::ParseItemName(*roomItem, arguments[0]) == roomItem->ID)
		{
			item = roomItem;
			Core::GetRoom()->Items.erase(Core::GetRoom()->Items.begin() + i);
			break;
		}
	}

	if (item == nullptr)
	{
		std::print("There's no {} here. Whaddya want me to do, pull it out of my armpit?\n", arguments[0]);
		return;
	}
	else
	{
		Core::AddToInventory(item);
		std::print("You take the {}!\n", item->DisplayName);
	}
}

void PrintInventory(std::vector<std::string> arguments)
{
	if (Core::GetInventory().empty())
	{
		std::print("You aren't carying anything. What did you expect to find, a treasure?\n");
		return;
	}

	std::print("You're carrying:\n");
	for (Core::Item* item : Core::GetInventory())
	{
		std::print(" - a {}\n", item->DisplayName);
	}
}

void DropObject(std::vector<std::string> arguments)
{
	Core::Item* item = nullptr;
	for (Core::Item* invItem : Core::GetInventory())
	{
		if (Core::ParseItemName(*invItem, arguments[0]) == invItem->ID)
		{
			item = invItem;
			break;
		}
	}

	if (item == nullptr)
	{
		std::print("You don't have a {}. Don't you know that you can't drop something you don't have? Do you need to go back to kindergarten?\n", arguments[0]);
		return;
	}
	else
	{
		Core::RemoveFromInventory(item->ID);
		Core::GetRoom()->Items.push_back(item);
		std::print("You drop the {}!\n", item->DisplayName);
	}
}

void LookAt(std::vector<std::string> arguments)
{
	Core::Item* item = nullptr;
	for (Core::Item* roomItem : Core::GetRoom()->Items)
	{
		if (Core::ParseItemName(*roomItem, arguments[0]) == roomItem->ID)
		{
			item = roomItem;
			break;
		}
	}
	if (item == nullptr)
	{
		for (Core::Item* invItem : Core::GetInventory())
		{
			if (Core::ParseItemName(*invItem, arguments[0]) == invItem->ID)
			{
				item = invItem;
				break;
			}
		}
	}
	if (item == nullptr)
	{
		std::print("You don't see a {} here. Maybe you should try looking at something that actually exists?\n", arguments[0]);
		return;
	}
	else
	{
		std::print("{}\n", item->Description);
	}
}

void Save(std::vector<std::string> arguments)
{
	if (arguments.empty())
	{
		std::print("You need to provide a name to save the game as. Try 'save mygame' or something.\n");
		return;
	}
	Core::SaveGame(arguments[0]);
	std::print("Game saved as '{}'. Don't lose it this time!\n", arguments[0]);
}

void Load(std::vector<std::string> arguments)
{
	if (arguments.empty())
	{
		std::print("You need to provide a name to load the game from. Try 'load mygame' or something.\n");
		return;
	}
	Core::LoadGame(arguments[0]);
	std::print("Game loaded from '{}'. Hope you didn't forget what you were doing!\n", arguments[0]);
}
