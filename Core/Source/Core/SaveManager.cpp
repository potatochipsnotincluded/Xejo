#include "SaveManager.h"

namespace Core {

	void SaveGame(const std::string& name)
	{
		SaveFile(name + SAVE_FILE_EXTENSION, m_Commands);
	}

	void LoadGame(const std::string& name)
	{
		m_Commands = LoadFile(name + SAVE_FILE_EXTENSION);
	}

	std::vector<std::string>& GetCommandsToReplay()
	{
		return m_Commands;
	}

	void RegisterCommand(std::string command)
	{
		m_Commands.push_back(command);
	}

}

std::vector<std::string> LoadFile(std::filesystem::path filePath)
{
    std::ifstream file = std::ifstream(filePath);

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line))
    {
        lines.push_back(line);
    }

    return lines;
}

void SaveFile(std::filesystem::path filePath, const std::vector<std::string>& content)
{
    std::ofstream file = std::ofstream(filePath);

    for (const auto& line : content)
    {
        file << line << '\n';
    }
}