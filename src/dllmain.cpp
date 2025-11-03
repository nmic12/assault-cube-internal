// dllmain.cpp : Defines the entry point for the DLL application.
#include <cstdio>
#include <iostream>

#include "globals.h"
#include "Menu/menu.h"

// thread are processes that run within the application itself 
// Health offset = 0xEC
// player offset = 0x17E0A8
// x = 0x28
// y = 0x2C
// z = 0x30
// entlist = 0x18AC04

// viewX = 0x34
// viewY = 0x38;

// vHeadx = 0x4
// vHeady = 0x8;
// vHeadz = 0xC;

// view matrix = 17DFFC - 54;   0057DFA8   0057DFB0

tWglSwapBuffers_t oWglSwapBuffers;

Menu* menu;

BOOL __stdcall hWglSwapBuffers(HDC hdc) {
    if (!menu->init)
    {
        menu->Init();
        oWglSwapBuffers(hdc);
    }
    menu->gameContext = wglGetCurrentContext();
    if (!menu->contextCreated)
        menu->SetupContext(hdc);

    wglMakeCurrent(hdc, menu->gameContext);

    menu->StartRender();
    ImGui::GetBackgroundDrawList()->AddText({ 720 / 2 - 50, 480 }, ImColor(255, 0, 255, 255 ), "EGOBOOSTED");
    menu->Render();

    menu->doCheats();

    menu->EndRender();

    wglMakeCurrent(hdc, menu->gameContext);
    return oWglSwapBuffers(hdc);
}



DWORD WINAPI main_thread(HMODULE hModule)
{




    // alocando console pra debugar
    AllocConsole();
    FILE* f;
    freopen_s(&f, "CONOUT$", "w", stdout);
   
    std::cout << "Console Allocado\n";

    menu = new Menu();

    Hook SwapBuffersHook("wglSwapBuffers", "opengl32.dll", (BYTE*)hWglSwapBuffers, (BYTE*)&oWglSwapBuffers, 5);
    SwapBuffersHook.Enable();



    while(!GetAsyncKeyState(VK_END) & 1) {
       // Beep(750, 100);
	    

        if (GetAsyncKeyState(VK_INSERT) & 1)
			menu->ToggleMenu();
        Sleep(50);

    }


    Beep(750, 100);
    // 1. PRIMEIRO desabilita o hook
    SwapBuffersHook.Disable();
    Sleep(200);  //  Espera garantir que o hook terminou de executar

    // 2. DEPOIS limpa tudo
    delete menu;  //  Chama ~Menu() que chama unInject()
    menu = nullptr;

    fclose(f);
    FreeConsole();
    FreeLibraryAndExitThread(hModule, 0);
    
    return 0;
}
BOOL APIENTRY DllMain(HMODULE hModule,
    DWORD  ul_reason_for_call,
    LPVOID lpReserved
)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        CloseHandle(CreateThread(nullptr, 0, (LPTHREAD_START_ROUTINE)main_thread, hModule, 0, nullptr));
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}