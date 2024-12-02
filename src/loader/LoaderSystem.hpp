#pragma once
#include <vector>

class LoaderSystem {
	void init_level_save_data();

	void init_lore_data();

	void init_outfit_data();

	void init_grenade_data();

	int level_data = -1;

	std::vector<bool> lore_data;

	std::vector<bool> outfit_data;

	char grenade_data = -1;

public:
	int get_level_save_data();

	void set_level_save_data(int level_index);

	void reset_level_save_data();

	bool is_lore_found(size_t lore_index);

	void set_lore_found(size_t lore_index);

	void reset_lore_data();

	bool is_outfit_found(size_t outfit_index);

	void set_outfit_found(size_t outfit_index);

	void reset_outfit_data();

	bool is_grenade_found();

	void set_grenade_found();

	void reset_grenade_data();
};

extern LoaderSystem loader;


