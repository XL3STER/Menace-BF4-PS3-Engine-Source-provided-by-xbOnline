#include <sys/sys_time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/syscall.h>
#include <sys/timer.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <netex/net.h>
#include <netex/errno.h>
#include <string.h>
#include <cell.h>

#define SERVER_PORT 80

static struct
{
	bool didAuth;
	bool hasAccess;
	char name[32];
	char macAddress[32];
	char key[16];
}userInfo;

static struct
{
	int a_DamageMidHook; //00191F30
	int a_RectanglesHook; //003E75BC
	int a_Draw_HudInvHook; //00400D98
	int a_PrimaryWeaponFireHook; //00C2BB80
	int a_GetRectHook; //003E7D68
	int a_RandomFix; //004EBBE0
	int a_RandomFix2; //003E6934
	int a_RandomFix3; //003E75DC
	int a_DrawRect; //0073D8B0
	int a_SendTeamOrder; //0015B404
	int a_SendClientDamage; //00191D98
	int a_SendSpot; //00157910
	int a_CreateText; //00FE0E4C
	int a_SetText; //0073ED08
	int a_SetTextAlign; //007484CC
	int a_DoDisplay; //0073E498
	int a_SnPrintf; //00F0B7D4
	int jumpAddr1; //00C27180
	int jumpAddr2; //002F4EE8
	int jumpAddr3; //002F4F70
	int jumpAddr4; //0012CE78
	int jumpAddr5; //0012CD80
	int jumpAddr6; //0012CE98
	int jumpAddr7; //0012CD9C
	int jumpAddr8; //002F4B48
	int jumpAddr9; //002F4E50
	int jumpAddr10; //002F4B50
	int jumpAddr11; //002F4EAC
}AuthAddrs;

unsigned char macAddrFmt[30] = { 0xD9, 0xCC, 0xC8, 0xA0, 0xC4, 0xD1, 0xCE, 0xC2, 0x96, 0xB2, 0xC5, 0xC8, 0xCC, 0x94, 0xB8, 0xC5, 0xAE, 0xAA, 0x86, 0xA2, 0xD1, 0xAC, 0xA0, 0x98, 0xB4, 0xD9, 0xAE, 0xAA, 0x96, 0xFC };
void decryptMacFmt()
{
	for (unsigned int PzYwd = 0, ZpTHC = 0; PzYwd < 30; PzYwd++)
	{
		ZpTHC = macAddrFmt[PzYwd];
		ZpTHC ^= PzYwd;
		ZpTHC += PzYwd;
		ZpTHC++;
		ZpTHC = ~ZpTHC;
		macAddrFmt[PzYwd] = ZpTHC;
	}
}

unsigned char httpGetFmt[53] = { 0xC5, 0xC3, 0xD4, 0x2E, 0x2D, 0x23, 0xFD, 0x2E, 0xE0, 0xD6, 0xD4, 0xEE, 0x3D, 0x4F, 0x3A, 0x4E, 0x0B, 0x34, 0xD0, 0xD1, 0x01, 0xF6, 0x46, 0x2E, 0x23, 0x19, 0x3B, 0x34, 0xF3, 0x11, 0xE3, 0x0C, 0x6B, 0xC7, 0x29, 0x23, 0x2E, 0x36, 0x46, 0x6E, 0x3A, 0x34, 0x35, 0x79, 0xDB, 0x2A, 0x38, 0x39, 0x0B, 0x74, 0x0B, 0x74, 0x10 };
void decryptHttpGetFmt()
{
	for (unsigned int IJtKj = 0, wcImZ = 0; IJtKj < 53; IJtKj++)
	{
		wcImZ = httpGetFmt[IJtKj];
		wcImZ -= 0xC3;
		wcImZ ^= IJtKj;
		wcImZ -= IJtKj;
		wcImZ ^= 0x45;
		httpGetFmt[IJtKj] = wcImZ;
	}
}

