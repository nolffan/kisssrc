// SfxMgr.cpp -- the manager of the special effects.
//
// cshell.dll 0x2007ff40 to 0x200802b0. The names are ours.

#include "SfxMgr.h"
#include "ClientUtil.h"
#include "MotionList.h"

#define SFX_STREAMSOUND		0x5e

// Reads the message of a sound that the client streams. It belongs to the sounds.
class StreamSoundMgr
{
	public:

		void			OnMessage(HMESSAGEREAD hMessage);		// 0x200bf230
};

extern StreamSoundMgr	g_StreamSounds;		// 0x201c5db0

static EffectList	*g_pEffects;							// 0x201bf948
static SfxCreator	*g_pCreators[MAX_SFX_CREATORS];			// 0x201bf94c
static bool			g_bRemoveHidden;						// 0x201bfd4c


void RegisterSfx(DBYTE nId, SfxCreator *pCreator)
{
	static int nFirst = 1;			// 0x20110478

	if(nFirst-- == 1)
		memset(g_pCreators, 0, sizeof(g_pCreators));

	if(!g_pCreators[nId])
		g_pCreators[nId] = pCreator;
}


SfxRegister::SfxRegister(DBYTE nId, SfxCreator *pCreator)
{
	RegisterSfx(nId, pCreator);
}


void InitEffects()
{
	g_pEffects = new EffectList(8000);
}


void CreateSfx(ObjectRef object, HMESSAGEREAD hMessage)
{
	DBYTE nId = g_pClientDE->ReadFromMessageByte(hMessage);
	if(nId == SFX_STREAMSOUND)
	{
		g_StreamSounds.OnMessage(hMessage);
		return;
	}

	if(!g_pCreators[nId])
	{
		ConsolePrintf("Received SFX message id(%d) with no creator.", nId);
		return;
	}
	g_pCreators[nId]->Create(object, nId, hMessage);
}


void OnSfxMessage(HMESSAGEREAD hMessage)
{
	DBYTE nId = g_pClientDE->ReadFromMessageByte(hMessage);
	if(!g_pCreators[nId])
	{
		ConsolePrintf("Received SFX update message id(%d) with no creator.", nId);
		return;
	}
	g_pCreators[nId]->OnMessage(nId, hMessage);
}


bool AddEffect(Effect *pEffect)
{
	return g_pEffects->Add(pEffect);
}


void TermEffects()
{
	if(g_pEffects)
	{
		delete g_pEffects;
		g_pEffects = 0;
	}
	TermObjectMotions();
}


void UpdateEffects()
{
	float fTime = g_pClientDE->GetFrameTime();
	if(fTime > 0.2f)
		fTime = 0.2f;

	g_pEffects->Update(fTime);

	for(int i=0; i < MAX_SFX_CREATORS; i++)
	{
		if(g_pCreators[i])
			g_pCreators[i]->Update(fTime);
	}

	g_bRemoveHidden = false;
}


void OnSfxObjectRemove(ObjectRef object, bool bKeepItems)
{
	if(!object.m_hObject)
		return;
	if(RemoveObjectMotion(object) == true)
		return;

	int i;
	if(bKeepItems == true)
	{
		for(i=0; i < MAX_SFX_CREATORS; i++)
		{
			if(g_pCreators[i] && i != 0xc)
				g_pCreators[i]->OnObjectRemove(object);
		}
	}
	else
	{
		for(i=0; i < MAX_SFX_CREATORS; i++)
		{
			if(g_pCreators[i])
				g_pCreators[i]->OnObjectRemove(object);
		}
	}
}


void OnSfxObjectDelete(ObjectRef object)
{
	OnSfxObjectRemove(object, true);
}


void ClearEffects()
{
	g_pEffects->DeleteAll();
	ClearObjectMotions();

	for(int i=0; i < MAX_SFX_CREATORS; i++)
	{
		if(g_pCreators[i])
			g_pCreators[i]->Clear();
	}
}


void SetRemoveHidden(bool bRemove)
{
	g_bRemoveHidden = bRemove;
}


bool GetRemoveHidden()
{
	return g_bRemoveHidden;
}
