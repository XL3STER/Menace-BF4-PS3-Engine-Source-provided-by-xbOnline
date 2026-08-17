#include <cellstatus.h>
#include <sys/prx.h>
#include <sys/ppu_thread.h>
#include <string.h>
#include <sys/memory.h>
#include <sys/timer.h>
#include <sys/process.h>

#define TOC						0x1A7B4F0

bool bSpotVehicles;

typedef struct GRect
{
	float left, top, right, bottom;
	GRect()
	{
		left = top = right = bottom = 0.0f;
	}
	GRect(float _left, float _top, float _right, float _bottom)
	{
		this->left = _left;
		this->top = _top;
		this->right = _right;
		this->bottom = _bottom;
	}
};

class WeakPtr
{
public:
	void*	m_pPtr;
};

class HealthComponent
{
public:
	char     _0x0000[0x10];
	float    m_fHealth; //0x10
	char     _0x0014[0xC];
	float    m_fHealth2; //0x20
};

class UpdatePoseResultData
{
public:
	
	enum BONES
	{
		BONE_HEAD = 104,
		BONE_NECK = 142,
		BONE_SPINE2 = 7,
		BONE_SPINE1 = 6,
		BONE_SPINE = 5,
		BONE_LEFTSHOULDER = 9,
		BONE_RIGHTSHOULDER = 109,
		BONE_LEFTELBOWROLL = 11,
		BONE_RIGHTELBOWROLL = 111,
		BONE_LEFTHAND = 15,
		BONE_RIGHTHAND = 115,
		BONE_LEFTKNEEROLL = 188,
		BONE_RIGHTKNEEROLL = 197,
		BONE_LEFTFOOT = 184,
		BONE_RIGHTFOOT = 198
	};

	class QuatTransform
	{
	public:
		vec3_t    m_transAndScale; //0x0
		char      _0x000C[0x4];
		vec3_t    m_rotation; //0x10
		int		  m_pad;
	};

	QuatTransform*    m_LocalTransform; //0x0
	QuatTransform*    m_WorldTransform; //0x4
	QuatTransform*    DB00147A; //0x8
	QuatTransform*    DB00147B; //0xC
	QuatTransform*    DB00147D; //0x10
	QuatTransform*    m_ActiveWorldTransforms; //0x14
	QuatTransform*    m_ActiveLocalTransforms; //0x18
	char              _0x001C[0x8];
	bool              m_validTransforms; //0x24
};

class ClientRagdollComponent
{
public:
	char _0x0000[0x4C];
	UpdatePoseResultData m_ragdollTransforms;
};

class ClientSoldierPrediction
{
public:
	char 						_0x0000[0x20];
	vec3_t 						position;
	char 						_0x002C[0x14];
	vec3_t 						velocity;
	char 						_0x004C[0x14];
	int 						inAir; //2 == onground, 0 == inair
	int 						groundType; //changes when on different materials
	char 						_0x0068[0x4];
	int 						stance1; //0 == stand, 1 == crouch, 2 == prone
	int 						stance2; //0 == stand, 1 == crouch, 2 == prone faster than stance1
};

class AimAssist
{
public:
	int m_data;
	char _0x0004[8];
	float m_yaw; //0xC
	float m_pitch; //0x10
};

class ClientSoldierAimingSimulation
{
public:
	int*          m_data; //0x0
	int*          m_environment; //0x4
	AimAssist*    m_fpsAimer; //0x8
	float         m_yaw; //0xC
	float         m_pitch; //0x10
	float         m_aimYawTimer; //0x14
	float         m_aimPitchTimer; //0x18
	vec2_t        m_sway; //0x1C
	char          _0x0024[0x44];
	float         m_zoomLevel; //0x68
	char          _0x006C[0xE4];
	vec3_t        m_rayPosition; //0x150
};

class ClientWeapon
{
public:
	char		_0x0000[0x10];
	int			m_pWeaponModifier; //0x10
};

class BulletEntityData
{
public:
	char     _0x0000[0xD8];
	float    m_gravity; //0xD8
	char     _0x00DC[0x20];
	float    m_startDamage; //0xFC
	float    m_endDamage; //0x100
	char     _0x0104[0x11];
	char     m_instantHit; //0x115
};

class FiringFunctionData
{
public:

