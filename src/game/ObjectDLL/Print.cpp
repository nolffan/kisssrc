// Print.cpp -- the text that the server sends to the clients and to the console.
//
// object.lto 0x100f8890 to 0x100f9000. The names are ours.

#include <stdio.h>
#include <stdarg.h>
#include <math.h>
#include "Print.h"
#include "../Shared/MsgIds.h"
#include "ServerShell.h"

extern ServerDE	*g_pServerDE;

static LMessage	*g_pNewMessage;			// 0x10168a64
static char		g_szText[0x800];		// 0x10168a68


void DebugPrintf(char *pFormat, ...)
{
}


void ConsolePrintf(char *pFormat, ...)
{
	va_list args;
	va_start(args, pFormat);
	_vsnprintf(g_szText, sizeof(g_szText)-1, pFormat, args);
	va_end(args);

	g_pServerDE->CPrint(g_szText);
}


LMessage* CreateMessage()
{
	g_pNewMessage = 0;
	g_pServerDE->Common()->CreateMessage(g_pNewMessage);
	return g_pNewMessage;
}


// The unit is 1/8 second. 0 is 1/8 second.
DBYTE TimeToByte(float fTime)
{
	if(fTime < 0.125f)
		fTime = 0.125f;
	else if(fTime > 32.0f)
		fTime = 32.0f;

	return (DBYTE)(floor(fTime * 8.0f) - 1.0);
}


void PrintText(HCLIENT hClient, DBYTE nFlags, DBYTE nColor, float fTime, char *pFormat, ...)
{
	va_list args;
	va_start(args, pFormat);
	_vsnprintf(g_szText, sizeof(g_szText)-1, pFormat, args);
	va_end(args);

	if(g_pServerShell->m_bServerApp == true)
		ConsolePrintf(g_szText);

	LMessage *pMsg = CreateMessage();
	pMsg->WriteByte(nFlags);
	if(nFlags & 2)
		pMsg->WriteByte(TimeToByte(fTime));
	if(nFlags & 4)
		pMsg->WriteByte(nColor);
	pMsg->WriteString(g_szText);
	g_pServerDE->SendToClient(*pMsg, MSG_TEXT, hClient, DTRUE);
	pMsg->Release();
}


void PrintColor(HCLIENT hClient, DBYTE nColor, float fTime, char *pFormat, ...)
{
	va_list args;
	va_start(args, pFormat);
	_vsnprintf(g_szText, sizeof(g_szText)-1, pFormat, args);
	va_end(args);

	if(g_pServerShell->m_bServerApp == true)
		ConsolePrintf(g_szText);

	LMessage *pMsg = CreateMessage();
	pMsg->WriteByte(6);
	pMsg->WriteByte(TimeToByte(fTime));
	pMsg->WriteByte(nColor);
	pMsg->WriteString(g_szText);
	g_pServerDE->SendToClient(*pMsg, MSG_TEXT, hClient, DTRUE);
	pMsg->Release();
}


void PrintColor2(HCLIENT hClient, DBYTE nColor, float fTime, char *pFormat, ...)
{
	va_list args;
	va_start(args, pFormat);
	_vsnprintf(g_szText, sizeof(g_szText)-1, pFormat, args);
	va_end(args);

	LMessage *pMsg = CreateMessage();
	pMsg->WriteByte(0x17);
	pMsg->WriteByte(TimeToByte(fTime));
	pMsg->WriteByte(nColor);
	pMsg->WriteString(g_szText);
	g_pServerDE->SendToClient(*pMsg, MSG_TEXT, hClient, DTRUE);
	pMsg->Release();
}


void PrintColor3(HCLIENT hClient, DBYTE nColor, float fTime, char *pFormat, ...)
{
	va_list args;
	va_start(args, pFormat);
	_vsnprintf(g_szText, sizeof(g_szText)-1, pFormat, args);
	va_end(args);

	LMessage *pMsg = CreateMessage();
	pMsg->WriteWord(0x1b6);
	pMsg->WriteByte(TimeToByte(fTime));
	pMsg->WriteByte(nColor);
	pMsg->WriteString(g_szText);
	g_pServerDE->SendToClient(*pMsg, MSG_TEXT, hClient, DTRUE);
	pMsg->Release();
}


void PrintCenter(HCLIENT hClient, float fTime, char *pFormat, ...)
{
	va_list args;
	va_start(args, pFormat);
	_vsnprintf(g_szText, sizeof(g_szText)-1, pFormat, args);
	va_end(args);

	LMessage *pMsg = CreateMessage();
	pMsg->WriteByte(0x46);
	pMsg->WriteByte(TimeToByte(5.0f));
	pMsg->WriteByte(5);
	pMsg->WriteString(g_szText);
	g_pServerDE->SendToClient(*pMsg, MSG_TEXT, hClient, DTRUE);
	pMsg->Release();
}


void PrintClient(HCLIENT hClient, char *pFormat, ...)
{
	va_list args;
	va_start(args, pFormat);
	_vsnprintf(g_szText, sizeof(g_szText)-1, pFormat, args);
	va_end(args);

	LMessage *pMsg = CreateMessage();
	pMsg->WriteByte(0x10);
	pMsg->WriteString(g_szText);
	g_pServerDE->SendToClient(*pMsg, MSG_TEXT, hClient, DTRUE);
	pMsg->Release();
}


void PrintAll(char *pFormat, ...)
{
	if(g_pServerShell->m_GameInfo.m_nType)
		return;

	va_list args;
	va_start(args, pFormat);
	_vsnprintf(g_szText, sizeof(g_szText)-1, pFormat, args);
	va_end(args);

	LMessage *pMsg = CreateMessage();
	pMsg->WriteWord(0x280);
	pMsg->WriteString(g_szText);
	g_pServerDE->SendToClient(*pMsg, MSG_TEXT, DNULL, DTRUE);
	pMsg->Release();
}


DBOOL IsPrintAllOn()
{
	return g_pServerShell->m_GameInfo.m_nType == 0;
}


void SendCanRender(HCLIENT hClient)
{
	LMessage *pMsg = CreateMessage();
	if(!pMsg)
		return;

	g_pServerDE->SendToClient(*pMsg, MID_CAN_RENDER, hClient, MESSAGE_GUARANTEED);
	pMsg->Release();

	if(!hClient)
		ServerAppPrintf(1, "Sent MID_CAN_RENDER to all clients.\n");
	else
		ServerAppPrintf(1, "Sent MID_CAN_RENDER to client id #%d.\n", g_pServerDE->GetClientID(hClient));
}


DBOOL GetGameFolder(char *pBuf, int nLen)
{
	if(pBuf && nLen > 1)
	{
		if(g_pServerDE->GetFullFilename("client.exe", pBuf, nLen) == LT_OK)
			return DFALSE;
		if(g_pServerDE->GetFullFilename("psycho.exe", pBuf, nLen) == LT_OK)
			return DFALSE;
		if(g_pServerDE->GetFullFilename("default.cfg", pBuf, nLen) == LT_OK)
			return DFALSE;

		pBuf[0] = 0;
	}

	return DTRUE;
}


DBOOL EndWorld(DBYTE nExit)
{
	if(g_pServerDE->EndWorld() != LT_OK)
		return DTRUE;

	HMESSAGEWRITE hWrite = g_pServerDE->StartMessage(0, MID_ENDWORLD);
	g_pServerDE->WriteToMessageByte(hWrite, nExit);
	g_pServerDE->EndMessage(hWrite);
	return DFALSE;
}
