#include "Item.h"

namespace Core {

	std::string Core::ParseItemName(const Item& item, const std::string& input)
	{
		std::string result = "";

		for (std::string alias : item.Aliases)
		{
			if (alias == input)
			{
				result = item.ID;
			}
		}

		return result;
	}

	void AddToInventory(Item* item)
	{
		m_Inventory.push_back(item);
	}

	void RemoveFromInventory(const std::string& itemID)
	{
		for (auto it = m_Inventory.begin(); it != m_Inventory.end(); ++it)
		{
			if ((*it)->ID == itemID)
			{
				m_Inventory.erase(it);
				break;
			}
		}
	}

	std::vector<Item*> GetInventory()
	{
		return m_Inventory;
	}
}
