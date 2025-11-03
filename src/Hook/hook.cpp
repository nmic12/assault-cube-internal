#include "../globals.h"

bool Hook::Detour(BYTE* src, BYTE* dst, int size)
{
	if (size < 5) return false;
	DWORD curProtection;
	VirtualProtect(src, size, PAGE_EXECUTE_READWRITE, &curProtection);
	uintptr_t relativeAddress = dst - src - 5;
	*src = 0xE9;
	*(uintptr_t*)(src + 1) = relativeAddress;
	VirtualProtect(src, size, curProtection, &curProtection);
	return true;
}

BYTE* Hook::TrampHook(BYTE* src, BYTE* dst, int size)
{
	if (size < 5) return 0;
	BYTE* gateway = (BYTE*)VirtualAlloc(0, size, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
	memcpy_s(gateway, size, src, size);
	uintptr_t gatewayRAddr = src - gateway - 5;
	*(gateway + size) = 0xE9;
	*(uintptr_t*)((uintptr_t)gateway + size + 1) = gatewayRAddr;
	Detour(src, dst, size);
	return gateway;
}

Hook::Hook(BYTE* src, BYTE* dst, BYTE* pGateway, int size)
{
	this->src = src;
	this->dst = dst;
	this->size = size;
	this->pGateway = pGateway;
}
Hook::Hook(const char* exportName, const char* modName, BYTE* dst, BYTE* pGateway, int size)
{
	HMODULE hMod = GetModuleHandleA(modName);
	this->src = (BYTE*)GetProcAddress(hMod, exportName);
	this->dst = dst;
	this->size = size;
	this->pGateway = pGateway;
}

void Hook::Enable()
{
	memcpy(originalBytes, src, size);
	*(uintptr_t*)pGateway = (uintptr_t)TrampHook(src, dst, size);
	bStatus = true;
}
void Hook::Disable()
{
	Mem mem;
	mem.Patch(src, originalBytes, size);
	bStatus = false;
}