#pragma once
#include <vector>
#include <string>
#include <filesystem>
#include <fstream>
#include <sstream>

#define SAVE_FILE_EXTENSION ".sav"

std::vector<std::string> LoadFile(std::filesystem::path filePath);
void SaveFile(std::filesystem::path filePath, const std::vector<std::string>& content);

namespace Core {

	// Public
	void SaveGame(const std::string& name);
	
	void LoadGame(const std::string& name);

	std::vector<std::string>& GetCommandsToReplay();

	void RegisterCommand(std::string commands);

	// Private
	inline std::vector<std::string> m_Commands;

}