	class ShotConfigData
	{
	public:
		vec3_t               m_initialPosition; //0x0
		char                 _0x000C[0x4];
		vec3_t               m_initialDirection; //0x10
		char                 _0x001C[0x4];
		vec3_t               m_initialSpeed; //0x20
		char                 _0x002C[0x4];
		vec3_t               m_initialDirectionScaleByPitch; //0x30
		char                 _0x003C[0x4];
		BulletEntityData*    m_projectileData; //0x40
		BulletEntityData*    m_secondaryProjectileData; //0x44
		char                 _0x0048[0x10];
		int                  m_numberOfBulletsPerShell; //0x58
		int                  m_numberOfBulletsPerShot; //0x5C
		int                  m_numberOfBulletsPerBurst; //0x60
	};

	char					_0x0000[0x50];
	ShotConfigData			m_shotConfigData; //0x50
};

class WeaponFiringData
{
public:
	char                   _0x0000[0x8];
	FiringFunctionData*    m_pFiringData; //0x8
};

class WeaponFiring
{
public:

	enum WeaponState
	{
		None = 0,
		Idle = 3,
		Shooting = 9,
		Reloading = 11,
		FinishReload = 12
	};

	enum FireMode
	{
		Auto = 0,
		Single = 1,
		Burst = 2
	};

	char                 _0x0000[0x94];
	WeaponFiringData*    m_pWeaponFiringData; //0x94
	char                 _0x0098[0xC];
	WeaponState          m_weaponState; //0xA4
	WeaponState          m_lastWeaponState; //0xA8
	WeaponState          m_nextWeaponState; //0xAC
	char                 _0x00B0[0x40];
	int                  m_ammoInClip; //0xF0
	int                  m_ammoInReserve; //0xF4
	char                 _0x00F8[0x14];
	FireMode             m_fireMode; //0x10C
};

class SoldierWeaponUnlockAsset
{
public:
	char     _0x0000[0x10];
	char*    m_name; //0x10
	char     _0x0014[0x2C];
	int      m_identifier; //0x40
	int      m_category; //0x44
};

class DamageData
{
public:
	char                         _0x0000[0x84];
	int                          m_victimId; //0x84
	int                          m_victimInstanceId; //0x88
	int                          m_inflictorPlayerId; //0x8C
	int                          m_hitType; //0x90
	SoldierWeaponUnlockAsset*    m_pWeaponUnlockAsset; //0x94
};

class SoldierWeaponData
{
public:
	char                 _0x0000[0x64];
	WeaponFiringData*    m_pFiringData; //0x64
};

class ClientSoldierWeapon
{
public:
	char                              _0x0000[0x18];
	SoldierWeaponData*                m_pSoldierWeaponData; //0x18
	char                              _0x001C[0x2418];
	SoldierWeaponUnlockAsset*         m_pWeaponUnlockAsset; //0x2434
	char                              _0x2438[0x9C];
	ClientSoldierAimingSimulation*    m_aimingSim; //0x24D4
	char                              _0x24D8[0xC];
	ClientWeapon*                     m_pClientWeapon; //0x24E4
	char                              _0x24E8[0xC];
	WeaponFiring*                     m_pWeaponFiring; //0x24F4
};

class ClientSoldierWeaponsComponent
{
public:

	class WeaponHandler
	{
	public:
		ClientSoldierWeapon *m_WeaponList[7];
	};

	enum WeaponSlot
	{
		M_PRIMARY = 0,
		M_SECONDARY = 1,
		M_GADGET = 2,
		M_GRENADE = 6,
		M_KNIFE = 7
	};

	char              _0x0000[0x510];
	WeaponHandler*    m_weaponHandler; //0x510
	char              _0x0514[0x100];
	WeaponSlot        m_activeSlot; //0x614
	WeaponSlot		  m_lastActiveSlot; //0x618
	WeaponSlot		  m_lastActiveWeaponSlot; //0x61C
	char              _0x0620[0x264];
	float             m_timeSinceLastShot; //0x884

	ClientSoldierWeapon *GetActiveSoldierWeapon()
	{
		if (!m_weaponHandler)
			return NULL;
		if (m_activeSlot == 0xFFFFFFFF)
			return NULL;
		return m_weaponHandler->m_WeaponList[m_activeSlot];
	}
	WeaponFiringData *GetCurrentWeaponFiringData()
	{
		ClientSoldierWeapon *currentWeap = GetActiveSoldierWeapon();
		if (currentWeap == 0)
			return NULL;
		SoldierWeaponData *pWeapData = currentWeap->m_pSoldierWeaponData;
		if (pWeapData == 0)
			return NULL;
		WeaponFiringData *pWeapFireData = pWeapData->m_pFiringData;
		if (pWeapFireData == 0)
			return NULL;
		return pWeapFireData;
	}
	int GetSlot()
	{
		return m_activeSlot;
	}
};

