#pragma once
#include <string>

#include "Item.h"

namespace Core {

	// Public
	struct Room
	{
		std::string Name;
		std::string Description;

		bool CanGoNorth = true;
		bool CanGoSouth = true;
		bool CanGoEast = true;
		bool CanGoWest = true;

		Room* North = nullptr;
		Room* South = nullptr;
		Room* East = nullptr;
		Room* West = nullptr;

		std::vector<Item*> Items;
	};

	inline Room* m_CurrentRoom = nullptr;
	inline std::string m_Context;

	inline void ChangeRoom(Room* newRoom)
	{
		m_CurrentRoom = newRoom;
	}

	inline Room* GetRoom()
	{
		return m_CurrentRoom;
	}

	inline void SetContext(const std::string& context)
	{
		m_Context = context;
	}

	inline std::string& GetContext()
	{
		return m_Context;
	}

}