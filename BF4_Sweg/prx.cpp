#define __CELL_ASSERT__
#include <cellstatus.h>
#include <sys/prx.h>
#include <sys/ppu_thread.h>
#include <string.h>
#include <sys/memory.h>
#include <sys/timer.h>
#include <sys/process.h>
#include <ppu_intrinsics.h>
#include <stdarg.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <cstdlib>
#include <math.h>
#include <netex/libnetctl.h>
#include <sys/socket.h>
#include <ppu_asm_intrinsics.h>
#include <ppu_intrinsics.h>
#include <cell/dbgfont.h>
#include <cell/gcm.h>
#include "PS3.h"
#include "Dialog.h"
#include "Auth.h"
#include "BF4.h"

SYS_MODULE_INFO(BF4_Sweg, 0, 1, 1);
SYS_MODULE_START(_BF4_Sweg_prx_entry);

int g_iDrawParam1;
int g_iDrawParam2;

int g_iRectangleParam;

SoldierWeaponUnlockAsset *g_pNewWeapModifier;

char jPatch1[4], jPatch2[4], jPatch3[4], jPatch4[4], jPatch5[4], jPatch6[4];
void EnableJumpPatches()
{
	char nop[4] = { 0x60, 0x00, 0x00, 0x00 };
	char b1[4] = { 0x48, 0x00, 0x00, 0x40 }; //unpatch restrict
	char b2[4] = { 0x48, 0x00, 0x00, 0x34 }; //always vault
	char b3[4] = { 0x48, 0x00, 0x02, 0x50 }; //blocks clearing of vaultcomp
	Memcpy((void*)AuthAddrs.jumpAddr1, b1, 4);
	Memcpy((void*)AuthAddrs.jumpAddr2, b2, 4);
	Memcpy((void*)AuthAddrs.jumpAddr3, b3, 4);
	Memcpy((void*)AuthAddrs.jumpAddr4, nop, 4);
	Memcpy((void*)AuthAddrs.jumpAddr5, nop, 4);
	Memcpy(jPatch1, (void*)AuthAddrs.jumpAddr6, 4);
	Memcpy(jPatch2, (void*)AuthAddrs.jumpAddr7, 4);
	Memcpy(jPatch3, (void*)AuthAddrs.jumpAddr8, 4);
	Memcpy(jPatch4, (void*)AuthAddrs.jumpAddr9, 4);
	Memcpy(jPatch5, (void*)AuthAddrs.jumpAddr10, 4);
	Memcpy(jPatch6, (void*)AuthAddrs.jumpAddr11, 4);
	Memcpy((void*)AuthAddrs.jumpAddr6, nop, 4);
	Memcpy((void*)AuthAddrs.jumpAddr7, nop, 4);
	Memcpy((void*)AuthAddrs.jumpAddr8, nop, 4);
	Memcpy((void*)AuthAddrs.jumpAddr9, nop, 4);
	Memcpy((void*)AuthAddrs.jumpAddr10, nop, 4);
	Memcpy((void*)AuthAddrs.jumpAddr11, nop, 4);
}

void DisableJumpPatches()
{
	char og_1[4] = { 0x7C, 0x44, 0xF1, 0xCE };
	char og_2[4] = { 0x7C, 0x48, 0xF1, 0xCE };
	char b1[4] = { 0x41, 0x86, 0x00, 0x40 }; //unpatch restrict
	char b2[4] = { 0x40, 0x82, 0x00, 0x34 }; //always vault
	char b3[4] = { 0x38, 0x60, 0x00, 0x10 }; //blocks clearing of vaultcomp
	Memcpy((void*)AuthAddrs.jumpAddr1, b1, 4);
	Memcpy((void*)AuthAddrs.jumpAddr2, b2, 4);
	Memcpy((void*)AuthAddrs.jumpAddr3, b3, 4);
	Memcpy((void*)AuthAddrs.jumpAddr4, og_1, 4);
	Memcpy((void*)AuthAddrs.jumpAddr5, og_2, 4);
	Memcpy((void*)AuthAddrs.jumpAddr6, jPatch1, 4);
	Memcpy((void*)AuthAddrs.jumpAddr7, jPatch2, 4);
	Memcpy((void*)AuthAddrs.jumpAddr8, jPatch3, 4);
	Memcpy((void*)AuthAddrs.jumpAddr9, jPatch4, 4);
	Memcpy((void*)AuthAddrs.jumpAddr10, jPatch5, 4);
	Memcpy((void*)AuthAddrs.jumpAddr11, jPatch6, 4);
}

void DisableFireModeChange()
{
	char on[4] = { 0x48, 0x00, 0x00, 0x78 };
	memcpy((void*)0x7BF260, on, 4);
}

void EnableFireModeChange()
{
	char on[4] = { 0x41, 0x82, 0x00, 0x78 };
	memcpy((void*)0x7BF260, on, 4);
}

enum Buttons
{
	X = 0x00000020,
	Square = 0x00000040,
	Traingle = 0x00000010,
	O = 0x00000080,
	DpadUp = 0x00000001,
	DpadDown = 0x00000002,
	DpadLeft = 0x00000004,
	DpadRight = 0x00000008,
	L1 = 0x00010000,
	R1 = 0x00020000,
	L2 = 0x00004000,
	L3 = 0x00000400,
	R2 = 0x00008000,
	R3 = 0x00000800,
	Select = 0x00002000,
	Start = 0x00001000
};

bool isDown(Buttons button)
{
	int ptr = *(int*)(0x1A8F374);
	if (ptr != 0)
	{
		int buttonAddr = *(int*)(ptr + 0x34);
		return (*(int*)(buttonAddr + 0x14) & button);
	}
	return false;
}

bool isOnlyDown(Buttons button)
{
	int ptr = *(int*)(0x1A8F374);
	if (ptr != 0)
	{
		int buttonAddr = *(int*)(ptr + 0x34);
		return (*(int*)(buttonAddr + 0x14) == button);
	}
	return false;
}

bool isComboDown(int button)
{
	int ptr = *(int*)(0x1A8F374);
	if (ptr != 0)
	{
		int buttonAddr = *(int*)(ptr + 0x34);
		return (*(int*)(buttonAddr + 0x14) == button);
	}
	return false;
}

int max_scroll;
int menu_index;
bool bOneShot, bWallhackPlayers, bNoRecoil, bFOV, bUnlockAll, bUnlimBreath, bAimbot,
bVisibleCheck, bFOVCheck, bAimingRequired, bAutoHeal, bAutoHealTeam, bNametagESP,
bHealthBarESP, bAutoSpot, bUnfairMode, bAutoSpotLoop, bSpotPlayers, bChamsFriendly,
bChamesEnemy, bSuperJump, bSendOrderMsg, bHideWeaponInFeed, bDisableParachuteAim,
bMinimap, bHUD, bShotsPerShell, bBurstMod, bSingleShotMod, bDrawDebugInfo, bESP,
bESPEnemy, bESPFriendly, bESPDrawNames, bESPDrawWeapon, bESPDrawDistance, bSilentAim,
bWeaponModifier, bBoxESP;

bool g_bMenuOpened;
int g_iScroll;
bool Options[10];
bool OptIsActive[15] = { true, true, true, true, true, true, true, true, true, true, true, true, true, true, true };

float color_white[4] = { 255.0f, 255.0f, 255.0f, 255.0f };
float color_none[4] = { 0, 0, 0, 0 };
float bright_blue[4] = { 0.0f, 229.0f, 255.0f, 255.0f };
float color_red[4] = { 255.0f, 0.0f, 0.0f, 255.0f };
float color_green[4] = { 0.0f, 255.0f, 0.0f, 255.0f };
float color_yellow[4] = { 255.0f, 255.0f, 0.0f, 255.0f };