class ClientSpottingComponent
{
public:

};

class VaultComponentData
{
public:
	char     _0x0000[0x54];
	float    m_StartHeightMax; //0x54
	float    m_StartHeightMin; //0x58
};

class ClientVaultComponent
{
public:
	char                   _0x0000[0xC0];
	VaultComponentData*    m_pVaultData; //0xC0
	char                   _0x00C4[0xFC];
	float                  m_VaultHeight; //0x1C0
	float                  m_Unk1; //0x1C4
	float                  m_Unk2; //0x1C8
	float                  m_Unk3; //0x1CC
	vec3_t                 m_vaultCoords; //0x1D0
	char                   _0x01DC[0x4];
	int                    m_VaultState; //0x1E0
};

class ClientParachuteComponent
{
public:

	class AimingConstraints
	{
	public:
		float m_MinYaw; //0x0  
		float m_MaxYaw; //0x4  
		float m_MinPitch; //0x8  
		float m_MaxPitch; //0xC  
		float m_PitchOffset; //0x10  
		float m_YawOffset; //0x14  
		float m_MinYawDefault; //0x18  
		float m_MaxYawDefault; //0x1C  
	};

	char                  _0x0000[0x98];
	char                  m_isInParachute; //0x98
	char                  _0x0099[0x1B];
	AimingConstraints*    m_pAimingConstraints; //0xB4

	void DisableContraints()
	{
		if (!m_pAimingConstraints)
			return;
		m_pAimingConstraints->m_MinYaw = -180.0f;
		m_pAimingConstraints->m_MaxYaw = 180.0f;
		m_pAimingConstraints->m_MinPitch = -180.0f;
		m_pAimingConstraints->m_MaxPitch = 180.0f;
		m_pAimingConstraints->m_MinYawDefault = -180.0f;
		m_pAimingConstraints->m_MaxYawDefault = 180.0f;
	}
	void EnableContraints()
	{
		if (!m_pAimingConstraints)
			return;
		m_pAimingConstraints->m_MinYaw = -45.0f;
		m_pAimingConstraints->m_MaxYaw = 45.0f;
		m_pAimingConstraints->m_MinPitch = -85.0f;
		m_pAimingConstraints->m_MaxPitch = 70.0f;
		m_pAimingConstraints->m_MinYawDefault = -45.0f;
		m_pAimingConstraints->m_MaxYawDefault = 45.0f;
	}
};

class ClientMovementComponent
{
public:
	char               _0x0000[0x4];
	WeakPtr*		   m_pSoldier; //0x4
	int*               m_pMovementData; //0x8
	char               _0x000C[0x18];
	bool               m_isAnimationControlled;; //0x24
	char               _0x0025[0xB];
	vec3_t             m_oldAnimationPosition;; //0x30
	char               _0x003C[0x28];
	int*               m_pAntAnimComponent; //0x64
};

class ClientVehicleEntryListenerComponent
{
public:
	char      _0x0000[0x8];
	int*      m_pVehicleEntryListenerData; //0x8
	char      _0x000C[0x4];
	int*      m_pClientPlayerEntryComponent; //0x10
	char      _0x0014[0x11C];
	vec3_t    m_vehiclePosition; //0x130
	char      _0x013C[0x34];
	vec3_t    m_vehiclePosition2; //0x170
};

class ClientSoldierEntity
{
public:

	class BreathControlHandler
	{
	public:
		char 						_0x0000[0x18];
		float 						m_breathControlTimer; //0x18  
		float 						m_breathControlMultiplier; //0x001C 
		float 						m_breathControlPenaltyTimer; //0x0020  
		float 						m_breathControlpenaltyMultiplier; //0x0024  
		float						m_breathControlActive; //0x0028  
		float 						m_breathControlInput; //0x002C  
		float 						m_breathActive; //0x0030  
		int 						pad__0x0034;
		float 						m_Enabled; //0x0038  
	};

