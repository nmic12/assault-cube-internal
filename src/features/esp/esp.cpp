#include "../../globals.h"

#include <string>

const Vec3 centerScreenPos = Vec3(1920 / 2, 1080 / 2, 0);


Esp::Esp(EntList* ents, int* qPlayers, float* viewMatrix)
{
	this->ent_list = ents;
	this->qPlayers = qPlayers;
	this->view_matrix = viewMatrix;
}

void Esp::DrawBox(Vector2& entHeadPosScreen, Vector2& entPosScreen, float height, ImU32 color) 
{
	float width = height / 4;

	ImVec2 tl, tr;
	ImVec2 bl, br;

	tl.y = tr.y = entHeadPosScreen.y;
	tl.x = tr.x = entHeadPosScreen.x;

	tl.x = entHeadPosScreen.x - width;
	tr.x = entHeadPosScreen.x + width;

	bl.y = br.y = entPosScreen.y;
	bl.x = br.x = entPosScreen.x;

	bl.x = entPosScreen.x - width;
	br.x = entPosScreen.x + width;

	ImGui::GetBackgroundDrawList()->AddQuad(tl, tr, br, bl, color, 2.f);
}

void Esp::DrawCenterText(Vector2& entNamePosScreen, Ent*& ent)
{
	float textWidth = ImGui::CalcTextSize(ent->name).x;
	ImGui::GetBackgroundDrawList()->AddText(ImVec2(entNamePosScreen.x - textWidth / 2, entNamePosScreen.y), IM_COL32(255, 255, 255, 255), ent->name);
}

void Esp::DrawHealthBar(Vector2& entHealthBarScreen, Ent*& ent, float height)
{
	float scaleHeight = height * ((float)ent->health / 100.f);
	ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(entHealthBarScreen.x - (height / 3) - 2, entHealthBarScreen.y), ImVec2(entHealthBarScreen.x - (height / 3) - 2, entHealthBarScreen.y - scaleHeight), IM_COL32(0, 255, 0, 255), 5.f);
}

void Esp::DrawFov()
{
	ImGui::GetBackgroundDrawList()->AddCircle(ImVec2(1920 / 2, 1080 / 2), ac::fAimbotFov, IM_COL32(255, 0, 0, 255), 100, 1.0f);
}

bool Esp::valid_ent(Ent*& ent)
{
	if (!ent)
		return false;
	if (ent->isDead)
		return false;
	if (ent->health <= 0)
		return false;


	return true;
}

void normalizeAngle(Vec3& angle)
{
	if (angle.x > 360.f)
		angle.x -= 360.f;
	if (angle.x < 0.f)
		angle.x += 360.f;
	if (angle.y > 89.f)
		angle.y = 89.f;
	if (angle.y < -89.f)
		angle.y = -89.f;
}


bool is_in_FOV(Ent* ent, Vec3 looking)
{
	Vec3 angle = CalcAngle(ent->pos, looking);
	Vec3 playerAngle{ ent->angle.x + 180, ent->angle.y, 0 };
	normalizeAngle(playerAngle);

	Vec3 angleDiff = playerAngle - angle;
	normalizeAngle(angleDiff);

	return (fabs(angleDiff.x) <= ac::fAimbotFov / 2 && fabs(angleDiff.y) <= ac::fAimbotFov / 2);
}

bool is_in_FOV_w2s(Vec3& screenLoc) {
	if (abs(centerScreenPos.Distance(screenLoc)) < ac::fAimbotFov)
		return true;
	return false;
}



//aimbot
Ent* Esp::getNearestEnt() 
{
	Ent* nearestEnt = nullptr;
	float nearestDistance = FLT_MAX;
	for (int i = 0; i < (*qPlayers - 1); i++)
	{
		Ent* ent = ent_list->PEnts->Ent[i];

		if (ent == ent_list->LocalPlayer)
			continue;

		if (!valid_ent(ent) || !is_in_FOV(ent_list->LocalPlayer, ent->headPos))
			continue;
		float distance = ent_list->LocalPlayer->pos.Distance(ent->pos);

		if(distance < nearestDistance) {
			nearestDistance = distance;
			nearestEnt = ent;
		}
	}
	return nearestEnt;
}

