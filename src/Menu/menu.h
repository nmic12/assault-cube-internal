#pragma once
#include "../globals.h"
#include "../Hack/hack.h"

class Menu
{
private:
	Hack* hack;
public:

	Menu();
	~Menu();
	HGLRC gameContext = nullptr;
	bool contextCreated = { false };
	HGLRC myContext = nullptr;
	HGLRC oldContext = nullptr;
	bool init = { false };


	void ToggleMenu();
	void Init();
	void SetupContext(HDC hdc);
	void StartRender();
	void Render();
	void EndRender();

	void doCheats();

	void unInject();
};