int closestClientIndex = -1;
void Aimbot()
{
	ClientGameContext *pGameContext = ClientGameContext::GetInstance();
	if (pGameContext == 0)
		return;

	ClientPlayerManager *pPlayerManager = pGameContext->m_pPlayerManager;
	if (pPlayerManager == 0)
		return;

	ClientPlayer *pLocalPlayer = pPlayerManager->m_pLocalPlayer;
	if (pLocalPlayer == 0)
		return;

	ClientSoldierEntity *pLocalSoldier = pLocalPlayer->GetClientSoldier();
	if (pLocalSoldier == 0)
		return;

	vec3_t vDir;
	float distance = 9999999.0f;
	closestClientIndex = -1;

	for (int i = 0; i < 24; i++)
	{
		ClientPlayer *pEnemyPlayer = pPlayerManager->GetPlayerById(i);
		if (pEnemyPlayer == 0)
			continue;

		ClientSoldierEntity *pEnemySoldier = pEnemyPlayer->GetClientSoldier();
		if (pEnemySoldier == 0)
			continue;

		if (pEnemySoldier == pLocalSoldier)
			continue;

		if (pEnemyPlayer->m_teamID == pLocalPlayer->m_teamID)
			continue;

		if (pEnemySoldier->m_pHealthComponent->m_fHealth < 0.1f)
			continue;

		if (bVisibleCheck)
		{
			if (!pEnemySoldier->isVisible())
				continue;
		}

		vec3_t EnemyPos = pEnemySoldier->m_Transforms[10].m_position;
		EnemyPos.y -= 0.4f;

		vec3_t MyPosition = pLocalSoldier->m_Transforms[2].m_position;
		DoAimCorrection(pLocalSoldier, pEnemySoldier, EnemyPos);
		float tmpdistance = MyPosition.DistanceTo(EnemyPos);
		if (tmpdistance < distance)
		{
			distance = tmpdistance;
			closestClientIndex = i;
			vec3_t vDirTemp = EnemyPos - MyPosition;
			vDir = vDirTemp.Normalize();
		}
	}

	if (closestClientIndex != -1)
	{
		if (pLocalSoldier == 0)
			return;

		ClientSoldierWeaponsComponent *pWeaponComp = pLocalSoldier->m_soldierWeaponsComponent;
		if (pWeaponComp == 0)
			return;

		if (pWeaponComp->m_activeSlot >= 2)
			return;

		ClientSoldierWeapon *soldierWeapon = pLocalSoldier->GetActiveWeapon();
		if (soldierWeapon == 0)
			return;

		ClientSoldierAimingSimulation *pSim = soldierWeapon->m_aimingSim;
		if (pSim == 0)
			return;

		AimAssist *pAimAssist = pSim->m_fpsAimer;
		if (pAimAssist == 0)
			return;

		float flYaw = -atan2(vDir.x, vDir.z);
		float flPitch = atan2(vDir.y, vDir.Length2D());
		float YawDelta = pSim->m_sway.x;
		float PitchDelta = pSim->m_sway.y;
		pAimAssist->m_yaw = (flYaw - YawDelta);
		pAimAssist->m_pitch = (flPitch - PitchDelta);
	}
}

void reload_option(int opt)
{
	OptIsActive[opt] = false;
	Sleep(60);
	OptIsActive[opt] = true;
}

void reload_menu()
{
	g_iScroll = 0;
	for (int i = 0; i < 15; i++)
		OptIsActive[i] = false;
	Sleep(60);
	for (int i = 0; i < 15; i++)
		OptIsActive[i] = true;
}

enum VaultType
{
	Position,
	Sky
};

void DoVault(VaultType type)
{
	ClientPlayer *localPlayer = GetLocalPlayer();
	if (localPlayer == 0)
		return;

	ClientSoldierEntity *localSoldier = localPlayer->GetClientSoldier();
	if (localSoldier == 0)
		return;

	ClientVaultComponent *vaultComp = localSoldier->m_pVaultComponent;
	if (vaultComp == 0)
		return;

	vec3_t vaultPos;
	if (type == Position)
	{
		ClientSoldierWeapon *soldierWeapon = localSoldier->GetActiveWeapon();
		if (soldierWeapon == 0)
			return;

		ClientSoldierAimingSimulation *pSim = soldierWeapon->m_aimingSim;
		if (pSim == 0)
			return;

		vaultPos = pSim->m_rayPosition;
	}
	else if (type == Sky)
	{
		vec3_t tmpPos = localSoldier->m_pPredictedController->position;
		tmpPos.y += 100.0f;
		vaultPos = tmpPos;
	}
	else
		return;

	if (vaultPos.x != 0)
	{
		vaultComp->m_vaultCoords = vaultPos;
		vaultComp->m_Unk1 = 0.0f;
		vaultComp->m_Unk2 = 0.0f;
		vaultComp->m_Unk3 = 0.0f;
		vaultComp->m_VaultHeight = 0.0f;
		vaultComp->m_VaultState = 2;
		Sleep(200);
		vaultComp->m_VaultState = 0;
	}
	else
		return;
}

int engine_stub[2] = { 0xFD7CC0, TOC };
int(*CreateHudText)(int pTextMgr, char *text, int style) = (int(*)(int, char*, int))&engine_stub;

void DrawEngineText(int r3, int r4, char *text, GRect rect, float scale, float color[4], float glow[4], int halign = 0, int valign = 0)
{
	UIElementFontStyle *fontStyle = MakeTextStyle("UI/elements/FontStyles/GenericPuristaEASemibold18", "$MENU_bold", vec2_t(4.0f, 4.0f), 100.0f);
	UIElementFontDefinition *fontDef = (UIElementFontDefinition*)fontStyle->m_pFontDef;
	UIElementTextFilterGlow *glowFilter = (UIElementTextFilterGlow*)(*(int*)(fontDef->m_weakPtrGlowFilter));
	int r5 = *(int*)(r3 + 0x14);
	*(int*)(r5 + 0x38) = (int)fontStyle;
	fontDef->m_fontSize = "$MENU_bold";
	fontDef->m_scale = scale;
	fontDef->m_letterSpacing = 0.0f;
	fontDef->m_color.red = color[0] / 255.0f;
	fontDef->m_color.green = color[1] / 255.0f;
	fontDef->m_color.blue = color[2] / 255.0f;
	fontDef->m_color.alpha = color[3] / 255.0f;
	glowFilter->m_unkGlow = 0x17;
	glowFilter->m_color.red = glow[0] / 255.0f;
	glowFilter->m_color.green = glow[1] / 255.0f;
	glowFilter->m_color.blue = glow[2] / 255.0f;
	glowFilter->m_color.alpha = glow[3] / 255.0f;
	int handle = CreateHudText(*(int*)(r3 + 0x58), text, (int)fontStyle);
	UNK_func_2(handle, halign, valign);
	Text_SetText(handle, text, 1);
	DoDisplay(*(int*)(r4), handle, &rect, 1.0f);
}

void DisplayText(char *text, float x, float y, float scale, float color[4], float glow[4])
{
	GRect screenRect = GRect(x, y, x + 300, y + 150);
	DrawEngineText(g_iDrawParam1, g_iDrawParam2, text, screenRect, scale, color, glow);
}

void Drawing_Stub(...)
{
	__asm("li 3, 0");
}

