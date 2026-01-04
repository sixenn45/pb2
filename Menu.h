//---------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------	
int Get_OSSystem()
{
	OSVERSIONINFO osvi;
    ZeroMemory(&osvi, sizeof(OSVERSIONINFO));
    osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	GetVersionEx(&osvi);
	if(osvi.dwMajorVersion == 5 && osvi.dwMinorVersion == 1)		return 1;//WindowsXP
	else if(osvi.dwMajorVersion == 6 && osvi.dwMinorVersion == 0)   return 2;//windowsVista
	else if(osvi.dwMajorVersion == 6 && osvi.dwMinorVersion == 1)	return 3;//windows7
	else if(osvi.dwMajorVersion == 6 && osvi.dwMinorVersion == 2)	return 4;//windows8
	return 0;
}
//----------------------------------------------------------------------------------------	
CHAR OS_Version[12322] = " ";
char  ComputerName[MAX_COMPUTERNAME_LENGTH + 1];
DWORD cbComputerName = sizeof ( ComputerName );
//----------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------
 int CurrentOS = NULL;
//----------------------------------------------------------------------------------------	
void UserInformation()
{
GetComputerNameA( ComputerName, &cbComputerName);
CurrentOS = Get_OSSystem();
if(CurrentOS==1){sprintf(OS_Version," Windows XP");}
if(CurrentOS==2){sprintf(OS_Version," Windows Vista");}
if(CurrentOS==3){sprintf(OS_Version," Windows 7");}
if(CurrentOS==4){sprintf(OS_Version," Windows 8");}
}
//--------------------------------------------------------------------p
#include <windows.h>
#include "LOGPress.h"
#include "X0r.h"
//---------------------------------------------------------------------------------------------
LPD3DXLINE pLine = NULL;
LPD3DXFONT pFonts = NULL;
LPD3DXFONT fName = NULL;
LPD3DXFONT fSmall = NULL;
LPD3DXFONT Title = NULL;
LPD3DXFONT fTime = NULL;
LPD3DXFONT      g_pFont = NULL;
LPD3DXFONT      g_pFont2 = NULL;
LPD3DXLINE      g_Line = NULL;
LPD3DXFONT vkstring = NULL;
LPD3DXFONT Obstring = NULL;
LPD3DXFONT HICFontGUI = NULL;
LPDIRECT3DDEVICE9 pDevice;
D3DVIEWPORT9    g_ViewPort;
LPD3DXFONT pFont = NULL;
D3DVIEWPORT9 Viewport;
D3DXVECTOR3 vStart, vEnd;
D3DXVECTOR3 vvStart, vvEnd;
D3DXVECTOR3 vStart2, vEnd2;
D3DXVECTOR3 vvStart2, vvEnd2;
D3DXVECTOR3 vStart10, vEnd10;
D3DXVECTOR3 vvStart10, vvEnd10;
LPDIRECT3DVERTEXBUFFER9 Stream_Data;
UINT Offset = 0;
UINT Stride = 0;
//ID3DXFont* g_pFont;
ID3DXLine* g_pLine;
ID3DXSprite* textSprite;
LPDIRECT3DDEVICE9 npDevice, pGDevice;
RECT rect, rect2, rect3;
//---------------------------------------------------------------------------------------------
void iDrawString(int x, int y, D3DCOLOR dwColor, DWORD Flag, LPD3DXFONT g_pFont, const char* text, ...)
{
	D3DCOLOR Color = dwColor;

	RECT rct;
	rct.left     = x - 1;
	rct.right    = x + 1;
	rct.top      = y - 1 ;
	rct.bottom   = y + 1;

	va_list va_alist;
	char logbuf[256] = {0};
	va_start(va_alist, text);
	_vsnprintf(logbuf+strlen(logbuf), sizeof(logbuf) - strlen(logbuf), text, va_alist);
	va_end(va_alist);

	textSprite->Begin(D3DXSPRITE_ALPHABLEND);
	g_pFont->DrawText(textSprite, logbuf, -1, &rct, Flag, Color);
	textSprite->End();	
}
//---------------------------------------------------------------------------------------------
void DrawTextSprite(int x, int y, DWORD Color, DWORD Flag, LPD3DXFONT g_pFont, const char* text, ...)
{
	iDrawString(x, y, Color, Flag, g_pFont, text);
	iDrawString(x-1, y, 0xFF000000, Flag, g_pFont, text);
	iDrawString(x+1, y, 0xFF000000, Flag, g_pFont, text);
	iDrawString(x, y-1, 0xFF000000, Flag, g_pFont, text);
	iDrawString(x, y+1, 0xFF000000, Flag, g_pFont, text);
	iDrawString(x, y, Color, Flag, g_pFont, text);
}
//---------------------------------------------------------------------------------------------
void DrawTransparentBox(int x, int y, int w, int h, D3DCOLOR Color, LPDIRECT3DDEVICE9 pDevice)
{  
    g_pLine->SetWidth(h); 
    g_pLine->SetAntialias(0); 

    D3DXVECTOR2 VertexList[2]; 
    VertexList[0].x = x; 
    VertexList[0].y = y + (h >> 1); 
    VertexList[1].x = x + w; 
    VertexList[1].y = y + (h >> 1); 

    g_pLine->Begin(); 
    g_pLine->Draw(VertexList, 2, Color);
    g_pLine->End(); 
}
//---------------------------------------------------------------------------------------------
void DrawBox( int x, int y, int w, int h, D3DCOLOR Color, IDirect3DDevice9* pDevice)
{
struct Vertex 
{
	float x,y,z,ht;
    DWORD Color;
}V[4] = {
			{x,y+h, 0.0f, 0.0f, Color},
			{x,y, 0.0f, 0.0f, Color},
			{x+w,y+h, 0.0f, 0.0f, Color},
			{x+w,y, 0.0f, 0.0f, Color}
		};
pDevice->SetTexture(0, NULL);
pDevice->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1); 
pDevice->SetRenderState(D3DRS_ALPHABLENDENABLE,true);
pDevice->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_INVSRCALPHA);
pDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,V,sizeof(Vertex));
return;
}
//---------------------------------------------------------------------------------------------
void FillRGB(int x, int y, int w, int h, D3DCOLOR color, IDirect3DDevice9* pDevice)
{
	if (w < 0)w = 1;
	if (h < 0)h = 1;
	if (x < 0)x = 1;
	if (y < 0)y = 1;

	D3DRECT rec = { x, y, x + w, y + h };
	pDevice->Clear(1, &rec, D3DCLEAR_TARGET, color, 0, 0);
}
//---------------------------------------------------------------------------------------------
void DrawBorder(int x, int y, int w, int h, int px, D3DCOLOR BorderColor, IDirect3DDevice9* pDevice)
{
	FillRGB(x, (y + h - px), w, px, BorderColor, pDevice);
	FillRGB(x, y, px, h, BorderColor, pDevice);
	FillRGB(x, y, w, px, BorderColor, pDevice);
	FillRGB((x + w - px), y, px, h, BorderColor, pDevice);
}
//---------------------------------------------------------------------------------------------
int teste00;
int teste01;
int teste02;
int teste03;
int teste04;
//---------------------------------------------------------------------------------------------