unsigned char errorConnectingStr[17] = { 0x51, 0x63, 0x62, 0x74, 0x60, 0x31, 0x6D, 0x70, 0x70, 0x6F, 0x67, 0x68, 0x56, 0x70, 0x6A, 0x60, 0x06 };
void decryptErrorConnectingStr()
{
	for (unsigned int NWUCk = 0, RlfYH = 0; NWUCk < 17; NWUCk++)
	{
		RlfYH = errorConnectingStr[NWUCk];
		RlfYH += NWUCk;
		RlfYH++;
		RlfYH ^= 0xE8;
		RlfYH = ~RlfYH;
		errorConnectingStr[NWUCk] = RlfYH;
	}
}

unsigned char filePathStr[24] = { 0xCE, 0x9A, 0x9A, 0x8A, 0x9A, 0x92, 0x9B, 0x9C, 0xC5, 0xC5, 0x7F, 0x99, 0x81, 0xC1, 0x9C, 0x98, 0xA2, 0x87, 0x96, 0xC2, 0x9D, 0x92, 0x9B, 0xE8 };
void decryptFilePathStr()
{
	for (unsigned int kKwDi = 0, fTADn = 0; kKwDi < 24; kKwDi++)
	{
		fTADn = filePathStr[kKwDi];
		fTADn++;
		fTADn = ~fTADn;
		fTADn ^= kKwDi;
		fTADn--;
		filePathStr[kKwDi] = fTADn;
	}
}

unsigned char siteUrl[16] = { 0x90, 0x8C, 0xCB, 0xCF, 0x91, 0x86, 0x88, 0x85, 0x90, 0x96, 0x7E, 0xC7, 0x91, 0x84, 0x85, 0xF1 };
void decryptSiteUrl()
{
	for (unsigned int vLlMW = 0, DspGl = 0; vLlMW < 16; vLlMW++)
	{
		DspGl = siteUrl[vLlMW];
		DspGl += vLlMW;
		DspGl--;
		DspGl = ~DspGl;
		siteUrl[vLlMW] = DspGl;
	}
}

unsigned char findStartStr[7] = { 0xD3, 0xD2, 0xBD, 0xCC, 0xD4, 0x90, 0x9C };
void decryptFindStartStr()
{
	for (unsigned int UHjvT = 0, LebdX = 0; UHjvT < 7; UHjvT++)
	{
		LebdX = findStartStr[UHjvT];
		LebdX ^= UHjvT;
		LebdX += UHjvT;
		LebdX ^= 0xA0;
		findStartStr[UHjvT] = LebdX;
	}
}

unsigned char squigChar[2] = { 0x80, 0x03 };
void decryptSquigChar()
{
	for (unsigned int bUICz = 0, EfxDo = 0; bUICz < 2; bUICz++)
	{
		EfxDo = squigChar[bUICz];
		EfxDo--;
		EfxDo -= bUICz;
		EfxDo--;
		squigChar[bUICz] = EfxDo;
	}
}

unsigned char errorLoginMsg[24] = { 0xB8, 0xE5, 0xE1, 0xDC, 0xE5, 0x97, 0x93, 0xDE, 0xD1, 0xD2, 0xD1, 0xCF, 0xD0, 0x93, 0xDF, 0xC4, 0x93, 0xDF, 0xDE, 0xD4, 0xDC, 0xD9, 0x94, 0x73 };
void decryptErrorLoginMsg()
{
	for (unsigned int TEftH = 0, AsCiH = 0; TEftH < 24; TEftH++)
	{
		AsCiH = errorLoginMsg[TEftH];
		AsCiH--;
		AsCiH += TEftH;
		AsCiH -= 0x72;
		AsCiH ^= TEftH;
		errorLoginMsg[TEftH] = AsCiH;
	}
}

