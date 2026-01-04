
#include <windows.h>
#include "StdAfx.h"
#include "Menu.h"
#include "detours.h"
#include "X0r.h"

#include <stdio.h>
#include <process.h>



LPDIRECT3DDEVICE9 NewDevice;
DWORD pEndScene = 0;
LPDIRECT3DTEXTURE9 Redd;
LPDIRECT3DTEXTURE9 Bluee;
//---------------------------------------------------------------------------------------------

typedef HRESULT(WINAPI* tEndScene)(LPDIRECT3DDEVICE9 pDevice);
tEndScene oEndScene = NULL;

//---------------------------------------------------------------------------------------------
typedef HRESULT(WINAPI* tDrawIndexedPrimitive)(LPDIRECT3DDEVICE9 pDevice, D3DPRIMITIVETYPE PrimType, INT BaseVertexIndex, UINT MinVertexIndex, UINT NumVertices, UINT startIndex, UINT primCount);
tDrawIndexedPrimitive oDrawIndexedPrimitive = NULL;
//---------------------------------------------------------------------------------------------
typedef HRESULT(WINAPI* tReset)(LPDIRECT3DDEVICE9 pDevice, D3DPRESENT_PARAMETERS* pPresentationParameters);
tReset oReset = NULL;
//---------------------------------------------------------------------------------------------
bool first = true;
bool checkon = false;
/*------------------------------------------- Declaration DrawIndexPrim ------------------------------------------------------*/
HRESULT WINAPI hkDrawIndexedPrimitive(LPDIRECT3DDEVICE9 pDevice, D3DPRIMITIVETYPE PrimType,INT BaseVertexIndex,UINT MinVertexIndex,UINT NumVertices,UINT startIndex,UINT primCount)
{
	//if(stateReset[1] == true)
		//goto skipDIP;
	//if(IsInBattle()){	
		if(WHClean || Chams){
			if(allp2){  
				//pDevice->Clear(0, 0, D3DCLEAR_ZBUFFER, D3DCOLOR_XRGB(0, 0, 0), 1.0f, 0);
				if(Chams){
					if(Chams == 1){ //Light Chams
						pDevice->SetRenderState(D3DRS_ZENABLE,false);
						if(PlayerTerorist||TeroHead||C5||K400)pDevice->SetTexture(0,Redd);
						if(PlayerCT||CTHead)pDevice->SetTexture(0,Bluee);
						oDrawIndexedPrimitive(pDevice, PrimType, BaseVertexIndex, MinVertexIndex, NumVertices, startIndex, primCount);
						pDevice->SetRenderState(D3DRS_ZENABLE,true);

					}
					if(Chams == 2){ //Ghost Chams
						pDevice->SetRenderState(D3DRS_ALPHABLENDENABLE,true);
						pDevice->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_INVDESTCOLOR);
						pDevice->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_INVSRCCOLOR);
						pDevice->SetRenderState(D3DRS_ZENABLE,false);	
						oDrawIndexedPrimitive(pDevice, PrimType, BaseVertexIndex, MinVertexIndex, NumVertices, startIndex, primCount);
						pDevice->SetRenderState(D3DRS_ALPHABLENDENABLE,true);
						pDevice->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_INVDESTCOLOR);
						pDevice->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_INVSRCCOLOR);
						pDevice->SetRenderState(D3DRS_ZENABLE,true);
					}
					if(Chams == 3){ //Phantom Chams
						pDevice->SetRenderState(D3DRS_ALPHABLENDENABLE,true);
						pDevice->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_INVDESTCOLOR);
						pDevice->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_INVSRCALPHA);
						pDevice->SetRenderState(D3DRS_ZENABLE,false);
						oDrawIndexedPrimitive(pDevice, PrimType, BaseVertexIndex, MinVertexIndex, NumVertices, startIndex, primCount);
						pDevice->SetRenderState(D3DRS_ALPHABLENDENABLE,true);
						pDevice->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_INVDESTCOLOR);
						pDevice->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_INVSRCALPHA);
						pDevice->SetRenderState(D3DRS_ZENABLE,false);
					}
				}
				else
				{
					pDevice->SetRenderState(D3DRS_ZENABLE, false);
					oDrawIndexedPrimitive(pDevice, PrimType, BaseVertexIndex, MinVertexIndex, NumVertices, startIndex, primCount);
					pDevice->SetRenderState(D3DRS_ZENABLE, true);
				}
			}
		}

		if(DontSmoke)
			if((NumVertices == 192) || (NumVertices == 256))return D3D_OK;

		if(DontSmoke)pDevice->SetRenderState(D3DRS_FOGENABLE, false);

	  if(WallHack)
       {
         if(WallHack){
       pDevice->SetRenderState(D3DRS_ZENABLE, 0);
        oDrawIndexedPrimitive(pDevice, PrimType, BaseVertexIndex, MinVertexIndex, NumVertices, startIndex, primCount);
         pDevice->SetRenderState(D3DRS_ZENABLE, 1);
         }
	  }
	//}
