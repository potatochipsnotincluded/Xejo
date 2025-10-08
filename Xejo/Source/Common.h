#pragma once
#include "Core/Core.h"

void Look(std::vector<std::string> arguments);
void North(std::vector<std::string> arguments);
void South(std::vector<std::string> arguments);
void East(std::vector<std::string> arguments);
void West(std::vector<std::string> arguments);
void Go(std::vector<std::string> arguments);
void TakeObject(std::vector<std::string> arguments);
void PrintInventory(std::vector<std::string> arguments);
void DropObject(std::vector<std::string> arguments);
void LookAt(std::vector<std::string> arguments);

void Save(std::vector<std::string> arguments);
void Load(std::vector<std::string> arguments);