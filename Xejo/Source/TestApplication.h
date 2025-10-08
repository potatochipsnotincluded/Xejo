#pragma once
#include <iostream>
#include <print>
#include <vector>
#include <string>

#include "Core/Core.h"
#include "Common.h"

class TestApplication : public Core::Application
{
public:
	~TestApplication() override = default;
	void Init() override;
	void BindCommands() override;
	void OnUpdate(uint32_t time) override;
private:
	Core::Room m_Bedroom;
	Core::Room m_Outside;
	Core::Item m_Leaf;
};