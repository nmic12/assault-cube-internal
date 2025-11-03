#pragma once
class Hook
{
	BYTE originalBytes[10]{ 0 };
	bool Detour(BYTE* src, BYTE* dst, int size);
	BYTE* TrampHook(BYTE* src, BYTE* dst, int size);
	bool bStatus{ false };

	BYTE* src{ nullptr };
	BYTE* dst{ nullptr };
	BYTE* pGateway{ nullptr };
	int size{ 0 };
public:
	bool GetStatus() { return bStatus; };
	Hook(BYTE* src, BYTE* dst, BYTE* pGateway, int size);
	Hook(const char* exportName, const char* modName, BYTE* dst, BYTE* pGateway, int size);
	void Enable();
	void Disable();
};