void DrawWeaponInfo(int r3, int r4)
{
	if (bDrawDebugInfo)
	{
		GRect debug_coords = GRect(1000.0f, 200.0f, 1400.0f, 1024.0f);
		ClientPlayer *localPlayer = GetLocalPlayer();
		if (localPlayer == 0)
			return;

		ClientSoldierEntity *localSoldier = localPlayer->GetClientSoldier();
		if (localSoldier == 0)
			return;

		char ammoBuf[50];
		ClientSoldierWeapon *soldierWeapon = localSoldier->GetActiveWeapon();
		if (soldierWeapon)
		{
			WeaponFiring *pWeaponFiring = soldierWeapon->m_pWeaponFiring;
			if (pWeaponFiring)
			{
				_snprintf(ammoBuf, 50, "Ammo : [%i/%i]", pWeaponFiring->m_ammoInClip, pWeaponFiring->m_ammoInReserve);
				DrawEngineText(r3, r4, ammoBuf, debug_coords, 18.0f, color_white, color_white);
				debug_coords.top += 22.0f;
			}
		}

		char healthBuf[50];
		float tmpHealth = _ceil(localSoldier->m_pHealthComponent->m_fHealth);
		_snprintf(healthBuf, 100, "Health : [%.0f]", tmpHealth);
		DrawEngineText(r3, r4, healthBuf, debug_coords, 18.0f, color_white, color_white);
		debug_coords.top += 22.0f;

		char speedBuf[50];
		float speed = localSoldier->m_pPredictedController->velocity.Length();
		_snprintf(speedBuf, 50, "Speed : [%0.1f m/s]", speed);
		DrawEngineText(r3, r4, speedBuf, debug_coords, 18.0f, color_white, color_white);
		debug_coords.top += 22.0f;

		char weapstateBuf[50];
		if (soldierWeapon)
		{
			SoldierWeaponUnlockAsset *pUnlockAsset = soldierWeapon->m_pWeaponUnlockAsset;
			if (pUnlockAsset)
			{
				char *tmpWeapState = (char*)((pUnlockAsset->m_name) + 2);
				_snprintf(weapstateBuf, 50, "Weap Name : [%s]", tmpWeapState);
				DrawEngineText(r3, r4, weapstateBuf, debug_coords, 18.0f, color_white, color_white);
				debug_coords.top += 22.0f;
			}
		}

		if (soldierWeapon)
		{
			WeaponFiringData *pFireData = soldierWeapon->m_pSoldierWeaponData->m_pFiringData;
			if (pFireData)
			{
				FiringFunctionData *pFiringFunctionData = pFireData->m_pFiringData;
				if (pFiringFunctionData)
				{
					FiringFunctionData::ShotConfigData ShotConfig = pFiringFunctionData->m_shotConfigData;
					char pershell[50];
					char pershot[50];
					char perburst[50];
					_snprintf(pershell, 50, "Shots Per Shell : [%i]", ShotConfig.m_numberOfBulletsPerShell);
					_snprintf(perburst, 50, "Shots Per Burst : [%i]", ShotConfig.m_numberOfBulletsPerBurst);
					_snprintf(pershot, 50, "Shots Per Shot : [%i]", ShotConfig.m_numberOfBulletsPerShot);
					DrawEngineText(r3, r4, pershell, debug_coords, 18.0f, color_white, color_white);
					debug_coords.top += 22.0f;
					DrawEngineText(r3, r4, perburst, debug_coords, 18.0f, color_white, color_white);
					debug_coords.top += 22.0f;
					DrawEngineText(r3, r4, pershot, debug_coords, 18.0f, color_white, color_white);
					debug_coords.top += 22.0f;
				}
			}
		}

		char posX[20];
		char posY[20];
		char posZ[20];
		vec3_t soldierPos = localSoldier->m_pPredictedController->position;
		_snprintf(posX, 20, "X : [%0.2f]", soldierPos.x);
		_snprintf(posY, 20, "Y : [%0.2f]", soldierPos.y);
		_snprintf(posZ, 20, "Z : [%0.2f]", soldierPos.z);
		DrawEngineText(r3, r4, posX, debug_coords, 18.0f, color_white, color_white);
		debug_coords.top += 22.0f;
		DrawEngineText(r3, r4, posY, debug_coords, 18.0f, color_white, color_white);
		debug_coords.top += 22.0f;
		DrawEngineText(r3, r4, posZ, debug_coords, 18.0f, color_white, color_white);
		debug_coords.top += 22.0f;
	}
}

OrderType orderMessageIndex;

int autoSpotTimer;
int espTimer;

int random_num(int lim)
{
	static long a = 100001;
	a = (a * 125) % 2796203;
	return ((a % lim) + 1);
}

void replace_lastchar(char *buf)
{
	for (int i = 0; i < strlen(buf) + 1; i++)
	{
		if (buf[i] == 0)
		{
			buf[i] = (char)random_num(0x10);
			break;
		}
	}
}

void ESP()
{
	if (bESP)
	{
		ClientPlayer *localPlayer = GetLocalPlayer();
		if (localPlayer == 0)
			return;

		ClientSoldierEntity *localSoldier = localPlayer->GetClientSoldier();
		if (localSoldier == 0)
			return;

		for (int i = 0; i < 24; i++)
		{
			ClientPlayer *targetPlayer = GetClientPlayer(i);
			if (targetPlayer == 0)
				continue;

			ClientSoldierEntity *targetSoldier = targetPlayer->GetClientSoldier();
			if (targetSoldier == 0)
				continue;

			if (targetSoldier == localSoldier)
				continue;

			if (targetSoldier->m_pHealthComponent->m_fHealth < 0.1f)
				continue;

			vec3_t headPos = targetSoldier->m_Transforms[10].m_position;
			headPos.y += 0.2f;

			vec3_t feetPos = targetSoldier->m_pPredictedController->position;

			vec3_t nametagPos = targetSoldier->m_Transforms[10].m_position;
			nametagPos.y += 1.0f;

			vec3_t headScreen, feetScreen, nametagScreen;
			if (w2s(headPos, headScreen) && w2s(feetPos, feetScreen) && w2s(nametagPos, nametagScreen))
			{
				float height = feetScreen.y - headScreen.y;
				float width = height / 2.5f;

				char *playerName = (char*)(0x10041000);
				char *weaponName = (char*)(0x10042000);
				char *distance = (char*)(0x10043000);
				memset(weaponName, 0, 0x100);
				memset(distance, 0, 0x100);
				memset(playerName, 0, 0x100);

				char *tmpName = (char*)&targetPlayer->m_name;
				memcpy(playerName, tmpName, strlen(tmpName) + 1);

				ClientSoldierWeapon *pWeapon = targetSoldier->GetActiveWeapon();
				if (!pWeapon)
					continue;

				SoldierWeaponUnlockAsset *pUnlockAsset = pWeapon->m_pWeaponUnlockAsset;
				if (!pUnlockAsset)
					continue;

				_snprintf(weaponName, 100, "Weap: %s", (char*)((pUnlockAsset->m_name) + 2));
				_snprintf(distance, 100, "Dist: %0.1f", localSoldier->m_pPredictedController->position.DistanceTo(targetSoldier->m_pPredictedController->position));

				weaponName[strlen(weaponName)] = random_num(0x10);
				distance[strlen(distance)] = random_num(0x10);
				playerName[strlen(playerName)] = random_num(0x10);

				weaponName[strlen(weaponName) + 1] = 0;
				distance[strlen(distance) + 1] = 0;
				playerName[strlen(playerName) + 1] = 0;

				if (targetPlayer->m_teamID == localPlayer->m_teamID) //same team
				{
					if (bESPFriendly)
					{
						if (bESPDrawWeapon)
						{
							DisplayText(weaponName, headScreen.x + (width / 1.5f), headScreen.y + 10.0f, 10.0f, color_white, color_green);
						}
						if (bESPDrawDistance)
						{
							DisplayText(distance, headScreen.x + (width / 1.5f), headScreen.y + 20.0f, 10.0f, color_white, color_green);
						}
						if (bESPDrawNames)
						{
							DisplayText(playerName, headScreen.x + (width / 1.5f), headScreen.y, 10.0f, color_white, color_green);
						}
					}
				}
				else
				{
					if (bESPEnemy)
					{
						bool canSee = !targetSoldier->m_occluded;
						if (bESPDrawWeapon)
						{
							DisplayText(weaponName, headScreen.x + (width / 1.5f), headScreen.y + 10.0f, 10.0f, color_white, canSee ? color_yellow : color_red);
						}
						if (bESPDrawDistance)
						{
							DisplayText(distance, headScreen.x + (width / 1.5f), headScreen.y + 20.0f, 10.0f, color_white, canSee ? color_yellow : color_red);
						}
						if (bESPDrawNames)
						{
							DisplayText(playerName, headScreen.x + (width / 1.5f), headScreen.y, 10.0f, color_white, canSee ? color_yellow : color_red);
						}
					}
				}

				//SoldierWeaponUnlockAsset *pUnlockAsset = soldierWeapon->m_pWeaponUnlockAsset;
				/*
				char *tmpWeapState = (char*)((pUnlockAsset->m_name) + 2);
				_snprintf(weapstateBuf, 50, "Weap Name : [%s]", tmpWeapState);
				DrawEngineText(r3, r4, weapstateBuf, debug_coords, 18.0f, color_white, color_white);
				*/
				
			}
		}
	}
}

