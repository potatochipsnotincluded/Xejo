#include "TextAdventureApplication.h"

void TextAdventureApplication::Init()
{
	std::print("Welcome to the Eyrie Underground. Years ago, the surface was evacuated to escape poisionous gases. Now, we live underground. How original. You are a pathetic main character living like a normal human. For now. Your house was accidentally mistaken for an alien storehouse...\n");
	std::print("\n");

	m_Screwdriver = {
		.ID = "SCREWDRIVER",
		.DisplayName = "screwdriver",
		.Description = "A brown flat-tipped screwdriver.",
		.Aliases = { "screwdriver", "a screwdriver", "the screwdriver" }
	};

	m_Bedroom = {
		.Name = "BEDROOM",
		.Description = "You are in a small, pathetic bedroom. There is a bed with no sheets and an empty wardrobe. Why do you have a wardrobe if it's empty? You're crazy. To the north there is an exit going outside. Angry activists protest outside, signs saying 'NO MORE HIDING ALIENS!' They don't look like they'd believe that you don't know what they're talking about. Your kitchen is to the south.\n ",
		.CanGoNorth = true,
		.CanGoSouth = false,
		.CanGoEast = false,
		.CanGoWest = false,
		.North = &m_Outside,
		.South = nullptr,
		.East = nullptr,
		.West = nullptr,
		.Items = { &m_Screwdriver }
	};


	m_Outside = {
		.Name = "OUTSIDE",
		.Description = "This is part of the Eyrie Underground's main highway. Activists begin to surround you, and carry you away.",
		.CanGoNorth = false,
		.CanGoSouth = false,
		.CanGoEast = false,
		.CanGoWest = false,
		.North = nullptr,
		.South = &m_Bedroom,
		.East = nullptr,
		.West = nullptr,
		.Items = { }
	};

	Core::ChangeRoom(&m_Bedroom);

	std::print("{}\n", Core::GetRoom()->Name);
	Look({});
}

void TextAdventureApplication::BindCommands()
{
	Core::Parser::Bind({ "north", 0, North });
	Core::Parser::Bind({ "south", 0, South });
	Core::Parser::Bind({ "east", 0, East });
	Core::Parser::Bind({ "west", 0, West });
	Core::Parser::Bind({ "go *", 1, Go });
	Core::Parser::Bind({ "inventory", 0, PrintInventory });
	Core::Parser::Bind({ "take *", 1, TakeObject });
	Core::Parser::Bind({ "grab *", 1, TakeObject });
	Core::Parser::Bind({ "drop *", 1, DropObject });
	Core::Parser::Bind({ "look", 0, Look });
	Core::Parser::Bind({ "look at *", 1, LookAt });
	Core::Parser::Bind({ "inspect *", 1, LookAt });
	Core::Parser::Bind({ "hit * with *", 2, Hit });
	Core::Parser::Bind({ "attack * with *", 2, Hit });
	Core::Parser::Bind({ "load *", 1, Load });
	Core::Parser::Bind({ "save *", 1, Save });
}

void TextAdventureApplication::OnUpdate(uint32_t time)
{
	if (Core::GetRoom()->Name == "OUTSIDE")
	{
		std::print("They drag you to a nearby van and throw you in. You hear them shouting 'We got one! We got one!' as they drive off. You are never seen again.\n");
		std::print("GAME OVER.\n");
		std::exit(0);
	}
}

void Hit(std::vector<std::string> arguments)
{
	std::print("Violence is not the answer. The poor {} is so helpless! And hitting it with a {}? That's just inhumane.\n", arguments[0], arguments[1]);
}