/*int Drawing = 0;
int Mpos = 0;
int Mmax = 0;
int DrawFont = 1;
int Mvisible = 1;
int Mysize = 23; // Text Dist Up Down
int Mxofs = 180;// Text Dist Right Left // 250
int my = 20; // Menu Dist Up Down
int	mx = 20; // Menu Dist Right Left
char Mtitle[87] = "";*/
//---------------------------------------------------------------------------------------------
int	RainbowR		= 100;
int	RainbowG		= 100;
int	RainbowB		= 100;
float RainbowTexts	= 100;
//---------------------------------------------------------------------------------------------
void DoRainBow()
{
	if(RainbowTexts!=100){
		RainbowR-=2,RainbowG-=3,RainbowB-=3;
	}
	if(RainbowTexts!=255){
		RainbowR+=2,RainbowG+=3,RainbowB+=4;
	}
}
//---------------------------------------------------------------------------------------------
#define	RAINBOW			D3DCOLOR_ARGB(255, RainbowR, RainbowG, RainbowB)
#define BLACK			D3DCOLOR_ARGB(255, 000, 000, 000)
#define TRANSPARANT		D3DCOLOR_ARGB(140, 000, 000, 000)
#define WHITE			D3DCOLOR_ARGB(255, 255, 255, 255)
#define RED				D3DCOLOR_ARGB(255, 255, 000, 000)
#define GREEN			D3DCOLOR_ARGB(255, 000, 255, 000)
#define YELLOW			D3DCOLOR_ARGB(255, 255, 255, 000) 
#define ORANGE			D3DCOLOR_ARGB(255, 255, 125, 000)
#define BLUE			D3DCOLOR_ARGB(255, 000, 000, 255)
#define GREY			D3DCOLOR_ARGB(255, 128, 128, 128)
#define PINK			D3DCOLOR_XRGB(255, 000, 255)
#define SKYBLUE			D3DCOLOR_ARGB(255, 0,   180, 255)
#define DEEPSKYBLUE     D3DCOLOR_ARGB(255, 30,  144, 255)
#define GREEN2			D3DCOLOR_ARGB(100, 000, 255, 000)
//---------------------------------------------------------------------------------------------
#define	COLORBORDER		RED
#define	COLORBOX		TRANSPARANT
#define	COLORFOLDER		BLACK
#define	COLORITEM		WHITE
#define	COLORTEXT		BLUEE
#define	COLORON			RAINBOW
#define	COLOROFF		GREEN
#define	COLORCURENT		RAINBOW