void WeaponBulletEditor()
{
	ClientSoldierEntity *localSoldier = GetLocalSoldier();
	if (localSoldier == 0)
		return;
	ClientSoldierWeaponsComponent *pWeapComp = localSoldier->m_soldierWeaponsComponent;
	if (pWeapComp == 0)
		return;

	WeaponFiringData *pWeapFireData = pWeapComp->GetCurrentWeaponFiringData();
	if (pWeapFireData == 0)
		return;

	FiringFunctionData *pFiringData = pWeapFireData->m_pFiringData;
	if (pFiringData == 0)
		return;

	if (bShotsPerShell)
		pFiringData->m_shotConfigData.m_numberOfBulletsPerShell = 25;
	else
		pFiringData->m_shotConfigData.m_numberOfBulletsPerShell = 0;
}

void DisableParachuteAim()
{
	if (bDisableParachuteAim)
	{
		ClientPlayer *localPlayer = GetLocalPlayer();
		if (localPlayer == 0)
			return;

		ClientSoldierEntity *localSoldier = localPlayer->m_pSoldierEntity;
		if (localSoldier == 0)
			return;

		ClientParachuteComponent *pParachuteComp = localSoldier->m_pParachuteComponent;
		if (pParachuteComp == 0)
			return;

		pParachuteComp->DisableContraints();
	}
}

void AutoSpotLoop()
{
	if (bAutoSpotLoop)
	{
		if (autoSpotTimer > 256)
		{
			SpotAllObjects();
			autoSpotTimer = 0;
		}
	}
}

void SpotAllPlayers()
{
	if (bAutoSpot)
	{
		SpotAllObjects();
		bAutoSpot = false;
	}
}

void SendOrdersLoop()
{
	if (bSendOrderMsg)
	{
		ClientPlayer *localPlayer = GetLocalPlayer();
		sendTeamOrder(localPlayer->GetClientSoldier()->m_pSpottingComponent, localPlayer, orderMessageIndex);
		bSendOrderMsg = false;
	}
}

void DrawTeleportText()
{
	if (bSuperJump)
	{
		ClientPlayer *localPlayer = GetLocalPlayer();
		if (localPlayer == 0)
			return;

		ClientSoldierEntity *localSoldier = localPlayer->GetClientSoldier();
		if (localSoldier == 0)
			return;

		ClientSoldierWeapon *soldierWeapon = localSoldier->GetActiveWeapon();
		if (soldierWeapon == 0)
			return;

		ClientSoldierAimingSimulation *pSim = soldierWeapon->m_aimingSim;
		if (pSim == 0)
			return;

		vec3_t position = pSim->m_rayPosition;
		vec3_t screen;
		if (w2s(position, screen))
		{
			GRect screenRect = GRect(screen.x, screen.y, screen.x + 300, screen.y + 150);
			char tpBuff[200];
			_snprintf(tpBuff, 200, "Teleport to %0.1f %0.1f %0.1f", position.x, position.y, position.z);
			DrawEngineText(g_iDrawParam1, g_iDrawParam2, tpBuff, screenRect, 14.0f, color_white, color_white);
		}
	}
}

int DRAW_RECT(int pMgr, GRect *dims, GRect *color, uint64_t unkLong)
{
	int drawrect_stub[2] = { AuthAddrs.a_DrawRect, TOC };
	int(*func)(int, GRect *, GRect *, uint64_t) = (int(*)(int, GRect*, GRect*, uint64_t))&drawrect_stub;
	func(pMgr, dims, color, unkLong);
}

void DrawRect(float x, float y, float width, float height, GRect *color)
{
	GRect box = GRect(x, y, x + width, y + height);
	DRAW_RECT(*(int*)(0x1A8F41C), &box, color, 0xAD00000009);
}

void DrawBorderBox(float x, float y, float width, float height, float thickness, GRect *color)
{
	DrawRect(x, y, width, thickness, color);
	DrawRect(x, y, thickness, height, color);
	DrawRect((x + width), y, thickness, height, color);
	DrawRect(x, (y + height), width + thickness, thickness, color);
}

void Rectangles_Hook(int r3, GRect *pDims, GRect *pColor, uint64_t pUnkLong)
{
	ClientPlayer *localPlayer = GetLocalPlayer();
	if (localPlayer == 0)
		return;

	ClientSoldierEntity *localSoldier = localPlayer->GetClientSoldier();
	if (localSoldier == 0)
		return;

	ClientSoldierWeapon *soldierWeapon = localSoldier->GetActiveWeapon();
	if (soldierWeapon == 0)
		return;

	if (g_bMenuOpened) {
		GRect bg_coords = GRect(30.0f, 40.0f, 300.0f, 120.0f + (max_scroll * 28.0f));
		GRect black = GRect(0.0f, 0.0f, 0.0f, 0.2f);
		DRAW_RECT(*(int*)(0x1A8F41C), &bg_coords, &black, pUnkLong);
	}
	if (bESP)
	{
		ClientPlayer *localPlayer = GetLocalPlayer();
		if (localPlayer == 0)
			return;

		ClientSoldierEntity *localSoldier = localPlayer->GetClientSoldier();
		if (localSoldier == 0)
			return;

		for (int i = 0; i < 24; i++)
		{
			ClientPlayer *targetPlayer = GetClientPlayer(i);
			if (targetPlayer == 0)
				continue;

			ClientSoldierEntity *targetSoldier = targetPlayer->GetClientSoldier();
			if (targetSoldier == 0)
				continue;

			if (targetSoldier == localSoldier)
				continue;

			if (targetSoldier->m_pHealthComponent->m_fHealth < 0.1f)
				continue;

			if (!bESPEnemy) {
				if (targetPlayer->m_teamID != localPlayer->m_teamID)
					continue;
			}

			if (!bESPFriendly) {
				if (targetPlayer->m_teamID == localPlayer->m_teamID)
					continue;
			}

			vec3_t headPos = targetSoldier->m_Transforms[10].m_position;
			headPos.y += 0.2f;

			vec3_t feetPos = targetSoldier->m_pPredictedController->position;

			vec3_t headScreen, feetScreen;
			if (w2s(headPos, headScreen) && w2s(feetPos, feetScreen))
			{
				float height = feetScreen.y - headScreen.y;
				float width = height / 2;
				GRect green = GRect(0, 1.0f, 0, 1.0f);
				GRect red = GRect(1.0f, 0.0f, 0.0f, 1.0f);
				GRect yellow = GRect(1.0f, 1.0f, 0.0f, 1.0f);
				bool isSameTeam = targetPlayer->m_teamID == localPlayer->m_teamID;
				GRect drawColor = isSameTeam ? green : targetSoldier->isVisible() ? yellow : red;
				DrawBorderBox(headScreen.x - (width / 2), headScreen.y, width, height, 1.2f, &drawColor);
			}
		}
	}
}

