#pragma once
#include <iostream>
#include <print>
#include <vector>
#include <string>

#include "Core/Core.h"
#include "Common.h"

void Hit(std::vector<std::string> arguments);

class TextAdventureApplication : public Core::Application
{
public:
	~TextAdventureApplication() override = default;
	void Init() override;
	void BindCommands() override;
	void OnUpdate(uint32_t time) override;
private:
	Core::Room m_Bedroom;
	Core::Room m_Outside;
	Core::Item m_Screwdriver;
};