int MenuFolder[100];
int Drawing			= 0;
int Mpos			= 0;
int Mmax			= 0;
int DrawFont		= 1;
int Mvisible		= 1;
int Mysize			= 17;
int Mxofs			= 165;
int my				= 60;
int	mx				= 20;
char Header	[88]= "Mr.TheGhostEvolutions";
char Information [88]= "Information";
char Footer	[88]= "WA Dikk Fernandesh";
//---------------------------------------------------------------------------------------------
#define MENUMAXINDEX	100
#define MENUFOLDER		1
#define MENUTEXT		2
#define MENUITEM		3
#define	MENUCAT			4
//---------------------------------------------------------------------------------------------
#define VK_4           0x34
//---------------------------------------------------------------------------------------------
struct{
int  *var;
int  maxvalue;
int  typ;
char *txt;
char **opt;
}
//---------------------------------------------------------------------------------------------
D3MENU[MENUMAXINDEX];
//---------------------------------------------------------------------------------------------
void AddItem(char *txt, char **opt, int *var, int maxvalue, int typ)
{
	D3MENU[Mmax].typ=typ;
	D3MENU[Mmax].txt=txt;
	D3MENU[Mmax].opt=opt;
	D3MENU[Mmax].var=var;
	D3MENU[Mmax].maxvalue=maxvalue;
	Mmax++;
}
//---------------------------------------------------------------------------------------------
void AddText(char *txt, char *opt)
{
	D3MENU[Mmax].typ=MENUTEXT;
	D3MENU[Mmax].txt=txt;
	D3MENU[Mmax].opt=(char **)opt;
	D3MENU[Mmax].var=0;
	D3MENU[Mmax].maxvalue=0;
	Mmax++;
}
//---------------------------------------------------------------------------------------------
char* cFPS(int en)
{
	static int	 FPScounter = 0;
	static float FPSfLastTickCount = 0.0f;
	static float FPSfCurrentTickCount;
	static char  cfps[10] = "";
	if(!en)
	{
		FPSfCurrentTickCount = clock() * 0.001f;
		FPScounter++;

		if((FPSfCurrentTickCount - FPSfLastTickCount) > 1.0f)
		{
			FPSfLastTickCount = FPSfCurrentTickCount;
			sprintf(cfps,"%d FPS",FPScounter);
			FPScounter = 0;
		}
	}
	return cfps;
}
//---------------------------------------------------------------------------------------------
char* cDATE(void)
{
	struct tm * current_tm;
	time_t current_time;time (&current_time);
	current_tm = localtime (&current_time);
	char *month	[]={"Jan.","Feb.","Mar.","Apr.","May","June","July","Aug.","Sept.","Oct.","Nov.","Dec."};
	char *logbuf = new char[ 256 ];
	sprintf( logbuf, "%s %02d, 20%d |",month[current_tm->tm_mon],current_tm->tm_mday,current_tm->tm_year-100);
	return logbuf;
}
//---------------------------------------------------------------------------------------------
char* GetTime()
{
	struct tm * current_tm;
	time_t current_time;
	time (&current_time);
	current_tm = localtime(&current_time);
	char *logbuf = new char[ 256 ];
	sprintf(logbuf, "%02d:%02d:%02d", current_tm->tm_hour, current_tm->tm_min, current_tm->tm_sec );
	return logbuf;
}
//-----------------------------------------------------------------------------------------------------------------------------------------
char* GetIP()
{
	PIP_ADAPTER_INFO AdapterInfo;
	DWORD dwBufLen = sizeof(AdapterInfo);
	char *mac_addr = (char*)malloc(17);

	AdapterInfo = (IP_ADAPTER_INFO *) malloc(sizeof(IP_ADAPTER_INFO));
	if (AdapterInfo == NULL)
	{
		printf("Error allocating memory needed to call GetAdaptersinfo\n");
	}
	if (GetAdaptersInfo(AdapterInfo, &dwBufLen) == ERROR_BUFFER_OVERFLOW)
	{
		AdapterInfo = (IP_ADAPTER_INFO *) malloc(dwBufLen);
		if (AdapterInfo == NULL)
		{
			printf("Error allocating memory needed to call GetAdaptersinfo\n");
		}
	}
	if (GetAdaptersInfo(AdapterInfo, &dwBufLen) == NO_ERROR)
	{
		PIP_ADAPTER_INFO pAdapterInfo = AdapterInfo;// Contains pointer to current adapter info
		do {
			sprintf(mac_addr, "%02X:%02X:%02X:%02X:%02X:%02X",
			pAdapterInfo->Address[0], pAdapterInfo->Address[1],
			pAdapterInfo->Address[2], pAdapterInfo->Address[3],
			pAdapterInfo->Address[4], pAdapterInfo->Address[5]);
			//printf("Ip Adress : %s\n", pAdapterInfo->IpAddressList.IpAddress.String/*, mac_addr*/);
			return pAdapterInfo->IpAddressList.IpAddress.String;

			printf("\n");
			pAdapterInfo = pAdapterInfo->Next;        
		} while(pAdapterInfo);                        
	}
	free(AdapterInfo);
}
//----------------------------------------------------------------------------------------
char* GetMAC2()
{
	PIP_ADAPTER_INFO AdapterInfo;
	DWORD dwBufLen = sizeof(AdapterInfo);
	char *mac_addr = (char*)malloc(17);

	AdapterInfo = (IP_ADAPTER_INFO *) malloc(sizeof(IP_ADAPTER_INFO));
	if (AdapterInfo == NULL)
	{
		printf("Error allocating memory needed to call GetAdaptersinfo\n");
	}
	if (GetAdaptersInfo(AdapterInfo, &dwBufLen) == ERROR_BUFFER_OVERFLOW)
	{
		AdapterInfo = (IP_ADAPTER_INFO *) malloc(dwBufLen);
		if (AdapterInfo == NULL)
		{
			printf("Error allocating memory needed to call GetAdaptersinfo\n");
		}
	}
	if (GetAdaptersInfo(AdapterInfo, &dwBufLen) == NO_ERROR)
	{
		PIP_ADAPTER_INFO pAdapterInfo = AdapterInfo;// Contains pointer to current adapter info
		do {
			sprintf(mac_addr, "%02X:%02X:%02X:%02X:%02X:%02X",
			pAdapterInfo->Address[0], pAdapterInfo->Address[1],
			pAdapterInfo->Address[2], pAdapterInfo->Address[3],
			pAdapterInfo->Address[4], pAdapterInfo->Address[5]);
			//printf("Ip Adress : %s\nSerial MAC: %s\n", pAdapterInfo->IpAddressList.IpAddress.String, mac_addr);
			return mac_addr;

			printf("\n");
			pAdapterInfo = pAdapterInfo->Next;        
		} while(pAdapterInfo);                        
	}
	free(AdapterInfo);
}
/*------------------------------------------- Declaration Time ------------------------------------------------------*/
void MenuBox(float x, float y, LPDIRECT3DDEVICE9 pDevice)
{
	DrawTransparentBox(x-5, y+20, 190,(Mmax*17)+1, TRANSPARANT, pDevice);
	DrawTransparentBox(x-5, 50+(Mmax*17), 190, 18, TRANSPARANT, pDevice);
	DrawTransparentBox(x-5, y-2, 190, 18, TRANSPARANT, pDevice);
	DrawBox(x-5, y-2, 175, 18, D3DCOLOR_ARGB(0,0,0,0), pDevice);
	DrawBorder(x-5, y-2, 175, 18, 1, GREEN, pDevice);
	DrawBox(x-5, y+20, 175,(Mmax*17)+2, D3DCOLOR_ARGB(0,0,0,0), pDevice);
	DrawBorder(x-5, y+20, 175, (Mmax*17)+2, 1, GREEN, pDevice);
	/*DrawTransparentBox(x-5, y+20, 190,(Mmax*17)+1, TRANSPARANT, pDevice);
	DrawTransparentBox(x-5, 50+(Mmax*17), 190, 18, TRANSPARANT, pDevice);
	DrawTransparentBox(x-5, y-2, 190, 18, TRANSPARANT, pDevice);
	DrawBox(x-5, y-2, 175, 18, D3DCOLOR_ARGB(0,0,0,0), pDevice);
	DrawBorder(x-5, y-2, 175, 18, 1, SKYBLUE, pDevice);
	DrawBox(x-5, y+20, 175,(Mmax*17)+2, D3DCOLOR_ARGB(0,0,0,0), pDevice);
	DrawBorder(x-5, y+20, 175, (Mmax*17)+2, 1, SKYBLUE, pDevice);*/
}

