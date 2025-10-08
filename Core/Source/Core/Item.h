#pragma once
#include <string>
#include <vector>

namespace Core {

	struct Item
	{
		std::string ID;
		std::string DisplayName;
		std::string Description;
		std::vector<std::string> Aliases;
	};

	std::string ParseItemName(const Item& item, const std::string& input);

	inline std::vector<Item*> m_Inventory;

	void AddToInventory(Item* item);

	void RemoveFromInventory(const std::string& itemID);

	std::vector<Item*> GetInventory();

}