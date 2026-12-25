// ClientUtil.cpp -- small functions for the client: the console, and the files of the game.
//
// cshell.dll 0x200dab00 to 0x200dae70. The names are ours.

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include "ClientUtil.h"


void ConsolePrintf(char *pFormat, ...)
{
	static char buf[2048];			// 0x201d2790

	va_list marker;
	va_start(marker, pFormat);
	_vsnprintf(buf, sizeof(buf)-1, pFormat, marker);
	va_end(marker);

	g_pClientDE->CPrint(buf);
}


static SpriteControl	*g_pSpriteControl;		// 0x201d2f94

SpriteControl* GetSpriteControl(HLOCALOBJ *pObject)
{
	return g_pClientDE->GetSpriteControl(*pObject, g_pSpriteControl) == DE_OK ? g_pSpriteControl : 0;
}


DBYTE GetPlayerFlags(HLOCALOBJ hObject)
{
	DBYTE nFlags = 0;

	DDWORD dwFlags = g_pClientDE->GetObjectFlags(hObject);
	if(dwFlags & FLAG_SOLID)
		nFlags = 1;
	if(dwFlags & 0x200000)
		nFlags |= 2;

	if(g_pClientDE->GetObjectUserFlags(hObject) & 1)
		nFlags |= 4;

	return nFlags;
}


#define PITCH_LIMIT		(MATH_HALFPI - 0.1f)

void OrbitObject(HLOCALOBJ hObject, DVector vCenter, float *pPitch, float fPitchChange, float *pYaw, float fYawChange, bool bLimitPitch)
{
	DVector vPos, vDir, vUp, vRight, vForward;
	DRotation rRot;

	g_pClientDE->GetObjectPos(hObject, &vPos);

	VEC_SUB(vDir, vPos, vCenter);
	float fDist = VEC_MAG(vDir);
	VEC_NORM(vDir);

	*pYaw += fYawChange;
	if(*pYaw < 0.0f)
		*pYaw += MATH_CIRCLE;
	else if(*pYaw > MATH_CIRCLE)
		*pYaw -= MATH_CIRCLE;

	*pPitch += fPitchChange;
	if(bLimitPitch == true)
	{
		if(*pPitch > PITCH_LIMIT)
			*pPitch = PITCH_LIMIT;
		else if(*pPitch < -PITCH_LIMIT)
			*pPitch = -PITCH_LIMIT;
	}
	else if(*pPitch < 0.0f)
		*pPitch += MATH_CIRCLE;
	else if(*pPitch > MATH_CIRCLE)
		*pPitch -= MATH_CIRCLE;

	g_pClientDE->SetupEuler(&rRot, *pPitch, *pYaw, 0.0f);
	g_pClientDE->GetRotationVectors(&rRot, &vUp, &vRight, &vForward);
	g_pClientDE->SetObjectRotation(hObject, &rRot);

	vPos.x = vForward.x * fDist * -1.0f + vCenter.x;
	vPos.y = vForward.y * fDist * -1.0f + vCenter.y;
	vPos.z = vForward.z * fDist * -1.0f + vCenter.z;
	g_pClientDE->SetObjectPos(hObject, &vPos);
}


int GetGameFolder(char *pBuf, int nLen)
{
	if(pBuf && nLen > 1)
	{
		if(g_pClientDE->GetFullFilename("client.exe", pBuf, nLen) == LT_OK ||
			g_pClientDE->GetFullFilename("psycho.exe", pBuf, nLen) == LT_OK ||
			g_pClientDE->GetFullFilename("default.cfg", pBuf, nLen) == LT_OK)
			return 0;

		pBuf[0] = 0;
	}

	return 1;
}


int GetConfigFolder(char *pBuf, int nLen)
{
	if(pBuf && nLen > 1)
	{
		if(g_pClientDE->GetFullFilename("default.cfg", pBuf, nLen) == LT_OK ||
			g_pClientDE->GetFullFilename("autoexec.cfg", pBuf, nLen) == LT_OK)
			return 0;

		pBuf[0] = 0;
	}

	return 1;
}
