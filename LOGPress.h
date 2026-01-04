
static struct key_s
{
	bool bPressed;
	DWORD dwStartTime;
}

Press[256];

BOOL IsKeyPressed(int Key, DWORD dwTimeOut)
{
	if (HIWORD(GetKeyState(Key)))
	{
		if (!Press[Key].bPressed || (Press[Key].dwStartTime && (Press[Key].dwStartTime + dwTimeOut) <= GetTickCount()))
		{
			Press[Key].bPressed = TRUE;
			if (dwTimeOut > NULL)
				Press[Key].dwStartTime = GetTickCount();
			return TRUE;
		}
	}
	else
		Press[Key].bPressed = FALSE;
	return FALSE;
	
}
/*-------------------------------------------------------------------------------------------------------------------*/
DWORD xMakePTR(BYTE *MemoryTarget, DWORD FunctionTarget)
{
	DWORD dwOldProtect,dwBkup;
	DWORD dwRetn = *(DWORD*)(MemoryTarget);

	VirtualProtect(MemoryTarget, 4, PAGE_EXECUTE_READWRITE, &dwOldProtect);
	*((DWORD *)(MemoryTarget)) = FunctionTarget;
	VirtualProtect(MemoryTarget, 4, dwOldProtect, &dwBkup);
	return dwRetn;
}
/*********** GLOBAL STRUCT *************/
class pSetEndVector
{
public:
	D3DXVECTOR3 TargetVector;
	bool State;

	void SetTargetVector(D3DXVECTOR3 VecIn)
	{
		TargetVector = VecIn;
		State = true;
	}

	void Disable()
	{
		State = false;
	}

	DWORD GetSetEndVector(DWORD OrigSetLine)
	{
		if(State == true){
			return (DWORD)&TargetVector;
		}
		else return OrigSetLine;
	}
	pSetEndVector()
	{
		State = false;
		TargetVector.x = 0;
		TargetVector.y = 0;
		TargetVector.z = 0;
	}
};
/*-------------------------------------------------------------------------------------------------------------------*/
DWORD MakePTR(BYTE *MemoryTarget, DWORD FunctionTarget)
{
	DWORD dwOldProtect,dwBkup;
	DWORD dwRetn = *(DWORD*)(MemoryTarget);

	VirtualProtect(MemoryTarget, 4, PAGE_EXECUTE_READWRITE, &dwOldProtect);
	*((DWORD *)(MemoryTarget)) = FunctionTarget;
	VirtualProtect(MemoryTarget, 4, dwOldProtect, &dwBkup);
	return dwRetn;
}
/*-------------------------------------------------------------------------------------------------------------------*/
class sAddy
{
public:
	char Key[100];
	DWORD Value;
	sAddy(char* Key, DWORD Value)
	{
		strcpy(this->Key, Key);
		this->Value = Value;
	}
};
/*-------------------------------------------------------------------------------------------------------------------*/
enum AddyType
{
	ADDY_NORMAL = 0,
	ADDY_STRING = 1,
	ADDY_FUNCTION_GETCALL = 2,
	ADDY_FUNCTION_GETJMP = 3,
	ADDY_FUNCTION_FINDSTART = 4,
	ADDY_FUNCTION_FINDEND = 5,
	ADDY_FUNCTION_FINDNEXT = 6,
	ADDY_FUNCTION_FINDPREV = 7,
	ADDY_GET_VALUE = 8

};
/*-------------------------------------------------------------------------------------------------------------------*/
class cAddyEngine
{
private:
	vector<sAddy> AddyList;
	MODULEINFO GetModuleInfo ( LPCTSTR lpModuleName );
	DWORD FindPattern( DWORD rangeStart, DWORD rangeEnd, const char* pattern );
public:
	virtual sAddy* FindAddyByPattern(char* Key, char* ModuleName, char* Pattern);
	virtual sAddy* ParseAddyByOption(sAddy* Addy, enum AddyType, DWORD Align, DWORD AlignSize);
	virtual void AddAddyByValue(char* Key, DWORD Value);
	virtual void AddAddyByValue(char* Key, enum AddyType, DWORD Align, DWORD AlignSize, DWORD Value);
	virtual void AddAddyByPattern(char* Key, enum AddyType, DWORD Align, DWORD AlignSize, char* ModuleName, char* Pattern);

	virtual int GetAddySize();
	virtual sAddy* GetAddyByIndex(int Index);
	virtual sAddy* GetAddyByKey(char* Key);
	virtual DWORD GetAddyValueByKey(char* Key);
	
};
/*-------------------------------------------------------------------------------------------------------------------*/
cAddyEngine* AddyEngine = NULL;
/*-------------------------------------------------------------------------------------------------------------------*/
pSetEndVector *SetEndVector = NULL;
/*-------------------------------------------------------------------------------------------------------------------*/
class i3RenderContext;
class CGameContext;
class i3InputMouse;
class CGameFramework;
class CGameCharaBase;
class CGameCharaManager;
class CGameCharaWeaponContext;
class CGameChatBox;

/*-------------------------------------------------------------------------------------------------------------------*/
class GM;

struct CTeam
{
	BYTE iTeam;
};

class CDeathPlayer
{
public:
	BYTE Death[16];
};

DWORD d;

struct CHealth
{
	float CurHP;
};

struct CRank
{
	BYTE iRank;
};

struct CNames
{
    char szNames[33];
};

class GM
{
public:
	BYTE iRank;
	char _0x0001[15];
	WORD iHack;
};

class CLocalPlayerID
{
public:
    BYTE ID;
};