#define cCallHeader        "Lets CIT"

void MenuShow(float x, float y, LPDIRECT3DDEVICE9 pDevice)
{
	int i, val;
	DWORD color;
	SetRect( &rect, x+Mxofs/2, y, x+Mxofs /2 , y );
	if(!Mvisible) return;
	//DrawBorder(x-5, y-3, 175, (Mmax*17)+27, 1, RED, pDevice);
	if (cCallHeader[0]) 
	{	
		g_pFont->DrawText(NULL, cCallHeader, -1,&rect,DT_NOCLIP | DT_CENTER, GREEN);
		y+=Mysize+5;
	}
	for (i=0; i<Mmax; i++) 
	{
		val=(D3MENU[i].var)?(*D3MENU[i].var):0;
		if (i==Mpos){
			color=ORANGE;
			DrawBorder(x-5, y-2, 175, 18, 1, RAINBOW, pDevice);
		}
		else if (D3MENU[i].typ==MENUFOLDER){
			color=(val)?ORANGE:GREEN;
		}
		else if (D3MENU[i].typ==MENUTEXT){
			color=YELLOW;
		}
		else
		color=(val)?RED:WHITE;
		SetRect( &rect3, x, y, x , y );
		SetRect( &rect2, x+Mxofs, y, x+Mxofs , y );
		g_pFont->DrawText(NULL,D3MENU[i].txt,-1,&rect3, DT_NOCLIP,color);
		if (D3MENU[i].opt) {
			if (D3MENU[i].typ==MENUTEXT)
				g_pFont->DrawText(NULL,(char *)D3MENU[i].opt,-1,&rect2, DT_NOCLIP | DT_RIGHT, color);
			else
				g_pFont->DrawText(NULL,(char *)D3MENU[i].opt[val],-1,&rect2, DT_NOCLIP | DT_RIGHT, color);
		}
		y+=Mysize;
	}
	MenuBox(mx,my,pDevice);
}

