#include "mem.h"

// Só é possivel fazer um PATCH E NOP POR OBJETO


bool Mem::Patch(BYTE* dst, BYTE* src, unsigned int size)						// Função que troca BYTES do endereço alvo por outros BYTES
{
	if (patchUsed || !dst || !src || size == 0)									// Verifica se há erro nos parametros de chamada
		return false;															// retorna falso para Erro

	DWORD oldProtection;														// Variavel para guardar a proteção do endereço de memoria

	VirtualProtect(dst, size, PAGE_EXECUTE_READWRITE, &oldProtection);			// Função que muda a proteção do endereço de memoria para habilitar modificações
	originalPatchBytes = new BYTE[size];										// Aloca dinamicamente memoria para guardar os BYTES origiais
	Copy(dst, originalPatchBytes, size);										// Copia os BYTES do endereço alvo para o buffer alocado acima
	memcpy(dst, src, size);														// Copia os BYTES do src para o endereço alvo
	VirtualProtect(dst, size, oldProtection, &oldProtection);					// Redefine para a proteção padrão da região de memoria

	patchDst = dst;																// Armazena o endereço no patchDst
	patchSize = size;															// Armazena o tamanho no patchSize
	patchUsed = true;                                                           // Define o Patch como Usado
	return true;																// Finaliza a Função com um true dando tudo certo
}

bool Mem::UnPatch()																// Função que desfaz o Patch
{
	if (!patchUsed)																// Verifica se um já patch feito para desfazer
		return false;

	DWORD oldProtection;														// Variavel para guardar a proteção do endereço de memoria

	VirtualProtect(patchDst, patchSize, PAGE_EXECUTE_READWRITE, &oldProtection);// Função que muda a proteção do endereço de memoria para habilitar modificações
	memcpy(patchDst, originalPatchBytes, patchSize);							// Copia os BYTES originais de volta para o endereço
	VirtualProtect(patchDst, patchSize, oldProtection, &oldProtection);			// Redefine para a proteção padrão da região de memoria

	delete[] originalPatchBytes;												// Desaloca memoria dinamica
	patchUsed = false;															// desativa o bool, permitindo que possa usar o patch dnv
	return true;
}

bool Mem::Nop(BYTE* dst, unsigned int size)
{
	if (nopUsed || size == 0)
		return false;

	DWORD oldProtection;

	VirtualProtect(dst, size, PAGE_EXECUTE_READWRITE, &oldProtection);
	originalNopBytes = new BYTE[size];
	Copy(dst, originalNopBytes, size);
	memset(dst, 0x90, size);
	VirtualProtect(dst, size, oldProtection, &oldProtection);
	
	nopDst = dst;
	nopSize = size;
	nopUsed = true;
	return true;
}

bool Mem::UnNop()
{
	if (!nopUsed)
		return false;

	DWORD oldProtection;

	VirtualProtect(nopDst, nopSize, PAGE_EXECUTE_READWRITE, &oldProtection);
	memcpy(nopDst, originalNopBytes, nopSize);
	VirtualProtect(nopDst, nopSize, oldProtection, &oldProtection);

	delete[] originalNopBytes;
	nopUsed = false;
	return true;
}

bool Mem::Copy(BYTE* dst, BYTE*& buffer, unsigned int size)
{
	DWORD oldProtection;

	VirtualProtect(dst, size, PAGE_EXECUTE_READWRITE, &oldProtection);
	memcpy(buffer, dst, size);
	VirtualProtect(dst, size, oldProtection, &oldProtection);

	return true;
}