/*-------------------------------------------------------------------------------------------------------------------*/
//--------------------------------------------------------------------
IDirect3D9 * HookDirect3DCreate9(VOID)
{
    DWORD Base = (DWORD)LoadLibraryW(L"d3d9.dll");
 
    for(DWORD i = 0; i < 0x128000; i++ )
    {
      if ( (*(BYTE *)(Base+i+0x00))==0xC7
        && (*(BYTE *)(Base+i+0x01))==0x06
        && (*(BYTE *)(Base+i+0x06))==0x89
        && (*(BYTE *)(Base+i+0x07))==0x86
        && (*(BYTE *)(Base+i+0x0C))==0x89
        && (*(BYTE *)(Base+i+0x0D))==0x86 )
        return (IDirect3D9*)(Base + i + 2);
    }
    return NULL;
}
//--------------------------------------------------------------------
/*------------------------------------------- Declaration TrialStarter ------------------------------------------------------*/
#define PlayerTerorist ((NumVertices == 88 && primCount == 130) || (NumVertices == 142 && primCount == 266)|| (NumVertices == 472 && primCount == 304) || (NumVertices == 384 && primCount == 346) || (NumVertices == 348 && primCount == 520) || (NumVertices == 596 && primCount == 590)|| (NumVertices == 628 && primCount == 748) || (NumVertices == 3487 && primCount == 1737)|| (NumVertices == 3487 && primCount == 1766) || (NumVertices == 262 && primCount == 196) || (NumVertices == 142 && primCount == 266) || (NumVertices == 244 && primCount == 406) || (NumVertices == 1846 && primCount == 414) || (NumVertices == 528 && primCount == 540) || (NumVertices == 520 && primCount == 593) || (NumVertices == 2728 && primCount == 1344) || (NumVertices == 1091 && primCount == 1390) || (NumVertices == 1095 && primCount == 1460) || (NumVertices == 1846 && primCount == 2090) || (NumVertices == 2263 && primCount == 45) || (NumVertices == 370 && primCount == 278) || (NumVertices == 482 && primCount == 390) || (NumVertices == 734 && primCount == 688) || (NumVertices == 2263 && primCount == 1023) || (NumVertices == 812 && primCount == 1246) || (NumVertices == 2263 && primCount == 1434) || (NumVertices == 2041 && primCount == 1561) || (NumVertices == 1530 && primCount == 1534) || (NumVertices == 749 && primCount == 1374) || (NumVertices == 1831 && primCount == 1267) || (NumVertices == 2010 && primCount == 426) || (NumVertices == 287 && primCount == 396) || (NumVertices == 1831 && primCount == 341) || (NumVertices == 1831 && primCount == 278) || (NumVertices == 185 && primCount == 254) || (NumVertices == 74 && primCount == 66) || (NumVertices == 56 && primCount == 40) || (NumVertices == 185 && primCount == 271) || (NumVertices == 45 && primCount == 56) || (NumVertices == 92 && primCount == 56) || (NumVertices == 611 && primCount == 114) || (NumVertices == 611 && primCount == 526) || (NumVertices == 18 && primCount == 12) || (NumVertices == 96 && primCount == 92) || (NumVertices == 99 && primCount == 61) || (NumVertices == 133 && primCount == 205)|| (NumVertices == 245 && primCount == 276) || (NumVertices == 398 && primCount == 487) || (NumVertices == 26 && primCount == 20) || (NumVertices == 1204 && primCount == 241) || (NumVertices == 80 && primCount == 52) || (NumVertices == 1204 && primCount == 124) || (NumVertices == 113 && primCount == 139) || (NumVertices == 1204 && primCount == 56) || (NumVertices == 684 && primCount == 740) || (NumVertices == 1204 && primCount == 42) || (NumVertices == 45 && primCount == 56) || (NumVertices == 1204 && primCount == 35) || (NumVertices == 334 && primCount == 360) || (NumVertices == 175 && primCount == 246) || (NumVertices == 195 && primCount == 109) || (NumVertices == 71 && primCount == 120) || (NumVertices == 88 && primCount == 130) || (NumVertices == 201 && primCount == 157) || (NumVertices == 224 && primCount == 200) || (NumVertices == 296 && primCount == 166) || (NumVertices == 1353 && primCount == 386) || (NumVertices == 18 && primCount == 20) || (NumVertices == 41 && primCount == 30) || (NumVertices == 62 && primCount == 67) || (NumVertices == 152 && primCount == 168) || (NumVertices == 202 && primCount == 174) || (NumVertices == 237 && primCount == 395) || (NumVertices == 647 && primCount == 716) || (NumVertices == 727 && primCount == 936) || (NumVertices == 90 && primCount == 136) || (NumVertices == 120 && primCount == 170) || (NumVertices == 142 && primCount == 128) || (NumVertices == 218 && primCount == 322) || (NumVertices == 285 && primCount == 94) || (NumVertices == 1316 && primCount == 1574) || (NumVertices == 1316 && primCount == 134) || (NumVertices == 56 && primCount == 158) || (NumVertices == 73 && primCount == 112) || (NumVertices == 143 && primCount == 94) || (NumVertices == 246 && primCount == 120) || (NumVertices == 353 && primCount == 464) || (NumVertices == 381 && primCount == 234) || (NumVertices == 547 && primCount == 700) || (NumVertices == 1353 && primCount == 1404))
#define TeroHead ((NumVertices == 196 && primCount == 242) || (NumVertices == 812 && primCount == 1246) || (NumVertices == 237 && primCount == 355) || (NumVertices == 184 && primCount == 240) || (NumVertices == 749 && primCount == 1374) || (NumVertices == 51 && primCount == 42) || (NumVertices == 133 && primCount == 205) || (NumVertices == 142 && primCount == 266) || (NumVertices == 628 && primCount == 748) || (NumVertices == 224 && primCount == 338) || (NumVertices == 1095 && primCount == 1460) || (NumVertices == 71 && primCount == 120) || (NumVertices == 338 && primCount == 446) || (NumVertices == 128 && primCount == 170) || (NumVertices == 218 && primCount == 322) || (NumVertices == 45 && primCount == 56) || (NumVertices == 68 && primCount == 126) || (NumVertices == 67 && primCount == 84) || (NumVertices == 113 && primCount == 139) || (NumVertices == 175 && primCount == 246) || (NumVertices == 40 && primCount == 1115) || (NumVertices == 196 && primCount == 242) || (NumVertices == 95 && primCount == 102) || (NumVertices == 62 && primCount == 110) || (NumVertices == 113 && primCount == 208) || (NumVertices == 198 && primCount == 212) || (NumVertices == 118 && primCount == 208) || (NumVertices == 259 && primCount == 472) || (NumVertices == 638 && primCount == 648) || (NumVertices == 67 && primCount == 110) || (NumVertices == 363 && primCount == 636) || (NumVertices == 638 && primCount == 648) || (NumVertices == 125 && primCount == 185) || (NumVertices == 70 && primCount == 80) || (NumVertices == 79 && primCount == 120) || (NumVertices == 186 && primCount == 218) || (NumVertices == 854 && primCount == 1494) || (NumVertices == 115 && primCount == 122) | (NumVertices == 133 && primCount == 150) || (NumVertices == 638 && primCount == 648))
#define PlayerCT   ((NumVertices == 40 && primCount == 50) || (NumVertices == 38 && primCount == 52) || (NumVertices == 270 && primCount == 354) || (NumVertices == 259 && primCount == 472) || (NumVertices == 638 && primCount == 648) || (NumVertices == 988 && primCount == 708) || (NumVertices == 3155 && primCount == 1134) || (NumVertices == 1253 && primCount == 1660) || (NumVertices == 3155 && primCount == 1678) || (NumVertices == 366 && primCount == 270) || (NumVertices == 4705 && primCount == 281) || (NumVertices == 363 && primCount == 636) || (NumVertices == 4705 && primCount == 660) || (NumVertices == 4705 && primCount == 987) || (NumVertices == 4705 && primCount == 2442) || (NumVertices == 12 && primCount == 8) || (NumVertices == 20 && primCount == 16) || (NumVertices == 21 && primCount == 19) || (NumVertices == 30 && primCount == 36) || (NumVertices == 39 && primCount == 44) || (NumVertices == 79 && primCount == 120) || (NumVertices == 101 && primCount == 150) || (NumVertices == 186 && primCount == 218) || (NumVertices == 3796 && primCount == 254) || (NumVertices == 3796 && primCount == 320) || (NumVertices == 307 && primCount == 320) || (NumVertices == 324 && primCount == 400) || (NumVertices == 854 && primCount == 1494) || (NumVertices == 1619 && primCount == 1946) || (NumVertices == 3796 && primCount == 3152) || (NumVertices == 17 && primCount == 8) || (NumVertices == 78 && primCount == 56) || (NumVertices == 95 && primCount == 110) || (NumVertices == 125 && primCount == 185) || (NumVertices == 221 && primCount == 240) || (NumVertices == 520 && primCount == 592) || (NumVertices == 33 && primCount == 20) || (NumVertices == 128 && primCount == 102) || (NumVertices == 200 && primCount == 230) || (NumVertices == 227 && primCount == 373) || (NumVertices == 285 && primCount == 214) || (NumVertices == 654 && primCount == 706) || (NumVertices == 998 && primCount == 1154) || (NumVertices == 62 && primCount == 110) || (NumVertices == 88 && primCount == 42) || (NumVertices == 95 && primCount == 102) || (NumVertices == 167 && primCount == 100) || (NumVertices == 223 && primCount == 246) || (NumVertices == 361 && primCount == 406) || (NumVertices == 113 && primCount == 208) || (NumVertices == 134 && primCount == 90) || (NumVertices == 198 && primCount == 212) || (NumVertices == 307 && primCount == 183) || (NumVertices == 595 && primCount == 725) || (NumVertices == 793 && primCount == 885) || (NumVertices == 67 && primCount == 110) || (NumVertices == 85 && primCount == 56) || (NumVertices == 95 && primCount == 102) || (NumVertices == 490 && primCount == 504) || (NumVertices == 198 && primCount == 212) || (NumVertices == 307 && primCount == 183) || (NumVertices == 134 && primCount == 90) || (NumVertices == 285 && primCount == 94) || (NumVertices == 595 && primCount == 752) || (NumVertices == 793 && primCount == 885)|| (NumVertices == 118 && primCount == 208) || (NumVertices == 141 && primCount == 102) || (NumVertices == 198 && primCount == 212) || (NumVertices == 592 && primCount == 453) || (NumVertices == 1184 && primCount == 1387) || (NumVertices == 133 && primCount == 150) || (NumVertices == 128 && primCount == 102) || (NumVertices == 143 && primCount == 100) || (NumVertices == 200 && primCount == 238) || (NumVertices == 227 && primCount == 373) || (NumVertices == 654 && primCount == 706) || (NumVertices == 998 && primCount == 1154))
#define CTHead ( primCount == 504 || primCount == 270 || NumVertices == 338 || NumVertices == 154 || NumVertices == 661 || NumVertices == 366 || primCount == 218 || primCount == 254 || primCount == 400 || primCount == 281 || primCount == 426 || NumVertices == 363 || NumVertices == 638)
#define WeaponZ ((NumVertices == 42 && primCount == 28) || (NumVertices == 5968 && primCount == 3844) || (NumVertices == 98 && primCount == 70) || (NumVertices == 62 && primCount == 44) || (NumVertices == 2355 && primCount == 1791) || (NumVertices == 40 && primCount == 28) || (NumVertices == 68 && primCount == 76) || (NumVertices == 30 && primCount == 16) || (NumVertices == 23 && primCount == 13) || (NumVertices == 99 && primCount == 120) || (NumVertices == 109 && primCount == 48) || (NumVertices == 522 && primCount == 220) || (NumVertices == 50 && primCount == 36) || (NumVertices == 387 && primCount == 285) || (NumVertices == 46 && primCount == 30) || (NumVertices == 668 && primCount == 449) || (NumVertices == 72 && primCount == 54) || (NumVertices == 82 && primCount == 54) || (NumVertices == 364 && primCount == 318) || (NumVertices == 855 && primCount == 678) || (NumVertices == 834 && primCount == 483) || (NumVertices == 98 && primCount == 88) || (NumVertices == 217 && primCount == 176) || (NumVertices == 560 && primCount == 594) || (NumVertices == 774 && primCount == 756) || (NumVertices == 1714 && primCount == 1256) || (NumVertices == 82 && primCount == 64) || (NumVertices == 797 && primCount == 562) || (NumVertices == 542 && primCount == 470) || (NumVertices == 721 && primCount == 427) || (NumVertices == 62 && primCount == 56) || (NumVertices == 2693 && primCount == 2353) || (NumVertices == 46 && primCount == 28) || (NumVertices == 1976 && primCount == 1672) || (NumVertices == 3917 && primCount == 2552) || (NumVertices == 21 && primCount == 68) || (NumVertices == 1805 && primCount == 1721) || (NumVertices == 1583 && primCount == 1432) || (NumVertices == 1805 && primCount == 1721) || (NumVertices == 52 && primCount == 38) || (NumVertices == 73 && primCount == 46) || (NumVertices == 529 && primCount == 452) || (NumVertices == 4328 && primCount == 2905) || (NumVertices == 46 && primCount == 44) || (NumVertices == 30 && primCount == 16) || (NumVertices == 86 && primCount == 78) || (NumVertices == 94 && primCount == 48) || (NumVertices == 124 && primCount == 68) || (NumVertices == 521 && primCount == 448) || (NumVertices == 57 && primCount == 36) || (NumVertices == 1982 && primCount == 1462) || (NumVertices == 48 && primCount == 36) || (NumVertices == 62 && primCount == 40) || (NumVertices == 68 && primCount == 36) || (NumVertices == 43 && primCount == 48) || (NumVertices == 184 && primCount == 136) || (NumVertices == 345 && primCount == 238) || (NumVertices == 767 && primCount == 688) || (NumVertices == 3102 && primCount == 2108) || (NumVertices == 85 && primCount == 40) || (NumVertices == 274 && primCount == 152) || (NumVertices == 446 && primCount == 416) || (NumVertices == 521 && primCount == 148) || (NumVertices == 106 && primCount == 82) || (NumVertices == 72 && primCount == 72) || (NumVertices == 26 && primCount == 14) || (NumVertices == 2008 && primCount == 1375) || (NumVertices == 1365 && primCount == 982) || (NumVertices == 78 && primCount == 102) || (NumVertices == 974 && primCount == 952) || (NumVertices == 1925 && primCount == 1514) || (NumVertices == 74 && primCount == 36) || (NumVertices == 897 && primCount == 702) || (NumVertices == 151 && primCount == 132) || (NumVertices == 1428 && primCount == 1096) || (NumVertices == 864 && primCount == 644) || (NumVertices == 790 && primCount == 834) || (NumVertices == 446 && primCount == 480) || (NumVertices == 212 && primCount == 251) || (NumVertices == 908 && primCount == 626) || (NumVertices == 536 && primCount == 556))
#define Dino ((primCount == 57) || (primCount == 161) || (primCount == 186) || (primCount == 197) || (primCount == 349) || (primCount == 495) || (primCount == 955) || (NumVertices == 2517 && primCount == 57) || (NumVertices == 3721 && primCount == 275) || (NumVertices == 0 && primCount == 52) || (NumVertices == 0 && primCount == 105) || (NumVertices ==0 && primCount == 186) || (NumVertices == 0 && primCount == 197) || (primCount == 579) || (primCount == 488))
#define K400 ((NumVertices == 1002 && primCount == 980))
#define C5 ((NumVertices == 772 && primCount == 849))
#define allp2 (PlayerTerorist||TeroHead||PlayerCT||CTHead||Dino||WeaponZ)
//==============================================================================================================================================
/*------------------------------------------- Declaration TrialStarter ------------------------------------------------------*/
INPUT buffer[1];
DWORD Ticks,TimeReady;
//DWORD Tick = NULL;
//---------------------------------------------------------------------------------------------
#define Xx 880
#define Yy 680
#define SCREEN_WIDTH 1024
#define SCREEN_HEIGHT 768
//---------------------------------------------------------------------------------------------
DWORD Tick = NULL;
DWORD Resultg_pGameStatus;