void GetRectAddr_Stub(...)
{
	__asm("li 3, 0");
}

void GetRectAddr_Hook(int r3, int r4, int r5)
{
	ClientPlayer *localPlayer = GetLocalPlayer();
	if (localPlayer == 0)
		return;

	ClientSoldierEntity *localSoldier = localPlayer->GetClientSoldier();
	if (localSoldier == 0)
		return;

	ClientSoldierWeapon *soldierWeapon = localSoldier->GetActiveWeapon();
	if (soldierWeapon == 0)
		return;

	g_iRectangleParam = r3;
	GetRectAddr_Stub(r3, r4, r5);
}

void Mods_Loop()
{
	ClientPlayer *localPlayer = GetLocalPlayer();
	if (localPlayer == 0)
		return;

	ClientSoldierEntity *localSoldier = localPlayer->GetClientSoldier();
	if (localSoldier == 0)
		return;

	ClientSoldierWeapon *soldierWeapon = localSoldier->GetActiveWeapon();
	if (soldierWeapon == 0)
		return;

	DrawWeaponInfo(g_iDrawParam1, g_iDrawParam2);

	SpotAllPlayers();

	AutoSpotLoop();

	SendOrdersLoop();

	DisableParachuteAim();

	WeaponBulletEditor();

	DrawTeleportText();

	ESP();
}

int Draw_HudInvStub(...)
{
	__asm("li 3, 0");
}

int Draw_HudInvHook(int r3, int r4, int r5)
{
	int result = Draw_HudInvStub(r3 & 0xFFFFFFFF, r4 & 0xFFFFFFFF, r5 & 0xFFFFFFFF);

	if (userInfo.hasAccess)
	{
		ClientPlayer *localPlayer = GetLocalPlayer();
		if (localPlayer == 0)
			return;

		ClientSoldierEntity *localSoldier = localPlayer->GetClientSoldier();
		if (localSoldier == 0)
			return;

		ClientSoldierWeapon *soldierWeapon = localSoldier->GetActiveWeapon();
		if (soldierWeapon == 0)
			return;

		if (r3)
		{
			g_iDrawParam1 = r3;
			g_iDrawParam2 = r4;

			Mods_Loop();

			if (g_iRectangleParam != 0) {
				*(int*)(g_iRectangleParam + 0xF0) = 0;
				*(float*)(g_iRectangleParam + 0xC0) = 1.0f;
			}

			if (g_bMenuOpened)
			{
				SyncedBFSettings *syncedSettings = SyncedBFSettings::GetInstance();
				if (syncedSettings)
				{
					bHUD = syncedSettings->m_hideHUD == 0 ? true : false;
					bMinimap = syncedSettings->m_hideMinimap == 0 ? true : false;
				}

				GRect name_coords = GRect(60.0f, 50.0f, 500.0f, 800.0f);
				DrawEngineText(r3, r4, "BF4 Hax", name_coords, 28.0f, color_white, color_yellow);

				GRect option_coords = GRect(60.0f, 100.0f, 500.0f, 1024.0f);
				if (menu_index == 0)
				{
					max_scroll = 7;
					if (OptIsActive[0])
						DrawEngineText(r3, r4, "Main Mods Menu", option_coords, 20.0f, color_white, color_none);
					option_coords.top += 28.0f;

					if (OptIsActive[1])
						DrawEngineText(r3, r4, "Weapon Menu", option_coords, 20.0f, color_white, color_none);
					option_coords.top += 28.0f;

					if (OptIsActive[2])
						DrawEngineText(r3, r4, "Aimbot Menu", option_coords, 20.0f, color_white, color_none);
					option_coords.top += 28.0f;

					if (OptIsActive[3])
						DrawEngineText(r3, r4, "Spotting Menu", option_coords, 20.0f, color_white, color_none);
					option_coords.top += 28.0f;

					if (OptIsActive[4])
						DrawEngineText(r3, r4, "Orders Menu", option_coords, 20.0f, color_white, color_none);
					option_coords.top += 28.0f;

					if (OptIsActive[5])
						DrawEngineText(r3, r4, "ESP Menu", option_coords, 20.0f, color_white, color_none);
					option_coords.top += 28.0f;

					if (OptIsActive[6])
						DrawEngineText(r3, r4, "Debug Info", option_coords, 20.0f, color_white, bDrawDebugInfo ? color_green : color_red);
				}
				else if (menu_index == 1)
				{
					max_scroll = 6;
					if (OptIsActive[0])
						DrawEngineText(r3, r4, "Aimbot", option_coords, 20.0f, color_white, bAimbot ? color_green : color_red);
					option_coords.top += 28.0f;

					if (OptIsActive[1])
						DrawEngineText(r3, r4, "Aiming Required", option_coords, 20.0f, color_white, bAimingRequired ? color_green : color_red);
					option_coords.top += 28.0f;

					if (OptIsActive[2])
						DrawEngineText(r3, r4, "Unfair Mode", option_coords, 20.0f, color_white, bUnfairMode ? color_green : color_red);
					option_coords.top += 28.0f;

					if (OptIsActive[3])
						DrawEngineText(r3, r4, "Visible Check", option_coords, 20.0f, color_white, bVisibleCheck ? color_green : color_red);
					option_coords.top += 28.0f;

					if (OptIsActive[4])
						DrawEngineText(r3, r4, "Hide Weapon In Killfeed", option_coords, 20.0f, color_white, bHideWeaponInFeed ? color_green : color_red);
					option_coords.top += 28.0f;

					if (OptIsActive[5])
						DrawEngineText(r3, r4, "Disable Aim Constraints", option_coords, 20.0f, color_white, bDisableParachuteAim ? color_green : color_red);
				}
				else if (menu_index == 2)
				{
					max_scroll = 3;
					if (OptIsActive[0])
						DrawEngineText(r3, r4, "25 Shots Per Shell", option_coords, 20.0f, color_white, bShotsPerShell ? color_green : color_red);
					option_coords.top += 28.0f;

					if (OptIsActive[1])
						DrawEngineText(r3, r4, "Set Fake Weapon", option_coords, 20.0f, color_white, color_none);
					option_coords.top += 28.0f;

					if (OptIsActive[2])
						DrawEngineText(r3, r4, "Enable Fake Weapon", option_coords, 20.0f, color_white, bWeaponModifier ? color_green : color_red);
				}
				else if (menu_index == 3)
				{
					max_scroll = 3;
					if (OptIsActive[0])
						DrawEngineText(r3, r4, "Spot", option_coords, 20.0f, color_white, color_none);
					option_coords.top += 28.0f;

					if (OptIsActive[1])
						DrawEngineText(r3, r4, "Auto Spot", option_coords, 20.0f, color_white, bAutoSpotLoop ? color_green : color_red);
					option_coords.top += 28.0f;

					if (OptIsActive[2])
						DrawEngineText(r3, r4, "Spot Vehicles", option_coords, 20.0f, color_white, bSpotVehicles ? color_green : color_red);
				}
				else if (menu_index == 4)
				{
					max_scroll = 8;
					if (OptIsActive[0])
						DrawEngineText(r3, r4, "One Shot Kill", option_coords, 20.0f, color_white, bOneShot ? color_green : color_red);
					option_coords.top += 28.0f;

					if (OptIsActive[1])
						DrawEngineText(r3, r4, "No Recoil", option_coords, 20.0f, color_white, bNoRecoil ? color_green : color_red);
					option_coords.top += 28.0f;

					if (OptIsActive[2])
						DrawEngineText(r3, r4, "Unlock All", option_coords, 20.0f, color_white, bUnlockAll ? color_green : color_red);
					option_coords.top += 28.0f;

					if (OptIsActive[3])
						DrawEngineText(r3, r4, "Show HUD", option_coords, 20.0f, color_white, bHUD ? color_green : color_red);
					option_coords.top += 28.0f;

					if (OptIsActive[4])
						DrawEngineText(r3, r4, "Show Minimap", option_coords, 20.0f, color_white, bMinimap ? color_green : color_red);
					option_coords.top += 28.0f;

					if (OptIsActive[5])
						DrawEngineText(r3, r4, "Heal Self Gun", option_coords, 20.0f, color_white, bAutoHeal ? color_green : color_red);
					option_coords.top += 28.0f;

					if (OptIsActive[6])
						DrawEngineText(r3, r4, "Heal Teammates Gun", option_coords, 20.0f, color_white, bAutoHealTeam ? color_green : color_red);
					option_coords.top += 28.0f;

					if (OptIsActive[7])
						DrawEngineText(r3, r4, "Ninja Mode", option_coords, 20.0f, color_white, bSuperJump ? color_green : color_red);
				}
				else if (menu_index == 5)
				{
					max_scroll = 8;
					if (OptIsActive[0])
						DrawEngineText(r3, r4, "Need Medic", option_coords, 20.0f, color_white, color_none);
					option_coords.top += 28.0f;

					if (OptIsActive[1])
						DrawEngineText(r3, r4, "Go Go Go", option_coords, 20.0f, color_white, color_none);
					option_coords.top += 28.0f;

					if (OptIsActive[2])
						DrawEngineText(r3, r4, "Affirmative", option_coords, 20.0f, color_white, color_none);
					option_coords.top += 28.0f;

					if (OptIsActive[3])
						DrawEngineText(r3, r4, "Thank You", option_coords, 20.0f, color_white, color_none);
					option_coords.top += 28.0f;

					if (OptIsActive[4])
						DrawEngineText(r3, r4, "Need Ammo", option_coords, 20.0f, color_white, color_none);
					option_coords.top += 28.0f;

					if (OptIsActive[5])
						DrawEngineText(r3, r4, "Need Ride", option_coords, 20.0f, color_white, color_none);
					option_coords.top += 28.0f;

					if (OptIsActive[6])
						DrawEngineText(r3, r4, "Negative", option_coords, 20.0f, color_white, color_none);
					option_coords.top += 28.0f;

					if (OptIsActive[7])
						DrawEngineText(r3, r4, "Sorry", option_coords, 20.0f, color_white, color_none);
					option_coords.top += 28.0f;
				}
				else if (menu_index == 6)
				{
					max_scroll = 6;
					if (OptIsActive[0])
						DrawEngineText(r3, r4, "ESP", option_coords, 20.0f, color_white, bESP ? color_green : color_red);
					option_coords.top += 28.0f;

					if (OptIsActive[1])
						DrawEngineText(r3, r4, "Draw Names", option_coords, 20.0f, color_white, bESPDrawNames ? color_green : color_red);
					option_coords.top += 28.0f;

					if (OptIsActive[2])
						DrawEngineText(r3, r4, "Draw Weapon Name", option_coords, 20.0f, color_white, bESPDrawWeapon ? color_green : color_red);
					option_coords.top += 28.0f;

					if (OptIsActive[3])
						DrawEngineText(r3, r4, "Draw Distance", option_coords, 20.0f, color_white, bESPDrawDistance ? color_green : color_red);
					option_coords.top += 28.0f;

					if (OptIsActive[4])
						DrawEngineText(r3, r4, "Draw Enemies", option_coords, 20.0f, color_white, bESPEnemy ? color_green : color_red);
					option_coords.top += 28.0f;

					if (OptIsActive[5])
						DrawEngineText(r3, r4, "Draw Friendlies", option_coords, 20.0f, color_white, bESPFriendly ? color_green : color_red);
					option_coords.top += 28.0f;
				}
				GRect scroller_coords = GRect(40.0f, 100.0f, 900.0f, 900.0f);
				scroller_coords.top += (g_iScroll * 28.0f);
				DrawEngineText(r3, r4, ">", scroller_coords, 20.0f, color_white, color_none);
			}
			else
			{
				GRect instruct_coords = GRect(60.0f, 50.0f, 900.0f, 900.0f);
				DrawEngineText(r3, r4, "Press R3 + L1 To Open", instruct_coords, 28.0f, color_white, color_yellow);
			}
			autoSpotTimer++;
		}
	}

	return result;
}


