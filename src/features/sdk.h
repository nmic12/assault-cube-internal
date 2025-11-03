#pragma once
#include <cinttypes>

// Created with ReClass.NET 1.2 by KN4CK3R

enum GameMode
{
	Team_DeathMatch = 0,
	Coop = 1,
	DeathMatch = 2,
	Survival = 3,
	Team_Survival = 4,
	TeamCaptureTheFlag = 5,
	PistolFrenzy = 6,
	BOT_Team_DeathMatch = 7,
	BOT_DeathMatch = 8,
	LastSwissStading = 9,
	OneShot = 10,
	TeamOneShot = 11,
	BOT_OneShot = 12,
	TeamHuntTheFlag = 13,
	TeamKeepTheFlag = 14,
	KeepTheFlag = 15,
	TeamPistolFrenzy = 16,
	TeamLastSwissStading = 17,
	BOT_PISTOLFRENZY = 18,
	BOT_LastSwissStading = 19,
	BOT_TeamSurvival = 20,
	BOT_TeamOneShot = 21
};

class EntList
{
public:
	class Ent* LocalPlayer; //0x0000
	class Ents* PEnts; //0x0004
}; //Size: 0x0008

class Ents
{
public:
	char pad_0000[4]; //0x0000
	class Ent* Ent[32]; //0x0004
	char pad_0084[224]; //0x0084
}; //Size: 0x0164

class Ent
{
public:
	char pad_0000[4]; //0x0000
	Vector3 headPos; //0x0004
	Vector3 physics; //0x0010
	Vector3 velocity; //0x001C
	Vector3 pos; //0x0028
	Vector3 angle; //0x0034
	char pad_0040[29]; //0x0040
	bool isGrounded; //0x005D
	char pad_005E[7]; //0x005E
	bool isStoped; //0x0065
	char pad_0066[26]; //0x0066
	bool isMovingLeft; //0x0080
	bool isMovingRight; //0x0081
	bool isMovingFront; //0x0082
	bool isMovingBack; //0x0083
	char pad_0084[104]; //0x0084
	int32_t health; //0x00EC
	int32_t armour; //0x00F0
	char pad_00F4[80]; //0x00F4
	int32_t grenade; //0x0144
	char pad_0148[144]; //0x0148
	int32_t respawnCount; //0x01D8
	int32_t killsCount; //0x01DC
	char pad_01E0[4]; //0x01E0
	int32_t deathCount; //0x01E4
	char pad_01E8[28]; //0x01E8
	bool isShooting; //0x0204
	char name[16]; //0x0205
	char pad_0215[247]; //0x0215
	uint32_t teamId; //0x030C
	char pad_0310[8]; //0x0310
	bool isDead; //0x0318
	char pad_0319[75]; //0x0319
	class cWeapon* pWeapon; //0x0368
	
}; //Size: 0x036C

class cWeapon
{
public:
	int32_t gunId; //0x0004
	class Ent* ownerGun; //0x0008
	class GunClass* pGunClass; //0x000C
	int32_t* mag; //0x0010
	int32_t* ammo; //0x0014
	int32_t* gunWait; //0x0018
	int32_t spray ; //0x001C
	int32_t reloading; //0x0020
	char pad_0024[56]; //0x0024

	virtual void Function0();
	virtual void Function1();
	virtual void Function2();
	virtual void Function3();
	virtual void Function4();
	virtual void Function5();
	virtual void Function6();
	virtual void Function7();
	virtual void Function8();
	virtual void Function9();
}; //Size: 0x005C

class GunClass
{
public:
	char gunType[23]; //0x0000
	char N00000D25[42]; //0x0017
	char pad_0041[1]; //0x0041
	int16_t shootingSound; //0x0042
	int16_t loadingSound; //0x0044
	int16_t loadingTime; //0x0046
	int16_t shootingDelay; //0x0048
	int16_t damage; //0x004A
	int16_t N00000D64; //0x004C
	int16_t N00000D19; //0x004E
	int16_t N00000D66; //0x0050
	int16_t spread; //0x0052
	int16_t physicBack; //0x0054
	int16_t maxAmmo; //0x0056
	int16_t gunUpAnim; //0x0058
	int16_t gunBackAnim; //0x005A
	int16_t N00000D6C; //0x005C
	int16_t N00000D1D; //0x005E
	int16_t spray; //0x0060
	int16_t N00000D1E; //0x0062
	int16_t knockback; //0x0064
	bool N00000D8B; //0x0066
	char pad_0067[89]; //0x0067
}; //Size: 0x00C0