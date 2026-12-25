// SpriteEffects.cpp -- the beams and the sprites that the server starts on the clients.
//
// object.lto 0x100d9980 to 0x100dac30. The names are ours.

#include "SpriteEffects.h"
#include "Gibs.h"
#include "ObjectMessage.h"
#include "IndexFile.h"
#include "../Shared/MsgIds.h"

static DBYTE	s_nNextBeamID;		// 0x1015bcdc


void AddGibEffect(DVector *pPos, DVector *pMin, DVector *pMax, float fScale)
{
	ObjectMessage msg(0);

	msg.WriteByte(0x27);
	msg.WriteCompPos(*pPos);
	msg.WriteVector(*pMin);
	msg.WriteVector(*pMax);
	msg.WriteFloat(fScale);
	msg.SendSFX(*pPos);
}


int StartPointBeam(DVector *pFrom, DVector *pTo, char *pSprite, D_WORD wFlags)
{
	ObjectMessage msg(0);

	msg.WriteObject(0);
	msg.WriteByte(0x1a);
	msg.WriteWord(wFlags);
	if(wFlags & BEAM_HASID)
		msg.WriteByte(s_nNextBeamID);
	msg.WriteByte(g_pSpriteIndices->FindFile(pSprite));
	msg.WriteCompPos(*pFrom);
	msg.WriteCompPos(*pTo);
	msg.SendToAll(MID_SFX);

	if(wFlags & BEAM_HASID)
		return s_nNextBeamID++;
	return -1;
}


int StartBeam(HOBJECT hObject, char *pNode, DVector *pPos, char *pSprite, D_WORD wFlags)
{
	ObjectMessage msg(0);

	msg.WriteObject(hObject);
	msg.WriteByte(0x1b);
	msg.WriteWord(wFlags);
	if(wFlags & BEAM_HASID)
		msg.WriteByte(s_nNextBeamID);
	msg.WriteByte(g_pSpriteIndices->FindFile(pSprite));
	msg.WriteByte(g_pNodeIndices->FindFile(pNode));
	msg.WriteCompPos(*pPos);
	msg.SendToAll(MID_SFX);

	if(wFlags & BEAM_HASID)
		return s_nNextBeamID++;
	return -1;
}


int StartNodeBeam(HOBJECT hObject1, char *pNode1, HOBJECT hObject2, char *pNode2, char *pSprite, D_WORD wFlags)
{
	ObjectMessage msg(0);

	msg.WriteObject(hObject1);
	msg.WriteByte(0x19);
	msg.WriteWord(wFlags);
	if(wFlags & BEAM_HASID)
		msg.WriteByte(s_nNextBeamID);
	msg.WriteByte(g_pSpriteIndices->FindFile(pSprite));
	msg.WriteByte(g_pNodeIndices->FindFile(pNode1));
	msg.WriteObject(hObject2);
	msg.WriteByte(g_pNodeIndices->FindFile(pNode2));
	msg.SendToAll(MID_SFX);

	if(wFlags & BEAM_HASID)
		return s_nNextBeamID++;
	return -1;
}


int StartNodeBeam(HOBJECT hObject1, int nNode1, HOBJECT hObject2, int nNode2, int nSprite, D_WORD wFlags)
{
	ObjectMessage msg(0);

	msg.WriteObject(hObject1);
	msg.WriteByte(0x19);
	msg.WriteWord(wFlags);
	if(wFlags & BEAM_HASID)
		msg.WriteByte(s_nNextBeamID);
	msg.WriteByte(nSprite);
	msg.WriteByte(nNode1);
	msg.WriteObject(hObject2);
	msg.WriteByte(nNode2);
	msg.SendToAll(MID_SFX);

	if(wFlags & BEAM_HASID)
		return s_nNextBeamID++;
	return -1;
}


void StopBeam(int nID)
{
	ObjectMessage msg(0);

	msg.WriteObject(0);
	msg.WriteByte(0x1a);
	msg.WriteWord(BEAM_STOP);
	msg.WriteByte(nID);
	msg.SendToAll(MID_SFX);
}


