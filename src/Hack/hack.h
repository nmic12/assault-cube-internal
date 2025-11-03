#pragma once
#include "../globals.h"

class Hack
{
	int* game_mode = { 0 };
	float* view_matrix = { 0 };

public:
	void Run();

	Hack();
	~Hack();

	uintptr_t client = { 0 };

	Ent* local_player = { 0 };

	EntList* ent_list = { 0 };
	int* qPlayers = { 0 };

	bool bEsp = { true };

	Esp* esp = { 0 };
};