//skipDIP:
	//oDrawIndexedPrimitive = (tDrawIndexedPrimitive)GetOriginalDIP();
	return oDrawIndexedPrimitive(pDevice,PrimType,BaseVertexIndex,MinVertexIndex,NumVertices,startIndex,primCount);
}
//---------------------------------------------------------------------------------------------
void CallGBMode(IDirect3DDevice9 *pDevice)
{
	if(AutoReady)
	{
		if (GetStageGame() == AWAITING) 
		{
			switch(AutoReady)
			{
				case 1: TimeReady=500 ; break;
				case 2: TimeReady=1500; break;
				case 3: TimeReady=2500; break;
				case 4: TimeReady=3500; break;
				case 5: TimeReady=4500; break;
			}
			MouseMoveAbsolute(TimeReady,buffer, Xx, Yy);
		}
	}
//==============================================================================================================================================
	if(AutoBundi)
	{
		//if(IsInBattle)
		{
			if (Tick <= GetTickCount())
      	  		{
					keybd_event(VK_4, 0x85, 0, 0);
					mouse_event(MOUSEEVENTF_LEFTDOWN, 1024, 1024, 0, 0);
					keybd_event(VK_RETURN, 0x9C, 0, 0);
					Tick = GetTickCount() + 1350 ;
				}
			else
			{
				mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
				keybd_event(VK_4, 0x85, KEYEVENTF_KEYUP, 0);
				keybd_event(VK_RETURN, 0x9C, KEYEVENTF_KEYUP, 0);
			}
		}
	}
}
//==============================================================================================================================================
HRESULT WINAPI hkReset(LPDIRECT3DDEVICE9 pDevice, D3DPRESENT_PARAMETERS* pPresentationParameters)
{
	if (pFont)
		pFont->OnLostDevice();

	if (g_pFont)
		g_pFont->OnLostDevice();

	if (fName)
		fName->OnLostDevice();

	if (pLine)
		pLine->OnLostDevice();

	if (oReset == D3D_OK)
	{
		if (pFont)pFont->OnResetDevice();

		if (g_pFont)g_pFont->OnResetDevice();

		if (fName)fName->OnResetDevice();

		if (pLine)pLine->OnResetDevice();
	}

	return oReset(pDevice, pPresentationParameters);
}
//==============================================================================================================================================
LPDIRECT3DDEVICE9 g_pDevice = 0;

void ReFont(LPDIRECT3DDEVICE9 pDevice)
{
	if (g_pDevice != pDevice)
	{
		g_pDevice = pDevice;
		try
		{
			if (pFont != 0)
				pFont->Release();
		}
		catch (...) {}
		pFont = 0;
		D3DXCreateFontA(pDevice, 15, 0, FW_BOLD, 0, 0, DEFAULT_CHARSET, OUT_TT_ONLY_PRECIS, PROOF_QUALITY, DEFAULT_PITCH | FF_DONTCARE, /*Arial*/XorStr<0xCB, 6, 0xEDA625D5>("\x8A\xBE\xA4\xAF\xA3" + 0xEDA625D5).s, &pFont);
		D3DXCreateLine(pDevice, &pLine);

	}
}
//==============================================================================================================================================
int Active = 0;

