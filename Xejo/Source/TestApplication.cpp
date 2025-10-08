#include "TestApplication.h"

void TestApplication::Init()
{
	m_Bedroom = {
		.Name = "BEDROOM",
		.Description = "You are in a small bedroom. There is a bed with no sheets and an empty wardrobe. To the north there is an exit going outside.",
		.CanGoNorth = true,
		.CanGoSouth = false,
		.CanGoEast = false,
		.CanGoWest = false,
		.North = &m_Outside,
		.South = nullptr,
		.East = nullptr,
		.West = nullptr,
		.Items = { }
	};

	m_Leaf = {
		.ID = "LEAF",
		.DisplayName = "leaf",
		.Description = "A singular green leaf, freshly fallen from a tree.",
		.Aliases = { "leaf", "a leaf", "the leaf" }
	};
	m_Outside = {
		.Name = "OUTSIDE",
		.Description = "This is your front porch. Here, you can enter your house to the south. Your fence blocks you in any other direction.",
		.CanGoNorth = false,
		.CanGoSouth = true,
		.CanGoEast = false,
		.CanGoWest = false,
		.North = nullptr,
		.South = &m_Bedroom,
		.East = nullptr,
		.West = nullptr,
		.Items = { &m_Leaf }
	};

	Core::ChangeRoom(&m_Bedroom);

	std::print("{}\n", Core::GetRoom()->Name);
	Look({});
}

void TestApplication::BindCommands()
{
	Core::Parser::Bind({ "north", 0, North });
	Core::Parser::Bind({ "south", 0, South });
	Core::Parser::Bind({ "east", 0, East });
	Core::Parser::Bind({ "west", 0, West });
	Core::Parser::Bind({ "go *", 1, Go });
	Core::Parser::Bind({ "inventory", 0, PrintInventory });
	Core::Parser::Bind({ "take *", 1, TakeObject });
	Core::Parser::Bind({ "drop *", 1, DropObject });
	Core::Parser::Bind({ "look", 0, Look });
	Core::Parser::Bind({ "look at *", 1, LookAt });
}

void TestApplication::OnUpdate(uint32_t time)
{

}