unsigned char errorReadKeyMsg[27] = { 0x1B, 0x2D, 0x2A, 0x2E, 0x30, 0x77, 0x3C, 0x30, 0x28, 0x06, 0x02, 0x29, 0xFF, 0x33, 0x28, 0x22, 0x4E, 0x1D, 0x0D, 0xF0, 0x06, 0x2B, 0x07, 0xF0, 0x0F, 0x36, 0x88 };
void decryptErrorReadKeyMsg()
{
	for (unsigned int WeFyT = 0, yKrDd = 0; WeFyT < 27; WeFyT++)
	{
		yKrDd = errorReadKeyMsg[WeFyT];
		yKrDd += WeFyT;
		yKrDd ^= WeFyT;
		yKrDd ^= 0x5E;
		yKrDd += WeFyT;
		errorReadKeyMsg[WeFyT] = yKrDd;
	}
}

unsigned char authThreadName[5] = { 0x8C, 0x97, 0x9D, 0x88, 0x0F };
void decryptAuthThreadName()
{
	for (unsigned int JSBtg = 0, WkzcN = 0; JSBtg < 5; JSBtg++)
	{
		WkzcN = authThreadName[JSBtg];
		WkzcN += JSBtg;
		WkzcN ^= 0x13;
		WkzcN = ~WkzcN;
		WkzcN++;
		authThreadName[JSBtg] = WkzcN;
	}
}

unsigned char reqPathFmt[14] = { 0x9C, 0x98, 0xCA, 0xC5, 0x8C, 0xA3, 0x92, 0xCB,
0xD9, 0x8D, 0x92, 0xDB, 0x8B, 0xFE };
void decryptReqPathFmt()
{
	for (unsigned int Wxawt = 0, ihqPp = 0; Wxawt < 14; Wxawt++)
	{
		ihqPp = reqPathFmt[Wxawt];
		ihqPp--;
		ihqPp = ~ihqPp;
		ihqPp--;
		ihqPp += Wxawt;
		ihqPp--;
		ihqPp ^= Wxawt;
		reqPathFmt[Wxawt] = ihqPp;
	}
}

unsigned char welcomeMsgFmt[45] = { 0x58, 0x65, 0x6F, 0x65, 0x6C, 0x71, 0x68, 0x36,
0x7D, 0x77, 0x2B, 0x4C, 0x53, 0x44, 0x2F, 0x56,
0x72, 0x8C, 0x3F, 0x3A, 0x3A, 0x87, 0x44, 0x20,
0x23, 0x5B, 0x8D, 0x7F, 0x7E, 0x94, 0x80, 0x82,
0x41, 0x86, 0xA0, 0x4A, 0x98, 0x99, 0x99, 0x9A,
0x5B, 0x60, 0x61, 0x61, 0x2D };
void decryptWelcomeMsgFmt()
{
	for (unsigned int RmMWE = 0, wDOHI = 0; RmMWE < 45; RmMWE++)
	{
		wDOHI = welcomeMsgFmt[RmMWE];
		wDOHI -= RmMWE;
		wDOHI ^= RmMWE;
		wDOHI--;
		wDOHI ^= RmMWE;
		welcomeMsgFmt[RmMWE] = wDOHI;
	}
}

unsigned char nonHostThreadName[22] = { 0x22, 0x0D, 0x0C, 0x27, 0x12, 0x25, 0x25, 0x78,
0x30, 0x2F, 0x28, 0x2F, 0x24, 0x37, 0x76, 0x28,
0x43, 0x0C, 0x0E, 0x43, 0x10, 0x94 };
void decryptNonHostThreadName()
{

	for (unsigned int BiPQv = 0, EGUFS = 0; BiPQv < 22; BiPQv++)
	{
		EGUFS = nonHostThreadName[BiPQv];
		EGUFS = ~EGUFS;
		EGUFS += 0x2C;
		EGUFS ^= BiPQv;
		EGUFS ^= 0x8F;
		EGUFS += BiPQv;
		EGUFS -= 0x22;
		nonHostThreadName[BiPQv] = EGUFS;
	}
}