int Current = true;
int Show = false;
bool createfont = true;
//==============================================================================================================================================
void DrawLine4(float x, float y, float x2, float y2, float width, DWORD color)
{
	D3DXVECTOR2 vLine[2];
	pLine->SetWidth(width);
	pLine->SetAntialias(false);
	pLine->SetGLLines(true);
	vLine[0].x = x;
	vLine[0].y = y;
	vLine[1].x = x2;
	vLine[1].y = y2;
	pLine->Begin();
	pLine->Draw(vLine, 2, color);
	pLine->End();
}
//==============================================================================================================================================
HRESULT WINAPI hkEndScene(LPDIRECT3DDEVICE9 pDevice)
{
	while (!npDevice) {
		npDevice = pDevice;
	}
	//---------------------------------------------------------------------------------------------
	float ScreenCenterX = (Viewport.Width / 2.0f);
	float ScreenCenterY = (Viewport.Height / 2.0f);
	float ScreenBottomY = (Viewport.Height);
	//---------------------------------------------------------------------------------------------
	pDevice->GetViewport(&g_ViewPort);
	DrawDirect3D(pDevice);
	DrawMenuD3D(pDevice);
	//---------------------------------------------------------------------------------------------
	if(Cross)
	{
		D3DVIEWPORT9 viewP;
		pDevice->GetViewport( &viewP );
		DWORD ScreenCenterX = viewP.Width / 2; 
		DWORD ScreenCenterY = viewP.Height / 2; 

		D3DRECT rec1 = {ScreenCenterX-35, ScreenCenterY, ScreenCenterX+ 35, ScreenCenterY+1};
		D3DRECT rec2 =	{ScreenCenterX, ScreenCenterY-35, ScreenCenterX+ 1,ScreenCenterY+35};  

		if(Cross==1)
		{	
			D3DRECT rec10 = {ScreenCenterX-6, ScreenCenterY, ScreenCenterX+ 6, ScreenCenterY+1};
			D3DRECT rec11 = {ScreenCenterX, ScreenCenterY-6, ScreenCenterX+ 1,ScreenCenterY+6};  
			pDevice->Clear( 1, &rec10, D3DCLEAR_TARGET, D3DXCOLOR(0.0, 1.0, 0.0, 1.0), 0,  0 );// green
			pDevice->Clear( 1, &rec11, D3DCLEAR_TARGET, D3DXCOLOR(0.0, 1.0, 0.0, 1.0), 0,  0 );

			D3DRECT rec12 = {ScreenCenterX-4, ScreenCenterY, ScreenCenterX+ 4, ScreenCenterY+1};
			D3DRECT rec13 = {ScreenCenterX, ScreenCenterY-4, ScreenCenterX+ 1,ScreenCenterY+4};  
			pDevice->Clear( 1, &rec12, D3DCLEAR_TARGET, D3DXCOLOR(1.0, 1.0, 0.0, 1.0), 0,  0 );// yellow
			pDevice->Clear( 1, &rec13, D3DCLEAR_TARGET, D3DXCOLOR(1.0, 1.0, 0.0, 1.0), 0,  0 );

			D3DRECT rec16 = {ScreenCenterX-1, ScreenCenterY, ScreenCenterX+ 1, ScreenCenterY+1};
			D3DRECT rec17 = {ScreenCenterX, ScreenCenterY-1, ScreenCenterX+ 1,ScreenCenterY+1};  
			pDevice->Clear( 1, &rec16, D3DCLEAR_TARGET, D3DXCOLOR(1.0, 0.0, 0.0, 1.0), 0,  0 );//red
			pDevice->Clear( 1, &rec17, D3DCLEAR_TARGET, D3DXCOLOR(1.0, 0.0, 0.0, 1.0), 0,  0 );
		}
		if(Cross==2)
		{	
			D3DRECT rec16 = {ScreenCenterX-2, ScreenCenterY-2, ScreenCenterX+ 2, ScreenCenterY+2};
			D3DRECT rec17 = {ScreenCenterX-2, ScreenCenterY-2, ScreenCenterX+ 2,ScreenCenterY+2};  
			pDevice->Clear( 1, &rec16, D3DCLEAR_TARGET, D3DXCOLOR(1.0, 0.0, 0.0, 1.0), 0,  0 );//red
			pDevice->Clear( 1, &rec17, D3DCLEAR_TARGET, D3DXCOLOR(1.0, 0.0, 0.0, 1.0), 0,  0 );
		}
	}
	if(IsKeyPressed(VK_F12, 0)&1)
	{
		ExitProcess(0);
	}
	return oEndScene(pDevice);
}
//==============================================================================================================================================
//==============================================================================================================================================

	#define TESTETHREAD(tttt) _beginthreadex(0, 0, tttt, 0, 0, 0);
//==============================================================================================================================================
/*------------------------------------------- Declaration AsmHookEngine ------------------------------------------------------*/
//==============================================================================================================================================
IDirect3D9 *pD3D;
void __fastcall HookD3D9VIIP()
{
	while(!pD3D){pD3D=HookDirect3DCreate9();}
	DWORD *VD3D			= (DWORD*)pD3D; 
	VD3D				= (DWORD*)VD3D[0]; 
	//----------------------------------------------------------------------------//
	oReset    = (tReset)    DetourFunction((PBYTE)VD3D[16], (PBYTE)hkReset   );
	oEndScene = (tEndScene) DetourFunction((PBYTE)VD3D[42], (PBYTE)hkEndScene);
	oDrawIndexedPrimitive = (tDrawIndexedPrimitive) DetourFunction((PBYTE)VD3D[82], (PBYTE)hkDrawIndexedPrimitive); 
	//CallInFiture(HookSetEvent);Hook Berbayar Bro :)
	//CallInFiture(HookAntiDC);Hook Berbayar Bro :)
	//CallInFiture(HookVIIP);Hook Berbayar Bro :)
}

/*--------------------------------------- Declaration Caller AllThread --------------------------------------------------*/
BOOL WINAPI DllMain ( HMODULE hAdd, DWORD dwReason, LPVOID lpReserved )
{
	DisableThreadLibraryCalls(hAdd);
	if (dwReason==DLL_PROCESS_ATTACH)
	{
		//ProtectActive();
		Beep(1000,100);
		CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)HookD3D9VIIP,NULL,NULL,NULL);
		CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)UserInformation, NULL, NULL, NULL);
		MessageBoxA(NULL,"Cheat Aktif","Information!",MB_YESNO);
	}
	return TRUE;
}