	class SprintInputHandler
	{
	public:
		int 						m_movingState; //1 == walking, 3 == sprinting
		char						_0x4[0xC];
	};

	class BoneTransform
	{
	public:
		vec3_t						m_position; //0x0
		char						_0x000C[0x34];
	};

	char                                    _0x0000[0xB8];
	HealthComponent*                        m_pHealthComponent; //0xB8
	char                                    _0x00BC[0x25C];
	ClientSoldierPrediction*                m_pPredictedController; //0x318
	char                                    _0x031C[0x28];
	float                                   m_authorativeYaw; //0x344
	float                                   m_authorativePitch; //0x348
	char                                    _0x034C[0x4];
	float                                   m_cachedPitch; //0x350
	int                                     m_clientSound; //0x354
	char                                    _0x0358[0x4];
	int                                     m_renderFlags; //0x35C
	char                                    _0x0360[0x58];
	ClientSoldierWeaponsComponent*          m_soldierWeaponsComponent; //0x3B8
	char                                    _0x03BC[0x4];
	ClientRagdollComponent*                 m_pRagdollComponent; //0x3C0
	BreathControlHandler*                   m_breathHandler; //0x3C4
	char                                    _0x03C8[0x8];
	SprintInputHandler*                     m_sprintInputHandler; //0x3D0
	char                                    _0x03D4[0x4];
	float                                   m_timeSinceSprinted; //0x3D8
	bool                                    m_sprinting; //0x3DC
	bool                                    m_occluded; //0x3DD
	char                                    _0x03DE[0x27];
	bool                                    m_inInFov; //0x405
	char                                    _0x0406[0x2D6];
	ClientParachuteComponent*               m_pParachuteComponent; //0x6DC
	char                                    _0x06E0[0x4C];
	ClientSpottingComponent*                m_pSpottingComponent; //0x72C
	char                                    _0x0730[0x7C];
	ClientVehicleEntryListenerComponent*    m_pVehicleEntryListener; //0x7AC
	char                                    _0x07B0[0x1C];
	ClientVaultComponent*                   m_pVaultComponent; //0x7CC
	char                                    _0x07D0[0xC];
	ClientMovementComponent*                m_pClientMovementComponent; //0x7DC
	char                                    _0x07E0[0x8D0];
	BoneTransform                           m_Transforms[25]; //0x10B0

	bool isVisible()
	{
		return !m_occluded;
	}

	ClientSoldierWeapon *GetActiveWeapon()
	{
		if (!m_soldierWeaponsComponent)
			return NULL;
		return m_soldierWeaponsComponent->GetActiveSoldierWeapon();
	}
};

/*
0xB8:HealthComponent*:m_pHealthComponent
0x318:ClientSoldierPrediction*:m_pPredictedController
0x344:float:m_authorativeYaw
0x348:float:m_authorativePitch
0x350:float:m_cachedPitch
0x354:int:m_clientSound
0x35C:int:m_renderFlags
0x3B8:ClientSoldierWeaponsComponent*:m_soldierWeaponsComponent
0x3C4:BreathControlHandler*:m_breathHandler
0x3D0:SprintInputHandler*:m_sprintInputHandler
0x3D8:float:m_timeSinceSprinted
0x3DC:bool:m_sprinting
0x3DD:bool:m_occluded
0x405:bool:m_inInFov
0x6DC:ClientParachuteComponent*:m_pParachuteComponent
0x72C:ClientSpottingComponent*:m_pSpottingComponent
0x7CC:ClientVaultComponent*:m_pVaultComponent
0x7DC:ClientMovementComponent*:m_pClientMovementComponent
0x10B0:BoneTransform<0x40>[25]:m_Transforms
*/

class VehicleEntityData
{
public:
	char     _0x0000[0xB8];
	char*    m_vehicleName; //0xB8
	char     _0x00BC[0x34];
	char*    m_fullVehicleName; //0xF0
	char     _0x00F4[0xDC];
	char*    m_debugName; //0x1D0
};

class ClientVehicleEntity
{
public:
	char                  _0x0000[0x18];
	VehicleEntityData*    m_pEntityData; //0x18
	char                  _0x001C[0x1064];
	vec3_t                m_position; //0x1080
};

