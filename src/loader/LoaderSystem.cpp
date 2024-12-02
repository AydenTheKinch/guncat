#include "LoaderSystem.hpp"

#include <fstream>

#include "common.hpp"

LoaderSystem loader;

const std::string level_data_file = PROJECT_SOURCE_DIR + std::string("data/loads/level_data.txt");
const std::string lore_data_file = PROJECT_SOURCE_DIR + std::string("data/loads/lore_data.txt");
const std::string outfit_data_file = PROJECT_SOURCE_DIR + std::string("data/loads/outfit_data.txt");
const std::string grenade_data_file = PROJECT_SOURCE_DIR + std::string("data/loads/grenade_data.txt");

void LoaderSystem::init_level_save_data()
{
	std::ifstream file(level_data_file);
	if (file.is_open())
	{
		file >> level_data;
		file.close();
	}
	else
	{
		std::ofstream newFile(level_data_file);
		if (newFile.is_open())
		{
			level_data = 0;
			newFile << level_data;
			newFile.close();
		}
	}
}

int LoaderSystem::get_level_save_data()
{
	if(level_data == -1)
	{
		init_level_save_data();
	}

	return level_data;
}

void LoaderSystem::set_level_save_data(int level_index)
{
	std::ofstream file(level_data_file);

	level_data = max(level_data, level_index);
	if (file.is_open())
	{
		file << level_data;
		file.close();
	}
}

void LoaderSystem::reset_level_save_data()
{
	std::ofstream file(level_data_file);
	if (file.is_open())
	{
		file << 0;
		file.close();
		level_data = 0;
	}
}

void LoaderSystem::init_lore_data()
{
	// Read lore data from file of 0s and 1s as a string and convert to bools
	std::ifstream file(lore_data_file);
	if (file.is_open())
	{
		std::string lore_string;
		file >> lore_string;
		file.close();

		for (char c : lore_string)
		{
			lore_data.push_back(c == '1');
		}
	}
	else
	{
		std::ofstream newFile(lore_data_file);
		if (newFile.is_open())
		{
			lore_data = std::vector<bool>(3, false);
			newFile << "000";
			newFile.close();
		}
	}
}

bool LoaderSystem::is_lore_found(size_t lore_index)
{
	if (lore_data.empty())
	{
		init_lore_data();
	}

	return lore_data[lore_index];
}

void LoaderSystem::set_lore_found(size_t lore_index)
{
	if(lore_data.empty())
	{
		init_lore_data();
	}

	lore_data[lore_index] = true;

	std::ofstream file(lore_data_file);
	if (file.is_open())
	{
		for (bool b : lore_data)
		{
			file << (b ? '1' : '0');
		}
		file.close();
	}
}

void LoaderSystem::reset_lore_data()
{
	std::ofstream file(lore_data_file);
	if (file.is_open())
	{
		file << "000";
		file.close();
		lore_data = std::vector<bool>(3, false);
	}
}

void LoaderSystem::init_outfit_data()
{
	// Read outfit data from file of 0s and 1s as a string and convert to bools
	std::ifstream file(outfit_data_file);
	if (file.is_open())
	{
		std::string outfit_string;
		file >> outfit_string;
		file.close();

		for (char c : outfit_string)
		{
			outfit_data.push_back(c == '1');
		}
	}
	else
	{
		std::ofstream newFile(outfit_data_file);
		if (newFile.is_open())
		{
			outfit_data = std::vector<bool>(4, false);
			newFile << "0000";
			newFile.close();
		}
	}
}

bool LoaderSystem::is_outfit_found(size_t outfit_index)
{
	if (outfit_data.empty())
	{
		init_outfit_data();
	}

	return outfit_data[outfit_index];
}

void LoaderSystem::set_outfit_found(size_t outfit_index)
{
	if(outfit_data.empty())
	{
		init_outfit_data();
	}

	outfit_data[outfit_index] = true;

	std::ofstream file(outfit_data_file);
	if (file.is_open())
	{
		for (bool b : outfit_data)
		{
			file << (b ? '1' : '0');
		}
		file.close();
	}
}

void LoaderSystem::reset_outfit_data()
{
	std::ofstream file(outfit_data_file);
	if (file.is_open())
	{
		file << "0000";
		file.close();
		outfit_data = std::vector<bool>(4, false);
	}
}

void LoaderSystem::init_grenade_data()
{
	std::ifstream file(grenade_data_file);
	if (file.is_open())
	{
		file >> grenade_data;
		file.close();
	}
	else
	{
		std::ofstream newFile(grenade_data_file);
		if (newFile.is_open())
		{
			grenade_data = 0;
			newFile << grenade_data;
			newFile.close();
		}
	}
}

bool LoaderSystem::is_grenade_found()
{
	if (grenade_data == -1)
	{
		init_grenade_data();
	}

	return grenade_data == 1;
}

void LoaderSystem::set_grenade_found()
{
	std::ofstream file(grenade_data_file);

	grenade_data = 1;
	if (file.is_open())
	{
		file << grenade_data;
		file.close();
	}
}

void LoaderSystem::reset_grenade_data()
{
	std::ofstream file(grenade_data_file);
	if (file.is_open())
	{
		file << 0;
		file.close();
		grenade_data = 0;
	}
}