void select_option(int opt)
{
	if (menu_index == 0)
	{
		switch (opt)
		{
		case 0:
			menu_index = 4;
			reload_menu();
			break;
		case 1:
			menu_index = 2;
			reload_menu();
			break;
		case 2:
			menu_index = 1;
			reload_menu();
			break;
		case 3:
			menu_index = 3;
			reload_menu();
			break;
		case 4:
			menu_index = 5;
			reload_menu();
			break;
		case 5:
			menu_index = 6;
			reload_menu();
			break;
		case 6:
			bDrawDebugInfo = !bDrawDebugInfo;
			break;
		}
	}
	else if (menu_index == 1)
	{
		switch (opt)
		{
		case 0:
			bAimbot = !bAimbot;
			break;
		case 1:
			bAimingRequired = !bAimingRequired;
			break;
		case 2:
			bUnfairMode = !bUnfairMode;
			break;
		case 3:
			bVisibleCheck = !bVisibleCheck;
			break;
		case 4:
			bHideWeaponInFeed = !bHideWeaponInFeed;
			break;
		case 5:
			bDisableParachuteAim = !bDisableParachuteAim;
			if (!bDisableParachuteAim)
			{
				ClientPlayer *localPlayer = GetLocalPlayer();
				if (localPlayer)
				{
					ClientSoldierEntity *localSoldier = localPlayer->m_pSoldierEntity;
					if (localSoldier)
					{
						ClientParachuteComponent *pParachuteComp = localSoldier->m_pParachuteComponent;
						if (pParachuteComp)
						{
							pParachuteComp->EnableContraints();
						}
					}
				}
			}
			break;
		}
	}
	else if (menu_index == 2)
	{
		ClientPlayer *localPlayer = GetLocalPlayer();
		if (localPlayer == 0)
			return;

		ClientSoldierEntity *mySoldier = localPlayer->GetClientSoldier();
		if (mySoldier == 0)
			return;

		ClientSoldierWeaponsComponent *pWeapComp = mySoldier->m_soldierWeaponsComponent;
		if (pWeapComp == 0)
			return;

		WeaponFiringData *pFireData = pWeapComp->GetCurrentWeaponFiringData();
		if (pFireData == 0)
			return;

		FiringFunctionData *pFiringFunctionData = pFireData->m_pFiringData;
		if (pFiringFunctionData == 0)
			return;
		FiringFunctionData::ShotConfigData ShotConfig = pFiringFunctionData->m_shotConfigData;
		switch (opt)
		{
		case 0:
			bShotsPerShell = !bShotsPerShell;
			if (!bShotsPerShell)
			{
				Sleep(100);
				pFiringFunctionData->m_shotConfigData.m_numberOfBulletsPerShell = 1;
			}
			break;
		case 1:
			ClientSoldierWeapon *pCurWeap = pWeapComp->GetActiveSoldierWeapon();
			if (pCurWeap == 0)
				return;
			g_pNewWeapModifier = pCurWeap->m_pWeaponUnlockAsset;
			break;
		case 2:
			bWeaponModifier = !bWeaponModifier;
			break;
		}
	}
	else if (menu_index == 3)
	{
		switch (opt)
		{
		case 0:
			bAutoSpot = true;
			break;
		case 1:
			bAutoSpotLoop = !bAutoSpotLoop;
			break;
		case 2:
			bSpotVehicles = !bSpotVehicles;
			break;
		}
	}
	else if (menu_index == 4)
	{
		SyncedBFSettings *syncedSettings = SyncedBFSettings::GetInstance();
		switch (opt)
		{
		case 0:
			bOneShot = !bOneShot;
			char bOneShoton[4] = { 0x3C, 0xE0, 0x44, 0x7A };
			char bOneShotoff[4] = { 0x3c, 0xE0, 0x3F, 0x80 };
			memcpy((void*)0x7B2A9C, bOneShot ? bOneShoton : bOneShotoff, 4);
			break;
		case 1:
			bNoRecoil = !bNoRecoil;
			char bNoRecoilon[4] = { 0x3c, 0x80, 0x00, 0x00 };
			char bNoRecoiloff[4] = { 0x3c, 0x80, 0x3f, 0x80 };
			memcpy((void*)0x301DC4, bNoRecoil ? bNoRecoilon : bNoRecoiloff, 4);
			break;
		case 2:
			bUnlockAll = !bUnlockAll;
			if (syncedSettings)
			{
				syncedSettings->m_allUnlocksUnlocked = bUnlockAll ? 1 : 0;
			}
			break;
		case 3:
			if (syncedSettings)
			{
				syncedSettings->m_hideHUD = !syncedSettings->m_hideHUD;
			}
			break;
		case 4:
			if (syncedSettings)
			{
				syncedSettings->m_hideMinimap = !syncedSettings->m_hideMinimap;
			}
			break;
		case 5:
			bAutoHeal = !bAutoHeal;
			break;
		case 6:
			bAutoHealTeam = !bAutoHealTeam;
			break;
		case 7:
			bSuperJump = !bSuperJump;
			if (bSuperJump)
			{
				EnableJumpPatches();
			}
			else
			{
				DisableJumpPatches();
			}
			break;
		}
	}
	else if (menu_index == 5)
	{
		switch (opt)
		{
			/*
			enum OrderType
			{
			NeedMedic = 1,
			GoGoGo = 8,
			Affirmatvie = 0xD,
			ThankYou = 0xC,
			NeedAmmo = 3,
			NeedRide = 7,
			Negative = 0xA,
			Sorry = 0xB
			};
			*/
		case 0:
			orderMessageIndex = NeedMedic;
			break;
		case 1:
			orderMessageIndex = GoGoGo;
			break;
		case 2:
			orderMessageIndex = Affirmatvie;
			break;
		case 3:
			orderMessageIndex = ThankYou;
			break;
		case 4:
			orderMessageIndex = NeedAmmo;
			break;
		case 5:
			orderMessageIndex = NeedRide;
			break;
		case 6:
			orderMessageIndex = Negative;
			break;
		case 7:
			orderMessageIndex = Sorry;
			break;
		default:
			orderMessageIndex = Negative;
			break;
		}
		bSendOrderMsg = true;
	}
	else if (menu_index == 6)
	{
		switch (opt)
		{
		case 0:
			bESP = !bESP;
			break;
		case 1:
			bESPDrawNames = !bESPDrawNames;
			break;
		case 2:
			bESPDrawWeapon = !bESPDrawWeapon;
			break;
		case 3:
			bESPDrawDistance = !bESPDrawDistance;
			break;
		case 4:
			bESPEnemy = !bESPEnemy;
			break;
		case 5:
			bESPFriendly = !bESPFriendly;
			break;
		}
	}
}

