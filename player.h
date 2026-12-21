#pragma once

typedef struct weaponPhyInfo
{
	int id;
	char name[32];
	int strength;
} WeaponPhy;

typedef struct weaponMagInfo
{
	int id;
	char name[32];
	int mind;
} WeaponMag;

typedef struct armorPhyInfo
{
	int id;
	char name[32];
	int defense;
} ArmorPhy;

typedef struct armorMagInfo
{
	int id;
	char name[32];
	int will;
} ArmorMag;


typedef struct PlayerInfo
{
	char name[32];
	int healthCur;
	int healthMax;
	int strength;
	int defense;
	int mind;
	int will;
	int speed;
	WeaponPhy weaponPhy;
	WeaponMag weaponMag;
	ArmorPhy armorPhy;
	ArmorMag armorMag;
	int money;
	int level;
	int expCur;
	int expNes;

}Player;


void player_setDefault(Player* player);
void showPlayerInfo(Player* player);
void showPlayerStats(Player* player);
void showPlayerEquiptment(Player* player);