void AddNodeFlare(HOBJECT hObject, char *pNode, char *pSprite, float fTime)
{
	ObjectMessage msg(0);

	msg.WriteObject(hObject);
	msg.WriteByte(0x1d);
	msg.WriteByte(g_pNodeIndices->FindFile(pNode));
	msg.WriteByte(g_pSpriteIndices->FindFile(pSprite));
	msg.WriteFloat(fTime);
	msg.SendToAll(MID_SFX);
}


void AddPoundEffect(DVector *pPos, float fScale)
{
	ObjectMessage msg(0);

	msg.WriteByte(0x52);
	msg.WriteVector(*pPos);
	msg.WriteFloat(fScale);
	msg.SendSFX(*pPos);
}


void AddExplosion(DVector *pPos)
{
	ObjectMessage msg(0);

	msg.WriteByte(0x36);
	msg.WriteVector(*pPos);
	msg.SendSFX(*pPos);
}


void StartSparks(HOBJECT hObject, char *pSprite, DVector *pPos, DVector *pDir)
{
	ObjectMessage msg(0);

	msg.WriteByte(0x22);
	msg.WriteByte(g_pSpriteIndices->FindFile(pSprite));
	msg.WriteCompPos(*pPos);
	msg.WriteCompVector(*pDir);
	msg.SendSFX(*pPos);
}


void AddMuzzleFlash(DVector *pPos, DVector *pDir, char *pSprite, float fScale, float fTime)
{
	ObjectMessage msg(0);

	msg.WriteByte(0x2c);
	msg.WriteByte(g_pSpriteIndices->FindFile(pSprite));
	msg.WriteCompPos(*pPos);
	msg.WriteCompVector(*pDir);
	msg.WriteFloat(fScale);
	msg.WriteFloat(fTime);
	msg.SendSFX(*pPos);
}


void AddSpriteTrail(CBaseClass *pObject, DVector *pVec, char *pSprite, float fVal)
{
	ObjectMessage msg(pObject);

	msg.WriteByte(0x3c);
	msg.WriteByte(g_pSpriteIndices->FindFile(pSprite));
	msg.WriteVector(*pVec);
	if(fVal < 0.1f)
		fVal = 0.1f;
	else if(fVal > 2.0f)
		fVal = 2.0f;
	DBYTE nScale = (DBYTE)(fVal * 127.5f);
	msg.WriteByte(nScale);
	msg.SetSFXMessage();
}


void AddNodeSprite(CBaseClass *pObject, DVector *pSpin, char *pNode, char *pSprite, float fScale, float fAlpha)
{
	ObjectMessage msg(0);

	msg.WriteObject(pObject->m_hObject);
	msg.WriteByte(0x3f);
	msg.WriteByte(g_pSpriteIndices->FindFile(pSprite));
	msg.WriteVector(*pSpin);
	if(fScale < 0.1f)
		fScale = 0.1f;
	else if(fScale > 2.0f)
		fScale = 2.0f;
	DBYTE nVal = (DBYTE)(fScale * 127.5f);
	msg.WriteByte(nVal);
	DBYTE nAlpha = (DBYTE)(fAlpha * 127.5f);
	msg.WriteByte(nAlpha);
	msg.WriteByte(g_pNodeIndices->FindFile(pNode));
	msg.SendToAll(MID_SFX);
}


void AddSpinSprite(CBaseClass *pObject, DVector *pSpin, char *pSprite)
{
	ObjectMessage msg(pObject);

	msg.WriteByte(0x3d);
	msg.WriteByte(g_pSpriteIndices->FindFile(pSprite));
	msg.WriteVector(*pSpin);
	msg.SetSFXMessage();
}


void AddBurst(DVector *pPos, char *pSprite, float fVal, DBYTE nVal)
{
	ObjectMessage msg(0);

	msg.WriteByte(0x3e);
	msg.WriteCompPos(*pPos);
	msg.WriteByte(g_pSpriteIndices->FindFile(pSprite));
	msg.WriteFloat(fVal);
	msg.WriteByte(nVal);
	msg.SendSFX(*pPos);
}