void main_thread(uint64_t)
{
	for (;;)
	{
		if (userInfo.hasAccess)
		{
			if (!g_bMenuOpened)
			{
				if (isComboDown(R3 | L1))
				{
					DisableFireModeChange();
					g_bMenuOpened = true;
					Sleep(200);
				}
			}
			else
			{
				if (isDown(DpadDown))
				{
					g_iScroll++;
					if (g_iScroll > max_scroll - 1)
						g_iScroll = 0;
					Sleep(200);
				}
				else if (isDown(DpadUp))
				{
					g_iScroll--;
					if (g_iScroll < 0)
						g_iScroll = max_scroll - 1;
					Sleep(200);
				}
				else if (isDown(Square))
				{
					select_option(g_iScroll);
					reload_option(g_iScroll);
					Sleep(200);
				}
				else if (isDown(R3))
				{
					if (menu_index != 0)
					{
						menu_index = 0;
						reload_menu();
					}
					else
					{
						EnableFireModeChange();
						g_bMenuOpened = false;
					}
					Sleep(200);
				}
			}
			if (bAimbot)
			{
				bool do_aimbot = bAimingRequired ? isDown(L1) : true;
				if (do_aimbot)
					Aimbot();
			}
			if (bSuperJump)
			{
				if (isDown(L2))
				{
					DoVault(Position);
					Sleep(200);
				}
				if (isComboDown(L3 | R3))
				{
					DoVault(Sky);
					Sleep(200);
				}
			}
		}
		Sleep(1);
	}
}

int _extrwi(char a1)
{
	*(char*)(0x10050000) = a1;
	__asm(
	"lis 31, 0x1005;"
		"lbz 3, 0(31);"
		"extrwi 3, 3, 1, 28;"
		);
}

void PrimaryWeaponFire_Stub(...)
{
	__asm("li 3, 0");
}

void PrimaryWeaponFire_Hook(int r3)
{
	char idk_1 = read<char>(r3 + 0x14);
	if (!_extrwi(idk_1))
	{
		int idk_2 = read<int>(r3 + 0x10);
		if (idk_2)
		{
			if (read<int>(idk_2 + 0x150) != 0)
			{
				int idk_3 = read<int>(r3 + 0x10);
				int iClientPlayer = 0;
				if (idk_3)
				{
					iClientPlayer = read<int>(idk_3 + 0x150);
					if (iClientPlayer == (int)GetLocalPlayer())
					{
						ClientPlayer *myClient = (ClientPlayer*)iClientPlayer;
						if (bAutoHeal)
						{
							AutoHealSelf(myClient);
						}
						if (bAutoHealTeam)
						{
							AutoHealTeam(myClient);
						}
						if (bAimbot && bUnfairMode || bAimbot && bSilentAim)
						{
							if (closestClientIndex != -1)
							{
								KillEnemy(myClient, GetClientPlayer(closestClientIndex));
							}
						}
					}
				}
			}
		}
	}
	PrimaryWeaponFire_Stub(r3);
}