class ClientPlayer
{
public:
	char                    _0x0000[0x28];
	char                    m_name[14]; //0x28
	char                    _0x0036[0xE1E];
	int                     m_teamID; //0xE54
	char                    _0x0E58[0x90];
	ClientVehicleEntity*    m_pAttachedControllable; //0xEE8
	char                    _0x0EEC[0x4];
	ClientSoldierEntity*    m_pSoldierEntity; //0xEF0

	ClientSoldierEntity *GetClientSoldier()
	{
		if (m_pSoldierEntity)
			return m_pSoldierEntity;
		return NULL;
	}

	bool isInVehicle()
	{
		return m_pAttachedControllable != 0;
	}

	ClientVehicleEntity *GetVehicleEntity()
	{
		if (isInVehicle())
			return (ClientVehicleEntity*)m_pAttachedControllable;
	}
};

class ClientPlayerManager
{
public:
	char _0x0000[0x178];
	ClientPlayer*		m_pLocalPlayer;
	ClientPlayer**		m_ppPlayers;

	ClientPlayer* GetPlayerById(unsigned int id)
	{
		if (id < 24)
			return this->m_ppPlayers[id];
		return NULL;
	}
};

class ClientGameContext
{
public:
	char _0x0000[0xC];
	ClientPlayerManager *m_pPlayerManager;

	static ClientGameContext* GetInstance()
	{
		return *(ClientGameContext**)(0x1C15F80);
	}
};

class RenderView
{
public:
	char _0x0000[0x420];
	Matrix m_viewProj; //0x420
};

class GameRenderer
{
public:
	char           _0x0000[0x24];
	int            GameRenderSettings; //0x24
	char           _0x0028[0x8];
	RenderView*    m_pRenderView; //0x30

	static GameRenderer* GetInstance()
	{
		return *(GameRenderer**)(0x1A8F3AC);
	}
};

class SyncedBFSettings
{
public:
	char    _0x0000[0x38];
	char    m_allUnlocksUnlocked; //0x38
	char    m_hideMinimap; //0x39
	char    m_hideHUD; //0x3A

	static SyncedBFSettings *GetInstance()
	{
		return *(SyncedBFSettings**)(0x1ADBEDC);
	}
};

int UNK_func_2(int r3, int r4, int r5)
{
	opd_s stub = { AuthAddrs.a_SetTextAlign, TOC };
	int(*func)(int, int, int) = (int(*)(int, int, int))&stub;
	func(r3, r4, r5);
}

int Text_SetText(int pComp, char *text, int unk)
{
	opd_s stub_5 = { AuthAddrs.a_SetText, TOC };
	int(*func)(int, char *, int) = (int(*)(int, char*, int))&stub_5;
	func(pComp, text, unk);
}

int DoDisplay(int pManager, int pComp, GRect *rect, float size)
{
	opd_s stub_6 = { AuthAddrs.a_DoDisplay, TOC };
	int(*func)(int, int, GRect *, float) = (int(*)(int, int, GRect*, float))&stub_6;
	func(pManager, pComp, rect, size);
}

int ceil_stub[2] = { 0xCE8148, TOC };
float(*_ceil)(float f) = (float(*)(float))&ceil_stub;

struct GColor
{
	float red;
	float green;
	float blue;
	float pad;
	float alpha;
};

struct UIElementTextFilterGlow
{
	int                         m_vftp; //0x0
	char                        _0x0004[0x4];
	float                       X; //0x8
	float                       Y; //0xC
	GColor                      m_color; //0x10
	char                        _0x0024[0xC];
	float                       m_glowStrength; //0x30
	char                        _0x0034[0x1];
	char                        m_hideObject; //0x35
	char                        m_fineBlur; //0x36
	char                        m_unkGlow; //0x37
	UIElementTextFilterGlow*    m_pSelfPtr; //0x38
};

struct UIElementFontDefinition
{
	int                         m_vftp; //0x0
	char                        _0x0004[0x4];
	char*                       m_fontSize; //0x8
	float                       m_scale; //0xC
	GColor                      m_color; //0x10
	char                        _0x0024[0xC];
	float                       m_letterSpacing; //0x30
	float                       m_rowSpacing; //0x34
	UIElementTextFilterGlow*    m_weakPtrGlowFilter; //0x38
};

struct UIElementFontStyle
{
	int                         m_vftp; //0x0
	char                        _0x0004[0x4];
	char*                       m_fontName; //0x8
	UIElementFontDefinition*    m_pFontDef; //0xC
};