#pragma warning(disable:4551)
void MouseMoveAbsolute(DWORD Delay,INPUT *buffer, int x, int y)
{
    buffer->mi.dx = (x * (0xFFFF / SCREEN_WIDTH));
    buffer->mi.dy = (y * (0xFFFF / SCREEN_HEIGHT));
    buffer->mi.dwFlags = (MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_MOVE);

    SendInput(1, buffer, sizeof(INPUT));
	mouse_event(MOUSEEVENTF_LEFTUP, Xx, Yy, 0, 0);
	keybd_event(VK_RETURN, 0x9C, KEYEVENTF_KEYUP, 0);
		if (Ticks <= GetTickCount())
			{
		        keybd_event(VK_RETURN, 0x9C, 0, 0);
				mouse_event(MOUSEEVENTF_LEFTDOWN, Xx, Yy, 0, 0);
				Ticks = GetTickCount() + Delay;
			}

}

enum TStageGame {SERVER, CHANNEL, LOBBY, AWAITING, PLAYING };

TStageGame GetStageGame() {
	DWORD Stage = *(DWORD*)Resultg_pGameStatus;
	switch (Stage)
	{
	case 0: return SERVER; break;
	case 1: return CHANNEL; break;
	case 2: return LOBBY; break;
	case 3:
//		if(IsInBattle())
			return PLAYING;
//		else
			return AWAITING;
		break;
	}
}
/*------------------------------------------- Declaration TrialStarter ------------------------------------------------------*/
//----------------------------------------------------------------------------------------
//;;;;;;;;;;;;;;;;;;
//
//typedef SHORT(WINAPI *oKeyState)(int iKey);
//oKeyState pKeyState;
//
//oKeyState MyKeyState(int iKey)
//{
//	int i;
//	HMODULE Module = GetModuleHandle("user32.dll");
//	char ModuleText[] = "HfuBtzodLfzTubuf";
//	for (i = 0; i < strlen(ModuleText); i++)
//	{
//		ModuleText[i]--;
//	}
//	pKeyState = (oKeyState)GetProcAddress(Module, ModuleText);
//	return (oKeyState)pKeyState(iKey);
//}
//
//static struct nulll_Keys
//{
//	bool        Key_Enable;
//	DWORD       Key_Value;
//}
//Key_Bytes[999];
//
//class Keyboard
//{
//public:
//	static int D3DKeyboard(int iKey, DWORD Key_Time)
//	{
//		if (HIWORD(MyKeyState(iKey)))
//		{
//			if (!Key_Bytes[iKey].Key_Enable || (Key_Bytes[iKey].Key_Value && (Key_Bytes[iKey].Key_Value + Key_Time) <= GetTickCount()))
//			{
//				Key_Bytes[iKey].Key_Enable = TRUE;
//				if (Key_Time > NULL)
//				{
//					Key_Bytes[iKey].Key_Value = GetTickCount();
//				}
//				return TRUE;
//			}
//		}
//		else
//		{
//			Key_Bytes[iKey].Key_Enable = FALSE;
//		}
//		return FALSE;
//	}
//	static void D3DKeyboard_Hook()
//	{
//		BYTE khBytes[10];
//		DWORD dwOld = NULL;
//		bool khBool = false;
//		BYTE * khKey¹ = reinterpret_cast<BYTE*>(GetAsyncKeyState);
//		memcpy(khBytes, khKey¹, 10);
//		while (!khBool)
//		{
//			for (UINT i = 0; i != 10; ++i)
//			{
//				if (khKey¹[i] != khBytes[i])
//				{
//					khBool = true;
//				}
//			}
//			Sleep(100);
//		}
//		VirtualProtect(khKey¹, 10, PAGE_EXECUTE_READWRITE, &dwOld);
//		memcpy(khKey¹, khBytes, 10);
//		VirtualProtect(khKey¹, 10, dwOld, &dwOld);
//		Beep(1000, 250);
//	}
//};
/*-------------------------------------------------------------------------------------------------------------------*/
#define PTR_SLOT           0x17E34
#define NoRecoil (*(DWORD*)(*(DWORD*)(*(DWORD*)(*(DWORD*)(*(DWORD*)((DWORD)GetModuleHandleA("i3MathDx.dll") + 0x87D38) + 0xAC) + 0x18) + 0x54) + 0x18) - 0x8AB3E4)
#define BlatteContextPBEvo ((*(DWORD*)(*(DWORD*)(*(DWORD*)(*(DWORD*)(*(DWORD*)((DWORD)GetModuleHandle("i3BaseDx.dll") + 0x802C38) + 0x7D8) + 0x84) + 0x3C) + 0xC8) + 0x260))
//#define  c_pCharaManager ((*(DWORD*)(*(DWORD*)(*(DWORD*)(*(DWORD*)(*(DWORD*)((DWORD)GetModuleHandle("i3BaseDx.dll") + 0xB5940) + 0xB0) + 0xC) + 0x64) + 0x3E8) + 0x8))
//#define BlatteContextPBEvo ((*(DWORD*)(*(DWORD*)(*(DWORD*)(*(DWORD*)(*(DWORD*)((DWORD)GetModuleHandle("i3BaseDx.dll") + 0x4E982E0) + 0xB0) + 0xC) + 0x14) + 0x28C) + 0x40))
/*-------------------------------------------------------------------------------------------------------------------*/
class CBattleSlotContext
{
public:

