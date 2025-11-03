#pragma once
#include "../../globals.h"
#include "../../Math/geom.h"

class Esp
{
	EntList* ent_list = { 0 };
	int* qPlayers = { 0 };
	float* view_matrix = { 0 };
	int* game_mode = { 0 };

	bool valid_ent(Ent*& ent);
	void DrawBox(Vector2& entHeadPosScreen, Vector2& entPosScreen, float height, ImU32 color);

	void DrawCenterText(Vector2& entNamePosScreen, Ent*& ent);
	void DrawHealthBar(Vector2& entHealthBarScreen, Ent*& ent, float height);
	void DrawFov();
public:

	Esp(EntList* ents, int* qPlayers, float* viewMatrix);
	void Draw();

	Ent* getNearestEnt();
	Ent* getNearestEntityAngle();

	void aimbot();
};