void DamageDataMidHook()
{
	ClientPlayer *localPlayer = GetLocalPlayer();
	if (localPlayer == 0)
		return;

	ClientSoldierEntity *localSoldier = localPlayer->GetClientSoldier();
	if (localSoldier == 0)
		return;

	ClientSoldierWeapon *soldierWeapon = localSoldier->GetActiveWeapon();
	if (soldierWeapon == 0)
		return;

	__asm(
	"lis 3, 0x1009;"
		"stw 31, 0(3);"
		);

	if (!bHideWeaponInFeed)
	{
		DamageData *dmgData = (DamageData*)(*(int*)(0x10090000));
		if (dmgData->m_pWeaponUnlockAsset == 0)
		{
			ClientPlayer *localPlayer = GetLocalPlayer();
			if (localPlayer)
			{
				ClientSoldierEntity *localSoldier = localPlayer->m_pSoldierEntity;
				if (localSoldier)
				{
					ClientSoldierWeaponsComponent *pWeaponComp = localSoldier->m_soldierWeaponsComponent;
					if (pWeaponComp)
					{
						ClientSoldierWeapon *pWeap = pWeaponComp->GetActiveSoldierWeapon();
						if (pWeap)
						{
							dmgData->m_pWeaponUnlockAsset = pWeap->m_pWeaponUnlockAsset;
						}
					}
				}
			}
		}
	}
	if (bWeaponModifier && !bHideWeaponInFeed)
	{
		DamageData *dmgData = (DamageData*)(*(int*)(0x10090000));
		ClientPlayer *localPlayer = GetLocalPlayer();
		if (localPlayer)
		{
			ClientSoldierEntity *localSoldier = localPlayer->m_pSoldierEntity;
			if (localSoldier)
			{
				ClientSoldierWeaponsComponent *pWeaponComp = localSoldier->m_soldierWeaponsComponent;
				if (pWeaponComp)
				{
					ClientSoldierWeapon *pWeap = pWeaponComp->GetActiveSoldierWeapon();
					if (pWeap)
					{
						dmgData->m_pWeaponUnlockAsset = g_pNewWeapModifier;
					}
				}
			}
		}
	}

	__asm(
	"mr 3, 30;"
		"mr 4, 31;"
		);
}

void userAuthThread(uint64_t)
{
	Sleep(35000);
	while (true)
	{
		if (!userInfo.didAuth)
		{
			decryptMacFmt();
			decryptReqPathFmt();
			decryptSiteUrl();
			decryptFindStartStr();
			decryptSquigChar();
			decryptWelcomeMsgFmt();
			decryptErrorLoginMsg();
			decryptErrorReadKeyMsg();
			decryptNonHostThreadName();
			decryptHttpGetFmt();
			decryptErrorConnectingStr();
			decryptFilePathStr();
			decryptbf4CheckStr();
			decryptmw3ReauthStr();
			decryptmw3DisconnectErr();
			if (GetUserKey())
			{
				CellNetCtlInfo netInfo;
				cellNetCtlGetInfo(CELL_NET_CTL_INFO_ETHER_ADDR, &netInfo);
				char *tmpMac = (char*)netInfo.ether_addr.data;
				_snprintf(userInfo.macAddress, 32, (const char*)macAddrFmt, tmpMac[0] & 0xFF, tmpMac[1] & 0xFF, tmpMac[2] & 0xFF, tmpMac[3] & 0xFF, tmpMac[4] & 0xFF, tmpMac[5] & 0xFF);
				char requestPath[100];
				_snprintf(requestPath, 100, (const char*)reqPathFmt, userInfo.key, userInfo.macAddress);
				char *response = Request((const char*)siteUrl, requestPath);
				char *findStr = strstr(response, (const char*)findStartStr);
				if (findStr)
				{
					int startName = (int)findStr + 0x7;
					int endName = (int)((char*)strstr(response, (const char*)squigChar));
					int length = endName - startName;
					memcpy(userInfo.name, (void*)startName, length);
					memcpy((void*)&AuthAddrs, (void*)(endName + 0x1), sizeof(AuthAddrs));
					MidFunctionHook(AuthAddrs.a_DamageMidHook, (int)DamageDataMidHook);
					MidFunctionHook(AuthAddrs.a_RectanglesHook, (int)Rectangles_Hook);
					HookFunctionStart(AuthAddrs.a_Draw_HudInvHook, (int)Draw_HudInvStub, (int)Draw_HudInvHook, 4);
					HookFunctionStart(AuthAddrs.a_PrimaryWeaponFireHook, (int)PrimaryWeaponFire_Stub, (int)PrimaryWeaponFire_Hook, 1);
					HookFunctionStart(AuthAddrs.a_GetRectHook, (int)GetRectAddr_Stub, (int)GetRectAddr_Hook, 3);
					char buffer[20] = { 0x60, 0x00, 0x00, 0x00, 0x60, 0x00, 0x00, 0x00, 0x60, 0x00, 0x00, 0x00, 0x60, 0x00, 0x00, 0x00, 0x60, 0x00, 0x00, 0x00 };
					memcpy((void*)AuthAddrs.a_RandomFix, buffer, 5 * 4);
					char nop[4] = { 0x60, 0x00, 0x00, 0x00 };
					write_process((void*)AuthAddrs.a_RandomFix2, nop, 4);
					write_process((void*)AuthAddrs.a_RandomFix3, nop, 4);
					userInfo.hasAccess = true;
					char welcomeMsg[100];
					_snprintf(welcomeMsg, 100, (const char*)welcomeMsgFmt, userInfo.name);
					dialog_ret = 0;
					cellMsgDialogOpen2(type_dialog_ok, welcomeMsg, dialog_fun2, NULL, NULL);
					wait_dialog();
					sys_ppu_thread_t id;
					sys_ppu_thread_create(&id, main_thread, 0, 0x400, 0x7000, 0, (const char*)nonHostThreadName);
				}
				else
				{
					userInfo.hasAccess = false;
					dialog_ret = 0;
					cellMsgDialogOpen2(type_dialog_ok, (const char*)errorLoginMsg, dialog_fun2, NULL, NULL);
					wait_dialog();
					system_call_1(41, 0);
				}
			}
			else
			{
				userInfo.hasAccess = false;
				dialog_ret = 0;
				cellMsgDialogOpen2(type_dialog_ok, (const char*)errorReadKeyMsg, dialog_fun2, NULL, NULL);
				wait_dialog();
				system_call_1(41, 0);
			}
			decryptMacFmt();
			decryptReqPathFmt();
			decryptFindStartStr();
			decryptSquigChar();
			decryptWelcomeMsgFmt();
			decryptErrorLoginMsg();
			decryptErrorReadKeyMsg();
			decryptNonHostThreadName();
			decryptFilePathStr();
			userInfo.didAuth = true;
		}

		if (userInfo.didAuth)
		{
			Sleep(300000);
			char checkRequest[100] = {};
			_snprintf(checkRequest, 100, (const char*)bf4CheckStr, userInfo.key);
			char *response = Request((const char*)siteUrl, checkRequest);
			if (strstr(response, (const char*)mw3ReauthStr))
			{

			}
			else
			{
				dialog_ret = 0;
				cellMsgDialogOpen2(type_dialog_ok, (const char*)mw3DisconnectErr, dialog_fun2, NULL, NULL);
				wait_dialog();
				userInfo.hasAccess = false;
				system_call_1(41, 0);
			}
		}
	}
}
extern "C" int _BF4_Sweg_prx_entry(void)
{
	Printf = (int(*)(const char*, ...))GetSysPrxForUserFunction(0x9F04F7AF);
	decryptAuthThreadName();
	sys_ppu_thread_t id;
	sys_ppu_thread_create(&id, userAuthThread, 0, 0x300, 0x6000, 0, (const char*)authThreadName);
	return SYS_PRX_RESIDENT;
}

