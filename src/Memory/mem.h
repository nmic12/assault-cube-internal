#pragma once
#include <Windows.h>
class Mem
{
private:

	bool patchUsed = false;										// Variavel para verificar se o Patch já foi usado
	bool nopUsed = false;										// Variavel para verificar se o Nop já foi usado
	unsigned int patchSize;										// Variavel para armazenar o tamanho do Patch
	unsigned int nopSize;										// Variavel para armazenar o tamanho do Nop
	BYTE* patchDst;												// Variavel para armazenar o endereço do Patch
	BYTE* nopDst;												// Variavel para armazenar o endereço do Nop
	BYTE* originalPatchBytes;									// Variavel para armazenar os BYTES originais antes do Patch
	BYTE* originalNopBytes;										// Variavel para armazenar os BYTES antes do Nop

public:
	Mem() = default;
	bool Patch(BYTE* dst, BYTE* src, unsigned int size);		// Função que faz o Patch
	bool UnPatch();												// Função que desfaz o Patch
	bool Nop(BYTE* dst, unsigned int size);						// Função que faz o Nop
	bool UnNop();												// Função que desfaz o Nop
	bool Copy(BYTE* dst, BYTE* &buffer, unsigned int size);		// Função que copia uma região da memoria para um buffer
};

