#pragma once
#include <cstdint>
#include <wtypes.h>
#include <Windows.h>
#include <iostream>

#pragma comment(lib, "OpenGL32.lib")
#pragma comment(lib, "glu32.lib")

#include "../ext/ImGui/imgui.h"
#include "../ext/ImGui/imgui_impl_win32.h"
#include "../ext/ImGui/imgui_impl_opengl2.h"
#include <gl/GL.h>
#include <gl/GLU.h>


#include "Math/geom.h"

#include "features/sdk.h"
#include "features/esp/esp.h"
//#include "hack/hack.h"
#include "Hook/hook.h"
#include "Memory/mem.h"
//#include "Menu/menu.h"

typedef BOOL(__stdcall* tWglSwapBuffers_t)(HDC hDc);
extern tWglSwapBuffers_t oWglSwapBuffers;

typedef int(__fastcall* _SDL_SetRelativeMouseMode)(int mode);  
extern _SDL_SetRelativeMouseMode originalSetRelativeMouseMode;

namespace ac {
    inline bool bEsp = true;
	inline bool bAimbot = true;
	inline bool teamEsp = false;
    inline float fAimbotFov = 90.f;
	inline ImColor espColor = ImColor(255, 255, 255, 255);
	namespace offsets {
        inline uintptr_t dwLocalPlayer = 0x17E0A8;
        inline uintptr_t dwEntityList = 0x18AC04;
        inline uintptr_t dwHealth = 0xEC;
        inline uintptr_t dwPosX = 0x28;
        inline uintptr_t dwPosY = 0x2C;
        inline uintptr_t dwPosZ = 0x30;

        inline uintptr_t yaw = 0x34;
        inline uintptr_t pitch = 0x38;
        inline uintptr_t roll = 0x3C;
	}
}