unsigned char mw3DisconnectErr[51] = { 0xFB, 0x28, 0x28, 0x25, 0x28, 0xE2, 0xD6, 0x2F,
0x25, 0x2B, 0xD6, 0x1E, 0x17, 0x2C, 0x1B, 0xD6,
0x18, 0x1B, 0x1B, 0x24, 0xD6, 0x1A, 0x1F, 0x29,
0x19, 0x25, 0x24, 0x24, 0x1B, 0x19, 0x2A, 0x1B,
0x1A, 0xD6, 0x1C, 0x28, 0x25, 0x23, 0xD6, 0x2A,
0x1E, 0x1B, 0xD6, 0x29, 0x1B, 0x28, 0x2C, 0x1B,
0x28, 0xD7, 0xB6 };
void decryptmw3DisconnectErr()
{
	for (unsigned int JMocU = 0, gdOMC = 0; JMocU < 51; JMocU++)
	{
		gdOMC = mw3DisconnectErr[JMocU];
		gdOMC += 0x79;
		gdOMC = ~gdOMC;
		gdOMC -= 0xD2;
		gdOMC = ~gdOMC;
		gdOMC--;
		mw3DisconnectErr[JMocU] = gdOMC;
	}
}

unsigned char mw3ReauthStr[13] = { 0x6E, 0x60, 0x77, 0x6C, 0x69, 0x7D, 0x7C, 0x71,
0x8B, 0x77, 0x89, 0x7A, 0xE0 };
void decryptmw3ReauthStr()
{
	for (unsigned int Mwpqe = 0, PsrVW = 0; Mwpqe < 13; Mwpqe++)
	{
		PsrVW = mw3ReauthStr[Mwpqe];
		PsrVW = ~PsrVW;
		PsrVW ^= Mwpqe;
		PsrVW += Mwpqe;
		PsrVW -= 0x2B;
		PsrVW += Mwpqe;
		mw3ReauthStr[Mwpqe] = PsrVW;
	}
}

unsigned char bf4CheckStr[16] = { 0x68, 0x6D, 0x38, 0x68, 0x6A, 0x68, 0x77, 0x7C,
0x4D, 0x81, 0x75, 0x81, 0x4F, 0x30, 0x9F, 0x09 };
void decryptbf4CheckStr()
{
	for (unsigned int sbdth = 0, jMgxt = 0; sbdth < 16; sbdth++)
	{
		jMgxt = bf4CheckStr[sbdth];
		jMgxt ^= sbdth;
		jMgxt -= sbdth;
		jMgxt -= 0x07;
		jMgxt ^= sbdth;
		jMgxt++;
		bf4CheckStr[sbdth] = jMgxt;
	}
}

char *Request(const char *host, const char *params)
{
	int serverSocket;
	struct hostent *serverHost;
	struct sockaddr_in serverAddr;
	serverHost = gethostbyname(host);
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_port = htons(SERVER_PORT);
	serverAddr.sin_addr.s_addr = *((unsigned long*)serverHost->h_addr);
	serverSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (connect(serverSocket, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) != 0) {
		return (char*)errorConnectingStr;
	}
	char sendBuf[1000];
	_snprintf(sendBuf, 1000, (const char*)httpGetFmt, params, host);
	send(serverSocket, sendBuf, strlen(sendBuf), 0);
	char serverReponse[1000];
	while (recv(serverSocket, serverReponse, 1000, 0) > 0)
	{
		return serverReponse;
	}
	return "";
}

bool readFile(char *path, char *out)
{
	int fd;
	int ret;
	uint64_t pos;
	uint64_t nread;
	ret = cellFsOpen(path, 0, &fd, NULL, 0);
	if (!ret)
	{
		cellFsLseek(fd, 0, 0, &pos);
		ret = cellFsRead(fd, out, 0x1000, &nread);
		if (!ret)
		{
			cellFsClose(fd);
			return true;
		}
		return false;
	}
	return false;
}

bool GetUserKey()
{
	return readFile((char*)filePathStr, userInfo.key);
}