	void setEvent (int EventIndex, const void* pArg, const void* a3,const void* a4, const char* a5, int a6)
	{
		DWORD SetEvent = (DWORD)GetModuleHandleA("i3FrameworkDx.dll") + 0xC7AC0;
		typedef void (__thiscall* tsetEvent)(CBattleSlotContext* Base, int EventIndex, const void* pArg, const void* a3,const void* a4, const char* a5, int a6);
		tsetEvent setEvent = (tsetEvent)(SetEvent);
		return setEvent(this, EventIndex, pArg, a3, a4, a5, a6);
	}
		void SetInviteUser(int Index)
	{
		typedef void (__thiscall * tSetInviteUser)(CBattleSlotContext* Base, int Index);
		tSetInviteUser SetInviteUser = (tSetInviteUser)( SetInviteUser,("SetInviteUser"));
		return SetInviteUser(this, Index);
	}
         void SetChannelUserCount(int idxChannel, DWORD Count)
	{
		//*(DWORD*)( this + AddyEngine->GetAddyValueByKey("GameContext.Pointer.ChannelUserCount") + (idxChannel * 4) ) = Count;
	}
		 void SetMaxChannelUserCount(DWORD Count)
	{
		//*(DWORD*)( this + AddyEngine->GetAddyValueByKey("GameContext.Pointer.MaxChannelUserCount")) = Count;
	}
		 	unsigned char GetPing(int iSlot) 
	{ 
//		return ((unsigned char(__thiscall*)(BlatteContextPBEvo*, int))ResultPing)(this, iSlot);
	}
	static int getMySlotIdx()
	{
		return (int)(*(DWORD*)(*(DWORD*)(BlatteContextPBEvo) + PTR_SLOT));
	}

