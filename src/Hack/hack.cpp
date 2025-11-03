
#include "hack.h"

void Hack::Run()
{
	if (bEsp) {
		esp->Draw();
		esp->aimbot();
	}
		
}

Hack::Hack()
{
	client = (uintptr_t)GetModuleHandle("ac_client.exe");
	ent_list = (EntList*)(client + 0x18AC00);
	local_player = *(Ent**)(client + ac::offsets::dwLocalPlayer);
	qPlayers = (int*)(client + 0x18AC0C);
	view_matrix = (float*)(client + 0x17DFD0);

	esp = new Esp(ent_list, qPlayers, view_matrix);

}

Hack::~Hack()
{
	delete esp;
}