UIElementFontStyle *MakeTextStyle(char *fontName, char *fontSize, vec2_t glowSize, float glowStrength)
{
	int startAddr = 0x10045000;
	UIElementFontStyle *fontStyle = (UIElementFontStyle*)(startAddr);
	UIElementFontDefinition *fontDef = (UIElementFontDefinition*)(startAddr + 0x30);
	UIElementTextFilterGlow *textGlow = (UIElementTextFilterGlow*)(startAddr + 0x80);

	textGlow->m_vftp = 0x16CD178;
	textGlow->X = glowSize.x;
	textGlow->Y = glowSize.y;
	textGlow->m_glowStrength = glowStrength;
	textGlow->m_pSelfPtr = textGlow;

	fontDef->m_vftp = 0x16CD190;//0x880FF5F0
	fontDef->m_fontSize = fontSize;
	fontDef->m_weakPtrGlowFilter = (UIElementTextFilterGlow*)&textGlow->m_pSelfPtr;

	fontStyle->m_vftp = 0x16CD1A8;//0x880FFC00
	fontStyle->m_fontName = fontName;
	fontStyle->m_pFontDef = fontDef;
	return fontStyle;
}

//struct text_style
//{
//	char _0x0[0x3C];
//	float scale; //0x3C
//	float color_r; //0x40
//	float color_g; //0x44
//	float color_b; //0x48
//	int color_unk; //0x4C
//	float color_a; //0x50
//	char _0x54[0x34];
//	float glow_size_width; //0x88
//	float glow_size_height; //0x8C
//	float glow_r; //0x90
//	float glow_g; //0x94
//	float glow_b; //0x98
//	float glow_unk; //0x9C
//	float glow_a; //0xA0
//	char _0xA4[0xC];
//	float glow_intensity; //0xB0
//};


ClientPlayer *GetClientPlayer(unsigned int index)
{
	ClientGameContext *pGameContext = ClientGameContext::GetInstance();
	if (pGameContext == 0)
		return NULL;

	ClientPlayerManager *pPlayerManager = pGameContext->m_pPlayerManager;
	if (pPlayerManager == 0)
		return NULL;

	return pPlayerManager->m_ppPlayers[index];
}

ClientPlayer *GetLocalPlayer()
{
	ClientGameContext *pGameContext = ClientGameContext::GetInstance();
	if (pGameContext == 0)
		return NULL;

	ClientPlayerManager *pPlayerManager = pGameContext->m_pPlayerManager;
	if (pPlayerManager == 0)
		return NULL;

	return pPlayerManager->m_pLocalPlayer;
}

ClientSoldierEntity *GetLocalSoldier()
{
	ClientPlayer *localPlayer = GetLocalPlayer();
	if (localPlayer == 0)
		return NULL;
	ClientSoldierEntity *localSoldier = localPlayer->GetClientSoldier();
	if (localSoldier == 0)
		return NULL;
	return localSoldier;
}

void AimCorrection(vec3_t *inVec, vec3_t enemyVelo, vec3_t myVelo, float Distance, float BulletSpeed, float Gravity)
{
	float m_time = Distance / fabs(BulletSpeed);
	float m_grav = fabs(Gravity);
	*inVec = *inVec + (enemyVelo * m_time);
	inVec->y += 0.3f * m_grav * m_time * m_time;
}

void DoAimCorrection(ClientSoldierEntity *mySoldier, ClientSoldierEntity *enemySoldier, vec3_t &enemyVec)
{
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
	BulletEntityData *pProjData = ShotConfig.m_projectileData;
	if (pProjData == 0)
		return;

	float Gravity = pProjData->m_gravity;
	float Bulletspeed = ShotConfig.m_initialSpeed.z;

	AimCorrection(&enemyVec, enemySoldier->m_pPredictedController->velocity, mySoldier->m_pPredictedController->velocity, mySoldier->m_pPredictedController->position.DistanceTo(enemySoldier->m_pPredictedController->position), Bulletspeed, Gravity);
}

struct ClientDamageInfo
{
	int                               vfptr; //0x0
	char                              _0x0004[0x1C];
	vec3_t                            direction; //0x20
	char                              _0x002C[0x3C];
	int                               m_unk1; //0x68
	char                              _0x006C[0x20];
	char                              m_unk2; //0x8C
	char                              _0x008D[0xB];
	int                               *m_ptrMyClientPlayer; //0x98
};