int MoveD3D9;
void MenuNav(void)
{
	if (IsKeyPressed(VK_INSERT, 0)&1){
		Mvisible=(!Mvisible);
	}
	if (!Mvisible) return;
	if(MoveD3D9 && GetAsyncKeyState(VK_LCONTROL))
	{
		POINT Mpos;
		GetCursorPos(&Mpos);
		ScreenToClient(GetForegroundWindow(), &Mpos);
		mx = Mpos.x;
		my = Mpos.y+2;
	}
	if (IsKeyPressed(VK_UP, 0)&1)
	{
		do{
			Mpos--;
			if (Mpos<0)  Mpos=Mmax-1;
		}
		while (D3MENU[Mpos].typ==MENUTEXT);	
	}
	else if (IsKeyPressed(VK_DOWN, 0)&1)
	{
		do{
			Mpos++;
			if (Mpos==Mmax) Mpos=0;
		}
		while (D3MENU[Mpos].typ==MENUTEXT);		
	}
	else if (D3MENU[Mpos].var)
	{
		int dir=0;
		if((IsKeyPressed(VK_LEFT, 0)&1) && *D3MENU[Mpos].var > 0) dir=-1;
		if((IsKeyPressed(VK_RIGHT, 0)&1) && *D3MENU[Mpos].var < (D3MENU[Mpos].maxvalue-1)) dir=1;
		if(dir)
		{
			*D3MENU[Mpos].var += dir;
			if (D3MENU[Mpos].typ==MENUFOLDER) Mmax=0;
			if (D3MENU[Mpos].typ==MENUCAT) Mmax=0;  
		}
	}
}
//---------------------------------------------------------------------------------------------
char *Moptfolder    [] = {"[+]", "[-]"};
char *Moptonoff     [] = {"OFF", "ON"};
char *MoptKlik		[] = {"OFF", "Klik Kiri"};
char *Moptmulty		[] = {" OFF", "50%", "100%"};
char *MoptChams		[] = {"OFF", "Light", "Ghost", "Phantom"};
char *Moptmd3d9		[] = {" OFF", " Press Ctrl+ Click Kiri"};
char *Moptbullet	[] = {" Head", " Body"};
char *Moptspeed	    [] = {" OFF", " 1x", " 2x","3x","4x","5x","6x","7x","8x","9x","10"};
char *MoptKeys      [] = {" OFF","Auto", "L-Click", "R-Click", "Ctrl", "Shift", "Alt"};
char *AimEnable     [] = {" OFF","Auto","Rapid"};
char *MoptBrust     [] = { " OFF","5", "10", "25", "50", "100"};
char *Moptonoff1	[] = {" OFF"};
/*_________________________MENU__________________________________________________*/
int Direct3D;
int Info;
int AutoBundi;
int Cross;
int Hard;
int Medium;
int Memory;
int AutoReady;
int DontSmoke;
int WHClean;
int Chams;
int WallHack;
int GBHack;
int Player;
int NoRecoil3;
int FastPlant;
int Accuracy;
int AimVisibleCheck;
int RankGM;
int DCEnemy;
int BugUnyu;
int AutoHeadshot;
int AimFire;
int AntiKick;
void RebuildMenu(LPDIRECT3DDEVICE9 pDevice)
{
	AddItem("| Information |", Moptfolder, &Info , 2, MENUFOLDER);
    if(Info)
	 {
	AddText("- Show Date				  " , cDATE());
	AddText("- Show Time				  " , GetTime());
	//AddText("- Show MAC                   " , GetMAC2());
    //AddText("- Show IP                    " , GetIP());
    AddText("- Username                   "	, ComputerName );
	AddText("- Windows                    "	, OS_Version );
	AddText("Admin Cheat"     ,"Syavif Ramadhan");
	}
	AddItem("DirectMode", Moptfolder, &Direct3D, 2, MENUFOLDER);
	if(Direct3D)
	{
		AddItem("[<•>] Move D3D9                            " , MoptKlik , &MoveD3D9, 2, MENUCAT);
		AddItem("[<•>] CrossHair                            " , Moptonoff,  &Cross			, 3,  MENUCAT);
		AddItem("[<•>] WallHack                             " , Moptonoff,  &WallHack			, 2,  MENUCAT);
		AddItem("[<•>] WH Clean                             " , Moptonoff,  &WHClean			, 2,  MENUCAT);
		AddItem("[<•>] WH Chams                             " , MoptChams,  &Chams			, 4,  MENUCAT);
		AddItem("[<•>] No Smoke                             " , Moptonoff,  &DontSmoke		, 2,  MENUCAT);

	}
	AddItem("Memory"			, Moptfolder, &Memory	, 2, MENUFOLDER);
	if(Memory)
	{
	   AddItem("[<•>] NoRecoil++", Moptonoff, &NoRecoil3, 3, MENUCAT);
	   AddItem("[<•>] Jump Hack                          ", Moptonoff, &JumpHack, 2, MENUCAT);
		if(JumpHack)
		{
			AddItem(" [<•>] Super Jump                    ", Moptonoff, &FLYHACK100, 2, MENUCAT);
		}
		if(FLYHACK100)
		{
		AddItem("[<•>] Fly Hack", Moptonoff, &FlyHack, 2, MENUCAT);
		}
	    AddItem("[<•>] No Fall Demage"   , Moptonoff, &fallfunc, 2, MENUCAT);
	    AddItem("[<•>] Accuracy", Moptonoff, &Accuracy, 2,  MENUCAT);
	    AddItem("[<•>] Fast Change", Moptmulty, &FastSwith, 3, MENUCAT);
		AddItem("[<•>] Fast Reload", Moptmulty, &Reloadnew, 3, MENUCAT);
		AddItem("[<•>] Fast Respawn", Moptmulty, &RespawnFunc, 3, MENUCAT);
		AddItem("[<•>] Move Speed++"  , Moptonoff, &agilidadfunc, 2,MENUCAT);
		AddItem("[<•>] HP Extract++", Moptonoff, &IntenHP, 3, MENUCAT);
		//AddItem("[<•>] No Recoil V                      ", Moptonoff, &NoRecoil3, 2, MENUCAT);
	}

	AddItem("Hard", Moptfolder, &Hard, 2, MENUFOLDER);
	if(Hard)
	{
	   AddItem("[<•>] AimLock"     , Moptonoff, &AimBot, 2,MENUCAT);
	   AddItem("[<•>] Lock Target"      , Moptbullet, &TargetLock, 2,MENUCAT);
	}

	AddItem("Medium", Moptfolder, &Medium, 2, MENUFOLDER);
	if(Medium)
	{
	   AddItem("[<•>] AutoKoneksi", Moptonoff,  &DCEnemy, 2,  MENUCAT);
	   AddItem("[<•>] Bruff Knife", Moptonoff, &MultiSnife, 2, MENUCAT);
	   AddItem("[<•>] AutoReady", Moptonoff   , &AutoReady, 2, MENUCAT);
	   AddItem("[<•>] AutoBundir", Moptonoff   , &AutoBundi, 2, MENUCAT);
	}
	AddItem("Extram", Moptfolder, &GBHack, 2, MENUFOLDER);
	if(GBHack)
	{
		AddItem("[<•>] Magnet"     , Moptonoff1, &Magnet, 1,MENUCAT);
		AddText("Tutorial Menggunakan Magnet","");
		AddText("1.Onkan Fiture Magnet Pas Mati/Death","");
		AddText("2.Gunakan Menggunakan Bom/C4(k400)","");
		AddText("3.Ofkan Kembali Selesai Menggunakan Fiture Magnet","");
	}
}
void DrawDirect3D(LPDIRECT3DDEVICE9 pDevice)
{
	if (DrawFont == 1){
		D3DXCreateFontA(pDevice, 13, 0, FW_BOLD, 1, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Tahoma", &pFont);
		D3DXCreateFontA(pDevice, 15, 0, FW_NORMAL, 0, 0, DEFAULT_CHARSET, OUT_TT_ONLY_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Hud_Small_Font", &g_pFont);
		D3DXCreateLine(pDevice,&g_pLine);
		D3DXCreateSprite(pDevice, &textSprite);
		DrawFont = 0;
	}
}

void DrawMenuD3D(LPDIRECT3DDEVICE9 pDevice)
{
	if (Drawing == 0){
		if(Mmax==0) 
		RebuildMenu(pDevice);
		MenuShow(mx,my,pDevice);
		MenuNav();
	}
}