	static CBattleSlotContext* Singleton()
	{
		return (CBattleSlotContext*)(*(DWORD*)(BlatteContextPBEvo));
	}
	
};CBattleSlotContext;
/*-------------------------------------------------------------------------------------------------------------------*/
/*-------------------------------------------------------------------------------------------------------------------*/
//====================================================================================================================
/*-------------------------------------------------------------------------------------------------------------------*/
DWORD BugWeapon = ((DWORD)GetModuleHandle("NxCharacter.2.8.1.dll") + 0xC153);
//#define mBattleContext ((*(DWORD*)(*(DWORD*)(*(DWORD*)(*(DWORD*)(*(DWORD*)((DWORD)GetModuleHandle("i3BaseDx.dll") + 0x0B5914) + 0x3C4) + 0x4) + 0x54) + 0x4A8) + 108));
#define mBasePlayer ((*(DWORD*)(*(DWORD*)(*(DWORD*)(*(DWORD*)(*(DWORD*)((DWORD)GetModuleHandle("i3BaseDx.dll") + 0xB650C) + 0x268) + 0x4) + 0x8) + 0x8) + 0x288))//Offset  Berbayar Bro :)
//====================================================================================================================
//DWORD c_pPlayer	= mBasePlayer;
//DWORD ResultBasePlayer	= mBasePlayer;
//====================================================================================================================
#define Desativado               0xB7A7C5AC 
#define CuponSize                0x48
#define g_pAFK                   (c_pGameContext + 0x1D8)
#define VK_4           0x34
//====================================================================================================================
DWORD Ativado3 = 0x3F4CE1C6;
DWORD Ativado2 = 0x44096546;
DWORD Desativado2 = 0x00000000;
DWORD Ativado = 0x3F40E1C6;
DWORD Ativado1 = 0x454CE1C6;
DWORD AtivaAgilidade = 0x3E95BA80;
DWORD Ticket_Offset = (DWORD)EncodePointer((LPVOID)(0x17EAC));
DWORD setReload2 = (DWORD)EncodePointer((LPVOID)((DWORD)DecodePointer((LPVOID)Ticket_Offset) + 0x10));
DWORD Decrypt_setReload = (DWORD)DecodePointer((LPVOID)setReload2);
DWORD setWeapon = (DWORD)EncodePointer((LPVOID)((DWORD)DecodePointer((LPVOID)Ticket_Offset) + 0xC));
DWORD Decrypt_setWeapon = (DWORD)DecodePointer((LPVOID)setWeapon);
DWORD setHPExtra2 = (DWORD)EncodePointer((LPVOID)((DWORD)DecodePointer((LPVOID)Ticket_Offset) + 0x2C));
DWORD Decrypt_setHPExtra = (DWORD)DecodePointer((LPVOID)setHPExtra2);
DWORD SetFall2 = (DWORD)EncodePointer((LPVOID)((DWORD)DecodePointer((LPVOID)Ticket_Offset) + 0x34));
DWORD Decrypt_setFall = (DWORD)DecodePointer((LPVOID)SetFall2);
DWORD setRespawn = (DWORD)EncodePointer((LPVOID)((DWORD)DecodePointer((LPVOID)Ticket_Offset) + 0x30));
DWORD Decrypt_setRespawn = (DWORD)DecodePointer((LPVOID)setRespawn);
DWORD setAgilidade = (DWORD)EncodePointer((LPVOID)((DWORD)DecodePointer((LPVOID)Ticket_Offset) + 0x24));
DWORD Decrypt_setAgilidade = (DWORD)DecodePointer((LPVOID)setAgilidade);
DWORD ResultFly = 0x4D8CE;
/*---------------------------------------- Declaration GetChannelUserCount ----------------------------------------------------*/
int fallfunc;
int RespawnFunc;
int agilidadfunc;
int FLYHACK100;
int FlyHack;
int MultiSnife;
int Reloadnew;
int FastSwith;
int IntenHP;
int FastShoot;
int macro;
int BugUnyu1;
int JumpHack;
int AimBot;
int TargetLock;
int Magnet;
//int MoveD3D9;
/*---------------------------------------- Declaration GetChannelUserCount ----------------------------------------------------*/
void CuchilloRapido() {
	

			
if (MultiSnife && GetAsyncKeyState(VK_LBUTTON))
		{
			
	
	//*(BYTE*)(*(DWORD*)(*(DWORD*)(*(DWORD*)(c_pPlayer)+0x2C) + 0x2C) + 0x6B) = 66;

	
	}
	else 
		if (MultiSnife)
		{
	//(BYTE*)(*(DWORD*)(*(DWORD*)(*(DWORD*)(c_pPlayer)+0x2C) + 0x2C) + 0x6B) = 66;	
		
				
		}
		//	if(GetAsyncKeyState(VK_LBUTTON))
		//	{
		//		*(BYTE*)(*(DWORD*)(*(DWORD*)(*(DWORD*)(ResultBasePlayer)+0x2C)+0x2C)+0x6B) = 66;
		//	}
		//}
}
/*---------------------------------------- Declaration GetChannelUserCount ----------------------------------------------------*/
void FastReload()
{
		if (Reloadnew == 3)
	{
		if (*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setReload + CBattleSlotContext::getMySlotIdx() * CuponSize) != Ativado1 ||
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setReload + CBattleSlotContext::getMySlotIdx() * CuponSize) == Ativado1)
		{
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setReload + CBattleSlotContext::getMySlotIdx() * CuponSize) = Ativado1;
		}
	}
	else if (Reloadnew == 2)
	{
		if (*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setReload + CBattleSlotContext::getMySlotIdx() * CuponSize) != Ativado2 ||
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setReload + CBattleSlotContext::getMySlotIdx() * CuponSize) == Ativado2)
		{
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setReload + CBattleSlotContext::getMySlotIdx() * CuponSize) = Ativado2;
		}
	}
	else if (Reloadnew == 1 )
	{
		if (*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setReload + CBattleSlotContext::getMySlotIdx() * CuponSize) != Ativado3 ||
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setReload + CBattleSlotContext::getMySlotIdx() * CuponSize) == Ativado3)
		{
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setReload + CBattleSlotContext::getMySlotIdx() * CuponSize) = Ativado3;
		}
	}
	else if (Reloadnew == 0 )
	{
		if (*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setReload + CBattleSlotContext::getMySlotIdx() * CuponSize) == Ativado3 ||
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setReload + CBattleSlotContext::getMySlotIdx() * CuponSize) == Ativado2)  
				*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setReload + CBattleSlotContext::getMySlotIdx() * CuponSize) == Ativado1 ;
		{
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setReload + CBattleSlotContext::getMySlotIdx() * CuponSize) = Desativado2;
		}
	}
}
/*---------------------------------------- Declaration GetChannelUserCount ----------------------------------------------------*/
 void WeaponFastSwitch()
{
	if (FastSwith == 3)
	{
		if (*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setWeapon + CBattleSlotContext::getMySlotIdx() * CuponSize) != Ativado1 ||
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setWeapon + CBattleSlotContext::getMySlotIdx() * CuponSize) == Ativado1)
		{
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setWeapon + CBattleSlotContext::getMySlotIdx() * CuponSize) = Ativado1;
		}
	}
	else if (FastSwith == 2 )
	{
		if (*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setWeapon + CBattleSlotContext::getMySlotIdx() * CuponSize) != Ativado2 ||
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setWeapon + CBattleSlotContext::getMySlotIdx() * CuponSize) == Ativado2)
		{
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setWeapon + CBattleSlotContext::getMySlotIdx() * CuponSize) = Ativado2;
		}
	}
	else if (FastSwith == 1 )
	{
		if (*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setWeapon + CBattleSlotContext::getMySlotIdx() * CuponSize) != Ativado3 ||
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setWeapon + CBattleSlotContext::getMySlotIdx() * CuponSize) == Ativado3)
		{
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setWeapon + CBattleSlotContext::getMySlotIdx() * CuponSize) = Ativado3;
		}
	}
	else if (FastSwith == 0 )
	{
		if (*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setWeapon + CBattleSlotContext::getMySlotIdx() * CuponSize) == Ativado1 ||
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setWeapon + CBattleSlotContext::getMySlotIdx() * CuponSize) == Ativado2)
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setWeapon + CBattleSlotContext::getMySlotIdx() * CuponSize) == Ativado3;
		{
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setWeapon + CBattleSlotContext::getMySlotIdx() * CuponSize) = Desativado2;
		}
	}
}
 /*---------------------------------------- Declaration GetChannelUserCount ----------------------------------------------------*/