Ent* Esp::getNearestEntityAngle()
{
	Ent* nearestEnt = nullptr;
	float nearestDistance = FLT_MAX;
	float distance = 0;
	for(int i = 0; i < (*qPlayers - 1); i++)
	{
		Ent* ent = ent_list->PEnts->Ent[i];
		if(!valid_ent(ent) || ent->teamId == ent_list->LocalPlayer->teamId)
			continue;

		Vec3 headPos = ent->headPos;
		Vec3 headPosScreen = OpenGLWorldToScreen(headPos, view_matrix, 1920, 1080);


		if (headPosScreen.z < 0)
			continue;

		if (!is_in_FOV_w2s(headPosScreen))
			continue;

		headPosScreen.z = 0;
		distance = abs(centerScreenPos.Distance(headPosScreen));
		if(distance < nearestDistance) {
			nearestDistance = distance;
			nearestEnt = ent;
		}

	}
	return nearestEnt;
	
}

void Esp::aimbot()
{
	Ent* target = getNearestEntityAngle();
	if (!target)
		return;

	Vec2 targetScreen;
	if (!WorldToScreen(target->headPos, targetScreen, view_matrix, 720, 500))
		return;

	ImGui::GetBackgroundDrawList()->AddLine(ImVec2(1920/2, 1080 / 2), ImVec2(targetScreen.x, targetScreen.y), IM_COL32(0, 255, 0, 255), 1.0f);

	while(!GetAsyncKeyState(VK_RBUTTON))
		return;

	if(ac::bAimbot == false)
		return;

	Vec3 angle = CalcAngle(ent_list->LocalPlayer->pos, target->pos);
	angle.x += 180.f;

	ent_list->LocalPlayer->angle.x = angle.x;
	ent_list->LocalPlayer->angle.y = angle.y;
}

void Esp::Draw()
{

	if (!ent_list || !qPlayers || !view_matrix)
		return;

	if (!ent_list->PEnts)
		return;

	if (ac::bEsp) {

		for (int i = 0; i < (*qPlayers - 1); i++)
		{
			Ent* ent = ent_list->PEnts->Ent[i];
			if (!valid_ent(ent))
				continue;

			if(!ac::teamEsp)
			{
				if (ent->teamId == ent_list->LocalPlayer->teamId)
					continue;
			}

			Vector3 entHeadPos = ent->headPos;
			entHeadPos.z += 1;
			Vector3 entPos = ent->pos;
			Vector2 entHeadPosScreen;
			Vector2 entPosScreen;
			Vector3 entNamePos = ent->headPos;
			entNamePos.z -= 4.5f;
			Vector2 entNamePosScreen;
			if (!WorldToScreen(entHeadPos, entHeadPosScreen, view_matrix, 720, 500))
				continue;
			if (!WorldToScreen(entPos, entPosScreen, view_matrix, 720, 500))
				continue;
			if (!WorldToScreen(entNamePos, entNamePosScreen, view_matrix, 720, 500))
				continue;


			float height = abs(entHeadPosScreen.y - entPosScreen.y);

			ImU32 color = ac::espColor;
			DrawBox(entHeadPosScreen, entPosScreen, height, color);
			DrawHealthBar(entPosScreen, ent, height);
			DrawCenterText(entNamePosScreen, ent);
			DrawFov();
			ImGui::GetBackgroundDrawList()->AddLine(ImVec2(GetSystemMetrics(0) / 2, 0), ImVec2(entPosScreen.x, entPosScreen.y), IM_COL32(255, 0, 0, 255), 1.0f);
		}

	}

}