struct spotmsg_t
{
	int start;
	int end;
	int struct_start;
	int unk;
	int componentsToSpot[24];
	int count;
};

int sendSpottingMessage(ClientSpottingComponent *spottingComponent, ClientPlayer *spottingPlayer, int spotType, spotmsg_t *controllablesToSpot, int unk)
{
	opd_s spot_stub = { AuthAddrs.a_SendSpot, TOC };
	int(*func)(ClientSpottingComponent *, ClientPlayer *, int , spotmsg_t *, int) = (int(*)(ClientSpottingComponent*, ClientPlayer*, int, spotmsg_t*, int))&spot_stub;
	func(spottingComponent, spottingPlayer, spotType, controllablesToSpot, unk);
}

void push_component_to_spot(spotmsg_t *spotmsg, int comp)
{
	spotmsg->componentsToSpot[spotmsg->count] = comp;
	spotmsg->count++;
}

void clear_components_from_spot(spotmsg_t *spotmsg)
{
	spotmsg->start = 0;
	spotmsg->end = 0;
	spotmsg->struct_start = 0;
	spotmsg->unk = 0;
	char buff[96] = {};
	Memcpy((void*)&spotmsg->componentsToSpot, buff, 96);
	spotmsg->count = 0;
}

int playerWeakPtrs[24];
void SpotAllObjects()
{
	spotmsg_t *spot = (spotmsg_t*)0x10055000;
	clear_components_from_spot(spot);
	spot->start = 0x10055010;
	spot->struct_start = 0x10055000;
	spot->unk = 0;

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

		if (!bSpotVehicles)
		{
			if (pEnemyPlayer->isInVehicle())
				continue;
		}

		playerWeakPtrs[i] = (int)pEnemySoldier;
		int *pointerToDword = &playerWeakPtrs[i];
		spot->end = 0x10055010 + (spot->count * 4);
		push_component_to_spot(spot, (int)pointerToDword);
	}
	if (spot->count != 0)
	{
		sendSpottingMessage(pLocalSoldier->m_pSpottingComponent, pLocalPlayer, 1, spot, 0);
		sendSpottingMessage(pLocalSoldier->m_pSpottingComponent, pLocalPlayer, 2, spot, 0);
		sendSpottingMessage(pLocalSoldier->m_pSpottingComponent, pLocalPlayer, 3, spot, 0);
	}
}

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

int sendTeamOrder(ClientSpottingComponent *spottingComp, ClientPlayer *playerThatOrders, OrderType orderType)
{
	opd_s sendorder_stub = { AuthAddrs.a_SendTeamOrder, TOC };
	int(*func)(ClientSpottingComponent *, ClientPlayer *, OrderType) = (int(*)(ClientSpottingComponent*, ClientPlayer*, OrderType))&sendorder_stub;
	func(spottingComp, playerThatOrders, orderType);
}

int sendClientDamageMessage(HealthComponent *healthComp, char damageId, ClientDamageInfo *dmgmsg, int empty, ClientPlayer *targetPlayer, int empty1, float damage)
{
	opd_s dmg_stub = { AuthAddrs.a_SendClientDamage, TOC };
	int(*func)(HealthComponent *, char, ClientDamageInfo *, int, ClientPlayer *, int, float) = (int(*)(HealthComponent*, char, ClientDamageInfo*, int, ClientPlayer*, int, float))&dmg_stub;
	func(healthComp, damageId, dmgmsg, empty, targetPlayer, empty1, damage);
}

char GetDamageID()
{
	int r3 = *(int*)(0x1C15F80);
	int r29 = *(int*)(r3 + 0x10);
	int sub_ret1 = *(int*)(r29);
	int sub_ret2 = *(int*)(r29 + 4);
	sub_ret2 <<= 1;
	r29 = sub_ret1 + sub_ret2;
	return (char)r29 & 0x3F;
}

void AutoHealSelf(ClientPlayer *cShooter)
{
	ClientDamageInfo *damage = (ClientDamageInfo*)0x10060000;
	damage->m_ptrMyClientPlayer = (int*)0x10065000;
	damage->vfptr = 0x16D0668;
	damage->m_unk1 = 0xA1A18000;
	damage->m_unk2 = 0x8;
	damage->m_ptrMyClientPlayer[0] = (int)cShooter;
	char damageID = GetDamageID();
	sendClientDamageMessage(cShooter->m_pSoldierEntity->m_pHealthComponent, damageID, damage, 0, cShooter, 0, -100.0f);
}