void HPExtra()
{
	if (IntenHP == 1 )
	{
		if (*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setHPExtra + CBattleSlotContext::getMySlotIdx() * CuponSize) != 1248139380 ||
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setHPExtra + CBattleSlotContext::getMySlotIdx() * CuponSize) == 1248139380)
		{
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setHPExtra + CBattleSlotContext::getMySlotIdx() * CuponSize) = 1248139380; //1036834633
		}
	}
	else 
	{
		if (*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setHPExtra + CBattleSlotContext::getMySlotIdx() * CuponSize) == 1248139380) //1248139380
		{
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setHPExtra + CBattleSlotContext::getMySlotIdx() * CuponSize) = 3081225644;
		}
	}
}
/*---------------------------------------- Declaration GetChannelUserCount ----------------------------------------------------*/
void  unk(void *adr, void *ptr, int size)                                                                       //
{                                                                                                               //
	                                                                                                            //                                   
	DWORD NextProtection;      
	VirtualProtect(adr, size, PAGE_EXECUTE_READWRITE, &NextProtection);
	RtlMoveMemory(adr, ptr, size);
	VirtualProtect(adr, size, NextProtection, &NextProtection);
}
/*---------------------------------------- Declaration GetChannelUserCount ----------------------------------------------------*/
void Jump()
{
 if (JumpHack && GetAsyncKeyState(VK_SPACE))
	{
		DWORD ModoFly = ((DWORD)GetModuleHandleA("NxCharacter.2.8.1.dll") + 0xC153);
		unk((void*)ModoFly, (void*)(PBYTE)"\xF6\xC4\x13",3);
	}
	else {
		DWORD ModoFly = ((DWORD)GetModuleHandleA("NxCharacter.2.8.1.dll") + 0xC153);
		unk((void*)ModoFly, (void*)(PBYTE)"\xF6\xC4\x44",3);
	}
}
/*---------------------------------------- Declaration GetChannelUserCount ----------------------------------------------------*/
void NoFall()
{
	if (fallfunc == 1 )
	{
		if (*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setFall + CBattleSlotContext::getMySlotIdx() * CuponSize) != Ativado1 ||
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setFall + CBattleSlotContext::getMySlotIdx() * CuponSize) == Ativado1)
		{
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setFall + CBattleSlotContext::getMySlotIdx() * CuponSize) = Ativado1;
		}
	}
	else if (fallfunc == 0)
	{
		if (*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setFall + CBattleSlotContext::getMySlotIdx() * CuponSize) == Ativado1)
		{
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setFall + CBattleSlotContext::getMySlotIdx() * CuponSize) = Desativado;
		}
	}
}
/*---------------------------------------- Declaration GetChannelUserCount ----------------------------------------------------*/
void RespawnVoid()
{
		if (RespawnFunc == 3 )
	{
		if (*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setRespawn + CBattleSlotContext::getMySlotIdx() * CuponSize) != Ativado1 ||
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setRespawn + CBattleSlotContext::getMySlotIdx() * CuponSize) == Ativado1)
		{
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setRespawn + CBattleSlotContext::getMySlotIdx() * CuponSize) = Ativado1;
		}
	}
	 else if (RespawnFunc == 2 )
	{
		if (*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setRespawn + CBattleSlotContext::getMySlotIdx() * CuponSize) != Ativado2 ||
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setRespawn + CBattleSlotContext::getMySlotIdx() * CuponSize) == Ativado2)
		{
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setRespawn + CBattleSlotContext::getMySlotIdx() * CuponSize) = Ativado2;
		}
	}
else if (RespawnFunc == 1)
	{
		if (*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setRespawn + CBattleSlotContext::getMySlotIdx() * CuponSize) != Ativado3 ||
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setRespawn + CBattleSlotContext::getMySlotIdx() * CuponSize) == Ativado3)
		{
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setRespawn + CBattleSlotContext::getMySlotIdx() * CuponSize) = Ativado3;
		}
	}
	else if (RespawnFunc == 0 )
	{
		if (*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setRespawn + CBattleSlotContext::getMySlotIdx() * CuponSize) == Ativado1 ||
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setRespawn + CBattleSlotContext::getMySlotIdx() * CuponSize) == Ativado2)
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setRespawn + CBattleSlotContext::getMySlotIdx() * CuponSize) = Ativado3 ;
		{
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setRespawn + CBattleSlotContext::getMySlotIdx() * CuponSize) = Desativado2;
		}
	}
}
/*---------------------------------------- Declaration GetChannelUserCount ----------------------------------------------------*/
void Agilidade()
{
	if (agilidadfunc == 1 )
	{
		if (*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setAgilidade + CBattleSlotContext::getMySlotIdx() * CuponSize) != AtivaAgilidade ||
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setAgilidade + CBattleSlotContext::getMySlotIdx() * CuponSize) == AtivaAgilidade)
		{
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setAgilidade + CBattleSlotContext::getMySlotIdx() * CuponSize) = AtivaAgilidade;
		}
	}
	else if (agilidadfunc == 0 )
	{
		if (*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setAgilidade + CBattleSlotContext::getMySlotIdx() * CuponSize) == AtivaAgilidade)
		{
			*(DWORD*)(*(DWORD*)BlatteContextPBEvo + Decrypt_setAgilidade + CBattleSlotContext::getMySlotIdx() * CuponSize) = Desativado2;
		}
	}
}
/*---------------------------------------- Declaration GetChannelUserCount ----------------------------------------------------*/
void PanggilFungsi(void){
	*(BYTE*)(NoRecoil) = 0xFF; //Auto ON
}
/*-------------------------------------------------------------------------------------------------------------------*/
/*---------------------------------------- Declaration GetChannelUserCount ----------------------------------------------------*/
void SUUPÉRFLY() // me fly space eu crio :V descryp 
{

	
if (FLYHACK100 && GetAsyncKeyState(VK_SPACE))
	{
		DWORD ModoFly = ((DWORD)GetModuleHandle("NxCharacter.2.8.1.dll") + ResultFly); //ACTULISAR CON IDA 
		unk((void*)ModoFly, (void*)(PBYTE)"\xF6\xC4\x13",3);
	}
	else{
		DWORD ModoFly = ((DWORD)GetModuleHandle("NxCharacter.2.8.1.dll") + ResultFly);
	unk((void*)ModoFly, (void*)(PBYTE)"\xF6\xC4\x44",3);
		}
	
}
/*---------------------------------------- Declaration GetChannelUserCount ----------------------------------------------------*/
void SuperFly()
{
	if(FlyHack == 1)
	{
		DWORD Fly = ((DWORD)GetModuleHandleA("NxCharacter.2.8.1.dll") + ResultFly);
		if(GetAsyncKeyState(VK_SPACE))
		{
			*(BYTE*)(Fly) = 0xF6;
			*(BYTE*)(Fly+1) = 0xC4;
			*(BYTE*)(Fly+2) = 0x13;
		}else{
			*(BYTE*)(Fly) = 0xF6;
			*(BYTE*)(Fly+1) = 0xC4;
			*(BYTE*)(Fly+2) = 0x44;
		}
	}
}
/*---------------------------------------- Declaration GetChannelUserCount ----------------------------------------------------*/