void AutoHealTeam(ClientPlayer *cShooter)
{
	for (int i = 0; i < 24; i++)
	{
		ClientPlayer *targetPlayer = GetClientPlayer(i);
		if ((int)targetPlayer != 0)
		{
			if (targetPlayer->m_teamID == cShooter->m_teamID)
			{
				if (targetPlayer->m_pSoldierEntity)
				{
					if (targetPlayer->m_pSoldierEntity->m_pHealthComponent->m_fHealth > 0.1f)
					{
						ClientDamageInfo *damage = (ClientDamageInfo*)0x10060000;
						damage->m_ptrMyClientPlayer = (int*)0x10065000;
						damage->vfptr = 0x16D0668;
						damage->m_unk1 = 0xA1A18000;
						damage->m_unk2 = 0x8;
						damage->m_ptrMyClientPlayer[0] = (int)cShooter;
						char damageID = GetDamageID();
						sendClientDamageMessage(targetPlayer->m_pSoldierEntity->m_pHealthComponent, damageID, damage, 0, targetPlayer, 0, -100.0f);
					}
				}
			}
		}
	}
}

void KillEnemy(ClientPlayer *cShooter, ClientPlayer *target)
{
	if ((int)target != 0)
	{
		if (target->m_pSoldierEntity)
		{
			if (target->m_pSoldierEntity->m_pHealthComponent->m_fHealth > 0.1f)
			{
				ClientDamageInfo *damage = (ClientDamageInfo*)0x10070000;
				damage->m_ptrMyClientPlayer = (int*)0x10075000;
				damage->vfptr = 0x16D0668;
				damage->m_unk1 = 0xA1A18000;
				damage->m_unk2 = 0x8;
				damage->m_ptrMyClientPlayer[0] = (int)cShooter;
				char damageID = GetDamageID();
				sendClientDamageMessage(target->m_pSoldierEntity->m_pHealthComponent, damageID, damage, 0, target, 0, 100.0f);
			}
		}
	}
}

void WallHack_Enemies()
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

		pEnemySoldier->m_renderFlags = 0x20000000;
	}
}

void WallHack_Friendly()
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

		if (pEnemyPlayer->m_teamID != pLocalPlayer->m_teamID)
			continue;

		pEnemySoldier->m_renderFlags = 0x20000000;
	}
}

bool w2s(vec3_t targetVec, vec3_t &out)
{
	GameRenderer *gamerenderer = GameRenderer::GetInstance();
	RenderView *renderView = gamerenderer->m_pRenderView;

	Matrix pViewProj = renderView->m_viewProj;
	//loadMatrix((int)renderView + 0x420, 4, 4);

	float width = 1280.0f;
	float height = 720.0f;

	float w = pViewProj(0, 3) * targetVec.x +
		pViewProj(1, 3) * targetVec.y +
		pViewProj(2, 3) * targetVec.z +
		pViewProj(3, 3);
	if (w < 0.19)
	{
		return false;
	}
	float x =
		pViewProj(0, 0) * targetVec.x +
		pViewProj(1, 0) * targetVec.y +
		pViewProj(2, 0) * targetVec.z +
		pViewProj(3, 0);
	float y =
		pViewProj(0, 1) * targetVec.x +
		pViewProj(1, 1) * targetVec.y +
		pViewProj(2, 1) * targetVec.z +
		pViewProj(3, 1);

	out.x = (width*0.5) + (width*0.5) * x / w;
	out.y = (height*0.5) - (height*0.5) * y / w;
	out.z = w;
	return true;
}

bool GetBone(ClientSoldierEntity *pEnt, vec3_t &out, UpdatePoseResultData::BONES BoneId)
{
	if (pEnt == 0)
		return;

	ClientRagdollComponent *pRag = pEnt->m_pRagdollComponent;
	if (pRag == 0)
		return;

	UpdatePoseResultData PoseResult = pRag->m_ragdollTransforms;
	UpdatePoseResultData::QuatTransform* pQuat = PoseResult.m_ActiveLocalTransforms;
	if (pQuat == 0)
		return;

	vec3_t temp = pQuat[BoneId].m_transAndScale;

	out.x = temp.x;
	out.y = temp.y;
	out.z = temp.z;
	return true;
}