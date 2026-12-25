// ModelMgr.cpp -- the models that the server knows, with the parts that can come off.
//
// object.lto 0x100dda30 to 0x100ea640.

#include <stdio.h>
#include "ModelMgr.h"
#include "CacheList.h"
#include "Print.h"
#include "ServerShell.h"
#include "../Shared/HeadlessSkins.h"
#include "../Shared/PlayerParts.h"


ModelMgr	g_ModelMgr;


static void	CachePlayerParts(int nCharacter);
static void	CachePlayerWeapons(int nCharacter);


// Adds a node that goes away with this node.
inline DRESULT GibNode::AddChild(char *pName)
{
	int i = 0;
	while(i < m_nChildren)
	{
		if(!stricmp(pName, m_Children[i]))
			return DE_ERROR;
		i++;
	}
	if(m_nChildren >= MAX_GIBNODES)
		return DE_ERROR;
	m_Children[m_nChildren++] = pName;
	return DE_OK;
}


GibNode* GibInfo::FindNode(char *pName)
{
	for(int i=0; i < m_nItems; i++)
	{
		if(stricmp(pName, Get(i)->m_pName) == 0)
			return m_pItems[i];
	}
	return 0;
}


GibNode* GibInfo::AddNode(char *pName, char *pModel, char *pSkin)
{
	if(m_nItems == MAX_GIBNODES)
		return 0;

	GibNode *pNode = FindNode(pName);
	if(!pNode)
	{
		pNode = new GibNode(pName, pModel, pSkin);
		if(pNode)
			AddItem(pNode);

		if(g_CacheList.m_bActive == true)
		{
			if(pModel)
			{
				if(*pModel == '@')
					pModel += 2;
				g_CacheList.Add(FT_MODEL, pModel);
			}
			if(pSkin)
			{
				if(*pSkin == '@')
					pSkin += 2;
				g_CacheList.Add(FT_TEXTURE, pSkin);
			}
		}
	}
	return pNode;
}


GibInfo* ModelMgr::FindInfo(char *pName)
{
	for(int i=0; i < m_nItems; i++)
	{
		if(stricmp(pName, m_pItems[i]->m_pName) == 0)
			return m_pItems[i];
	}
	return 0;
}


GibInfo* ModelMgr::BeginRegisterModel(char *pName)
{
	if(m_pCurrent)
		ConsolePrintf("Called BeginRegisterModel without ending previous registration!");

	GibInfo *pInfo = new GibInfo(pName);
	if(pInfo)
		AddItem(pInfo);
	m_pCurrent = pInfo;
	return pInfo;
}


void ModelMgr::EndRegisterModel()
{
	if(m_pCurrent)
	{
		m_pCurrent->m_pMain = 0;
		GibNode *pNode = m_pCurrent->First();
		while(pNode)
		{
			if(pNode->m_bMain == true)
				m_pCurrent->m_pMain = pNode;
			pNode = m_pCurrent->Next();
		}
		m_pCurrent = 0;
	}
}


static GibInfo* Register_MODEL_NONE()			// 0x100e97a0
{
	return 0;
}


GibInfo* ModelMgr::AddKnown(int nModel)
{
	switch(nModel)
	{
		case 0:
			return Register_MODEL_HEADLESS_WATER();
		case 1:
			return Register_MODEL_HEADLESS_EARTH();
		case 2:
			return Register_MODEL_HEADLESS_AIR();
		case 3:
			return Register_MODEL_HEADLESS_FIRE();
		case 4:
			return Register_MODEL_HEADLESS_NIGHTMARE();
		case 5:
			return Register_MODEL_BALLBUSTER();
		case 6:
			return Register_MODEL_ARACHNICLOWN();
		case 7:
			return Register_MODEL_STUMP();
		case 8:
			return Register_MODEL_BUSTERFLASH();
		case 9:
			return Register_MODEL_CANNONBALL();
		case 10:
			return Register_MODEL_STARBEARER();
		case 11:
		case 13:			// Retail bug: the model of the Beast King is not known.
			return Register_MODEL_DEMON();
		case 12:
			return Register_MODEL_CELESTIAL();
		case 14:
			return Register_MODEL_UNIPSYCHO();
		case 15:
			return Register_MODEL_FATLADY();
		case 16:
			return Register_MODEL_ROTSACK();
		case 17:
			return Register_MODEL_ROTSACK_HANGING();
		case 18:
			return Register_MODEL_GASBAG();
		case 19:
			return Register_MODEL_LARVA();
		case 20:
			return Register_MODEL_BLADEMASTER();
		case 21:
			return Register_MODEL_STRUTTER_FIRE();
		case 22:
			return Register_MODEL_STRUTTER_ICE();
		case 23:
			return Register_MODEL_TICKLER();
		case 24:
			return Register_MODEL_STRONGMAN();
		case 25:
			return Register_MODEL_GRINDER();
		case 26:
			return Register_MODEL_NONE();
		case 27:
			return Register_MODEL_NONE();
		case 28:
			return Register_MODEL_MEANIE_BEANIE();
		case 30:
			return Register_MODEL_SANJURO();
	}

	DebugPrintf("RegisterKnownModel: Unknown model type!");
	return 0;
}


// 0x100de0c0
GibInfo* Register_MODEL_HEADLESS_WATER()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("headless_water");
	if(pInfo)
		return pInfo;

	char *pSkin = s_HeadlessSkins[0];
	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/headless.abc");
		g_CacheList.Add(FT_TEXTURE, pSkin);
	}

	pInfo = g_ModelMgr.BeginRegisterModel("headless_water");
	if(!pInfo)
		DebugPrintf("Register_MODEL_HEADLESS: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = true;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("torso");
		pNode->AddChild("l_arm");
		pNode->AddChild("l_hook");
		pNode->AddChild("l_thigh");
		pNode->AddChild("l_calf");
		pNode->AddChild("r_arm");
		pNode->AddChild("r_hook");
		pNode->AddChild("r_thigh");
		pNode->AddChild("r_calf");
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("torso", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("torso");
		pNode->AddChild("l_arm");
		pNode->AddChild("l_hook");
		pNode->AddChild("l_thigh");
		pNode->AddChild("l_calf");
		pNode->AddChild("r_arm");
		pNode->AddChild("r_hook");
		pNode->AddChild("r_thigh");
		pNode->AddChild("r_calf");
		pNode->m_bWhenDead = false;
		pNode->m_bMain = true;
	}

	pNode = pInfo->AddNode("l_arm", "@0models/gibs/headless_l_arm.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "torso";
		pNode->AddChild("l_hook");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("l_hook", "@0models/gibs/headless_l_hook.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "l_arm";
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("r_arm", "@0models/gibs/headless_r_arm.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "torso";
		pNode->AddChild("r_hook");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("r_hook", "@0models/gibs/headless_r_hook.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "r_arm";
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("l_thigh", "@0models/gibs/headless_l_thigh.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "torso";
		pNode->AddChild("l_calf");
	}

	pNode = pInfo->AddNode("l_calf", "@0models/gibs/headless_l_calf.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "l_thigh";
	}

	pNode = pInfo->AddNode("r_thigh", "@0models/gibs/headless_r_thigh.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "torso";
		pNode->AddChild("r_calf");
	}

	pNode = pInfo->AddNode("r_calf", "@0models/gibs/headless_r_calf.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "r_thigh";
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100de760
GibInfo* Register_MODEL_HEADLESS_EARTH()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("headless_earth");
	if(pInfo)
		return pInfo;

	char *pSkin = s_HeadlessSkins[1];
	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/headless.abc");
		g_CacheList.Add(FT_TEXTURE, pSkin);
	}

	pInfo = g_ModelMgr.BeginRegisterModel("headless_earth");
	if(!pInfo)
		DebugPrintf("Register_MODEL_HEADLESS: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = true;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("torso");
		pNode->AddChild("l_arm");
		pNode->AddChild("l_hook");
		pNode->AddChild("l_thigh");
		pNode->AddChild("l_calf");
		pNode->AddChild("r_arm");
		pNode->AddChild("r_hook");
		pNode->AddChild("r_thigh");
		pNode->AddChild("r_calf");
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("torso", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("torso");
		pNode->AddChild("l_arm");
		pNode->AddChild("l_hook");
		pNode->AddChild("l_thigh");
		pNode->AddChild("l_calf");
		pNode->AddChild("r_arm");
		pNode->AddChild("r_hook");
		pNode->AddChild("r_thigh");
		pNode->AddChild("r_calf");
		pNode->m_bWhenDead = false;
		pNode->m_bMain = true;
	}

	pNode = pInfo->AddNode("l_arm", "@1models/gibs/headless_l_arm.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "torso";
		pNode->AddChild("l_hook");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("l_hook", "@1models/gibs/headless_l_hook.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "l_arm";
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("r_arm", "@1models/gibs/headless_r_arm.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "torso";
		pNode->AddChild("r_hook");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("r_hook", "@1models/gibs/headless_r_hook.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "r_arm";
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("l_thigh", "@1models/gibs/headless_l_thigh.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "torso";
		pNode->AddChild("l_calf");
	}

	pNode = pInfo->AddNode("l_calf", "@1models/gibs/headless_l_calf.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "l_thigh";
	}

	pNode = pInfo->AddNode("r_thigh", "@1models/gibs/headless_r_thigh.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "torso";
		pNode->AddChild("r_calf");
	}

	pNode = pInfo->AddNode("r_calf", "@1models/gibs/headless_r_calf.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "r_thigh";
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100deda0
GibInfo* Register_MODEL_HEADLESS_AIR()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("headless_ari");
	if(pInfo)
		return pInfo;

	char *pSkin = s_HeadlessSkins[2];
	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/headless.abc");
		g_CacheList.Add(FT_TEXTURE, pSkin);
	}

	pInfo = g_ModelMgr.BeginRegisterModel("headless_air");
	if(!pInfo)
		DebugPrintf("Register_MODEL_HEADLESS: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = true;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("torso");
		pNode->AddChild("l_arm");
		pNode->AddChild("l_hook");
		pNode->AddChild("l_thigh");
		pNode->AddChild("l_calf");
		pNode->AddChild("r_arm");
		pNode->AddChild("r_hook");
		pNode->AddChild("r_thigh");
		pNode->AddChild("r_calf");
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("torso", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("torso");
		pNode->AddChild("l_arm");
		pNode->AddChild("l_hook");
		pNode->AddChild("l_thigh");
		pNode->AddChild("l_calf");
		pNode->AddChild("r_arm");
		pNode->AddChild("r_hook");
		pNode->AddChild("r_thigh");
		pNode->AddChild("r_calf");
		pNode->m_bWhenDead = false;
		pNode->m_bMain = true;
	}

	pNode = pInfo->AddNode("l_arm", "@2models/gibs/headless_l_arm.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "torso";
		pNode->AddChild("l_hook");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("l_hook", "@2models/gibs/headless_l_hook.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "l_arm";
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("r_arm", "@2models/gibs/headless_r_arm.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "torso";
		pNode->AddChild("r_hook");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("r_hook", "@2models/gibs/headless_r_hook.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "r_arm";
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("l_thigh", "@2models/gibs/headless_l_thigh.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "torso";
		pNode->AddChild("l_calf");
	}

	pNode = pInfo->AddNode("l_calf", "@2models/gibs/headless_l_calf.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "l_thigh";
	}

	pNode = pInfo->AddNode("r_thigh", "@2models/gibs/headless_r_thigh.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "torso";
		pNode->AddChild("r_calf");
	}

	pNode = pInfo->AddNode("r_calf", "@2models/gibs/headless_r_calf.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "r_thigh";
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100df3e0
GibInfo* Register_MODEL_HEADLESS_FIRE()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("headless_fire");
	if(pInfo)
		return pInfo;

	char *pSkin = s_HeadlessSkins[3];
	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/headless.abc");
		g_CacheList.Add(FT_TEXTURE, pSkin);
	}

	pInfo = g_ModelMgr.BeginRegisterModel("headless_fire");
	if(!pInfo)
		DebugPrintf("Register_MODEL_HEADLESS: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = true;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("torso");
		pNode->AddChild("l_arm");
		pNode->AddChild("l_hook");
		pNode->AddChild("l_thigh");
		pNode->AddChild("l_calf");
		pNode->AddChild("r_arm");
		pNode->AddChild("r_hook");
		pNode->AddChild("r_thigh");
		pNode->AddChild("r_calf");
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("torso", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("torso");
		pNode->AddChild("l_arm");
		pNode->AddChild("l_hook");
		pNode->AddChild("l_thigh");
		pNode->AddChild("l_calf");
		pNode->AddChild("r_arm");
		pNode->AddChild("r_hook");
		pNode->AddChild("r_thigh");
		pNode->AddChild("r_calf");
		pNode->m_bWhenDead = false;
		pNode->m_bMain = true;
	}

	pNode = pInfo->AddNode("l_arm", "@3models/gibs/headless_l_arm.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "torso";
		pNode->AddChild("l_hook");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("l_hook", "@3models/gibs/headless_l_hook.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "l_arm";
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("r_arm", "@3models/gibs/headless_r_arm.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "torso";
		pNode->AddChild("r_hook");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("r_hook", "@3models/gibs/headless_r_hook.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "r_arm";
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("l_thigh", "@3models/gibs/headless_l_thigh.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "torso";
		pNode->AddChild("l_calf");
	}

	pNode = pInfo->AddNode("l_calf", "@3models/gibs/headless_l_calf.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "l_thigh";
	}

	pNode = pInfo->AddNode("r_thigh", "@3models/gibs/headless_r_thigh.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "torso";
		pNode->AddChild("r_calf");
	}

	pNode = pInfo->AddNode("r_calf", "@3models/gibs/headless_r_calf.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "r_thigh";
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100dfa20
GibInfo* Register_MODEL_HEADLESS_NIGHTMARE()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("headless_nightmare");
	if(pInfo)
		return pInfo;

	char *pSkin = s_HeadlessSkins[4];
	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/headless.abc");
		g_CacheList.Add(FT_TEXTURE, pSkin);
	}

	pInfo = g_ModelMgr.BeginRegisterModel("headless_nightmare");
	if(!pInfo)
		DebugPrintf("Register_MODEL_HEADLESS: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = true;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("torso");
		pNode->AddChild("l_arm");
		pNode->AddChild("l_hook");
		pNode->AddChild("l_thigh");
		pNode->AddChild("l_calf");
		pNode->AddChild("r_arm");
		pNode->AddChild("r_hook");
		pNode->AddChild("r_thigh");
		pNode->AddChild("r_calf");
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("torso", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("torso");
		pNode->AddChild("l_arm");
		pNode->AddChild("l_hook");
		pNode->AddChild("l_thigh");
		pNode->AddChild("l_calf");
		pNode->AddChild("r_arm");
		pNode->AddChild("r_hook");
		pNode->AddChild("r_thigh");
		pNode->AddChild("r_calf");
		pNode->m_bWhenDead = false;
		pNode->m_bMain = true;
	}

	pNode = pInfo->AddNode("l_arm", "@4models/gibs/headless_l_arm.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "torso";
		pNode->AddChild("l_hook");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("l_hook", "@4models/gibs/headless_l_hook.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "l_arm";
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("r_arm", "@4models/gibs/headless_r_arm.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "torso";
		pNode->AddChild("r_hook");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("r_hook", "@4models/gibs/headless_r_hook.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "r_arm";
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("l_thigh", "@4models/gibs/headless_l_thigh.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "torso";
		pNode->AddChild("l_calf");
	}

	pNode = pInfo->AddNode("l_calf", "@4models/gibs/headless_l_calf.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "l_thigh";
	}

	pNode = pInfo->AddNode("r_thigh", "@4models/gibs/headless_r_thigh.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "torso";
		pNode->AddChild("r_calf");
	}

	pNode = pInfo->AddNode("r_calf", "@4models/gibs/headless_r_calf.abc", pSkin);
	if(pNode)
	{
		pNode->m_pParent = "r_thigh";
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e0060
GibInfo* Register_MODEL_BALLBUSTER()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("ballbuster");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/ballbuster.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/ballbuster.dtx");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/ball_gibs.dtx");
	}

	pInfo = g_ModelMgr.BeginRegisterModel("ballbuster");
	if(!pInfo)
		DebugPrintf("Register_MODEL_BALLBUSTER: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = false;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("Buster");
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("Buster", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->m_bWhenDead = false;
		pNode->m_bMain = true;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e01a0
GibInfo* Register_MODEL_SANJURO()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("sanjuro");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/player/sanjuro.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/player/sanjuro.dtx");
	}

	pInfo = g_ModelMgr.BeginRegisterModel("sanjuro");
	if(!pInfo)
		DebugPrintf("Register_MODEL_SANJURO: BeginRegisterModel returned NULL.");

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e0250
GibInfo* Register_MODEL_STARBEARER()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("Starbearer");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/player/starbearer/pablo.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/player/starbearer/pablo_head.dtx");
		if(!g_pServerShell->IsMultiplayer())
		{
			g_CacheList.Add(FT_TEXTURE, "skins/player/starbearer/pablo.dtx");
			g_CacheList.Add(FT_TEXTURE, "skins/player/starbearer/starbearer.dtx");
			g_CacheList.Add(FT_TEXTURE, "skins/player/starbearer/starbearer_head.dtx");
		}
		else
		{
			g_CacheList.Add(FT_TEXTURE, "skins/player/starbearer/pablo_m.dtx");
			g_CacheList.Add(FT_TEXTURE, "skins/player/starbearer/starbearer_m.dtx");
			g_CacheList.Add(FT_TEXTURE, "skins/player/starbearer/starbearer_head_m.dtx");
		}
		CachePlayerParts(0);
		CachePlayerWeapons(0);
	}

	pInfo = g_ModelMgr.BeginRegisterModel("Starbearer");
	if(!pInfo)
		DebugPrintf("Register_MODEL_STARBEARER: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = true;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
		pNode->AddChild("Torso");
		pNode->AddChild("Waist");
		pNode->AddChild("Head");
		pNode->AddChild("#Head");
		pNode->AddChild("L_UpArm");
		pNode->AddChild("L_ForeArm");
		pNode->AddChild("L_Hand");
		pNode->AddChild("R_UpArm");
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("R_Hand");
		pNode->AddChild("L_Thigh");
		pNode->AddChild("L_Calf");
		pNode->AddChild("L_Foot");
		pNode->AddChild("R_Thigh");
		pNode->AddChild("R_Calf");
		pNode->AddChild("R_Foot");
	}

	pNode = pInfo->AddNode("Torso", "models/player/starbearer/head.abc", "skins/player/starbearer/starbearer.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Waist";
		pNode->m_bWhenDead = false;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("#Head");
		pNode->AddChild("L_UpArm");
		pNode->AddChild("L_ForeArm");
		pNode->AddChild("L_Hand");
		pNode->AddChild("R_UpArm");
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("R_Hand");
		pNode->AddChild("Waist");
		pNode->AddChild("L_Thigh");
		pNode->AddChild("L_Calf");
		pNode->AddChild("L_Foot");
		pNode->AddChild("R_Thigh");
		pNode->AddChild("R_Calf");
		pNode->AddChild("R_Foot");
	}

	pNode = pInfo->AddNode("Head", "models/player/starbearer/head.abc", "skins/player/starbearer/starbearer_head.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Torso";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("#Head");
	}

	pNode = pInfo->AddNode("L_UpArm", "models/player/starbearer/L_UpArm.abc", "skins/player/starbearer/starbearer.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Torso";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = true;
		pNode->AddChild("L_ForeArm");
		pNode->AddChild("L_Hand");
	}

	pNode = pInfo->AddNode("R_UpArm", "models/player/starbearer/R_UpArm.abc", "skins/player/starbearer/starbearer.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Torso";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("R_Hand");
	}

	pNode = pInfo->AddNode("L_ForeArm", "models/player/starbearer/L_ForeArm.abc", "skins/player/starbearer/starbearer.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_UpArm";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = true;
		pNode->AddChild("L_Hand");
	}

	pNode = pInfo->AddNode("R_ForeArm", "models/player/starbearer/R_ForeArm.abc", "skins/player/starbearer/starbearer.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_UpArm";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = true;
		pNode->AddChild("R_Hand");
	}

	pNode = pInfo->AddNode("L_Hand", "models/player/starbearer/L_Hand.abc", "skins/player/starbearer/starbearer.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_ForeArm";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("R_Hand", "models/player/starbearer/R_Hand.abc", "skins/player/starbearer/starbearer.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_ForeArm";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Waist", "models/player/starbearer/waist.abc", "skins/player/starbearer/starbearer.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Root";
		pNode->m_bWhenDead = false;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("L_Thigh");
		pNode->AddChild("L_Calf");
		pNode->AddChild("L_Foot");
		pNode->AddChild("R_Thigh");
		pNode->AddChild("R_Calf");
		pNode->AddChild("R_Foot");
		pNode->m_bMain = true;
	}

	pNode = pInfo->AddNode("L_Thigh", "models/player/starbearer/L_Thigh.abc", "skins/player/starbearer/starbearer.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Waist";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("L_Calf");
		pNode->AddChild("L_Foot");
	}

	pNode = pInfo->AddNode("R_Thigh", "models/player/starbearer/R_Thigh.abc", "skins/player/starbearer/starbearer.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Waist";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("R_Calf");
		pNode->AddChild("R_Foot");
	}

	pNode = pInfo->AddNode("L_Calf", "models/player/starbearer/L_Calf.abc", "skins/player/starbearer/starbearer.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_Thigh";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("L_Foot");
	}

	pNode = pInfo->AddNode("R_Calf", "models/player/starbearer/R_Calf.abc", "skins/player/starbearer/starbearer.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_Thigh";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("R_Foot");
	}

	pNode = pInfo->AddNode("L_Foot", "models/player/starbearer/L_Foot.abc", "skins/player/starbearer/starbearer.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_Calf";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("R_Foot", "models/player/starbearer/R_Foot.abc", "skins/player/starbearer/starbearer.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_Calf";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e0f50
GibInfo* Register_MODEL_CELESTIAL()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("Celestial");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/player/celestial/andy.abc");
		g_CacheList.Add(FT_MODEL, "models/player/celestial/andy_head.abc");
		if(!g_pServerShell->IsMultiplayer())
		{
			g_CacheList.Add(FT_TEXTURE, "skins/player/celestial/andy.dtx");
			g_CacheList.Add(FT_TEXTURE, "skins/player/celestial/celestial.dtx");
			g_CacheList.Add(FT_TEXTURE, "skins/player/celestial/celestial_head.dtx");
		}
		else
		{
			g_CacheList.Add(FT_TEXTURE, "skins/player/celestial/andy_m.dtx");
			g_CacheList.Add(FT_TEXTURE, "skins/player/celestial/celestial_m.dtx");
			g_CacheList.Add(FT_TEXTURE, "skins/player/celestial/celestial_head_m.dtx");
		}
		CachePlayerParts(2);
		CachePlayerWeapons(2);
	}

	pInfo = g_ModelMgr.BeginRegisterModel("Celestial");
	if(!pInfo)
		DebugPrintf("Register_MODEL_CELESTIAL: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = true;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
		pNode->AddChild("Torso");
		pNode->AddChild("Waist");
		pNode->AddChild("Head");
		pNode->AddChild("#Head");
		pNode->AddChild("L_UpArm");
		pNode->AddChild("L_ForeArm");
		pNode->AddChild("L_Hand");
		pNode->AddChild("R_UpArm");
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("R_Hand");
		pNode->AddChild("L_Thigh");
		pNode->AddChild("L_Calf");
		pNode->AddChild("L_Foot");
		pNode->AddChild("R_Thigh");
		pNode->AddChild("R_Calf");
		pNode->AddChild("R_Foot");
	}

	pNode = pInfo->AddNode("Torso", "models/player/celestial/head.abc", "skins/player/celestial/celestial.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Waist";
		pNode->m_bWhenDead = false;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("#Head");
		pNode->AddChild("L_UpArm");
		pNode->AddChild("L_ForeArm");
		pNode->AddChild("L_Hand");
		pNode->AddChild("R_UpArm");
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("R_Hand");
		pNode->AddChild("Waist");
		pNode->AddChild("L_Thigh");
		pNode->AddChild("L_Calf");
		pNode->AddChild("L_Foot");
		pNode->AddChild("R_Thigh");
		pNode->AddChild("R_Calf");
		pNode->AddChild("R_Foot");
	}

	pNode = pInfo->AddNode("Head", "models/player/celestial/head.abc", "skins/player/celestial/celestial_head.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Torso";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("#Head");
	}

	pNode = pInfo->AddNode("L_UpArm", "models/player/celestial/L_UpArm.abc", "skins/player/celestial/celestial.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Torso";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = true;
		pNode->AddChild("L_ForeArm");
		pNode->AddChild("L_Hand");
	}

	pNode = pInfo->AddNode("R_UpArm", "models/player/celestial/R_UpArm.abc", "skins/player/celestial/celestial.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Torso";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("R_Hand");
	}

	pNode = pInfo->AddNode("L_ForeArm", "models/player/celestial/L_ForeArm.abc", "skins/player/celestial/celestial.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_UpArm";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = true;
		pNode->AddChild("L_Hand");
	}

	pNode = pInfo->AddNode("R_ForeArm", "models/player/celestial/R_ForeArm.abc", "skins/player/celestial/celestial.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_UpArm";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = true;
		pNode->AddChild("R_Hand");
	}

	pNode = pInfo->AddNode("L_Hand", "models/player/celestial/L_Hand.abc", "skins/player/celestial/celestial.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_ForeArm";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("R_Hand", "models/player/celestial/R_Hand.abc", "skins/player/celestial/celestial.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_ForeArm";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Waist", "models/player/celestial/waist.abc", "skins/player/celestial/celestial.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Root";
		pNode->m_bWhenDead = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->AddChild("L_Thigh");
		pNode->AddChild("L_Calf");
		pNode->AddChild("L_Foot");
		pNode->AddChild("R_Thigh");
		pNode->AddChild("R_Calf");
		pNode->AddChild("R_Foot");
	}

	pNode = pInfo->AddNode("L_Thigh", "models/player/celestial/L_Thigh.abc", "skins/player/celestial/celestial.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Waist";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("L_Calf");
		pNode->AddChild("L_Foot");
	}

	pNode = pInfo->AddNode("R_Thigh", "models/player/celestial/R_Thigh.abc", "skins/player/celestial/celestial.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Waist";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("R_Calf");
		pNode->AddChild("R_Foot");
	}

	pNode = pInfo->AddNode("L_Calf", "models/player/celestial/L_Calf.abc", "skins/player/celestial/celestial.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_Thigh";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("L_Foot");
	}

	pNode = pInfo->AddNode("R_Calf", "models/player/celestial/R_Calf.abc", "skins/player/celestial/celestial.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_Thigh";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("R_Foot");
	}

	pNode = pInfo->AddNode("L_Foot", "models/player/celestial/L_Foot.abc", "skins/player/celestial/celestial.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_Calf";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("R_Foot", "models/player/celestial/R_Foot.abc", "skins/player/celestial/celestial.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_Calf";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e1c50
GibInfo* Register_MODEL_DEMON()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("Demon");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/player/demon/gabe.abc");
		g_CacheList.Add(FT_MODEL, "models/player/demon/gabe_head.abc");
		if(!g_pServerShell->IsMultiplayer())
		{
			g_CacheList.Add(FT_TEXTURE, "skins/player/demon/gabe.dtx");
			g_CacheList.Add(FT_TEXTURE, "skins/player/demon/demon.dtx");
			g_CacheList.Add(FT_TEXTURE, "skins/player/demon/demon_head.dtx");
		}
		else
		{
			g_CacheList.Add(FT_TEXTURE, "skins/player/demon/gabe_m.dtx");
			g_CacheList.Add(FT_TEXTURE, "skins/player/demon/demon_m.dtx");
			g_CacheList.Add(FT_TEXTURE, "skins/player/demon/demon_head_m.dtx");
		}
		CachePlayerParts(3);
		CachePlayerWeapons(3);
	}

	pInfo = g_ModelMgr.BeginRegisterModel("Demon");
	if(!pInfo)
		DebugPrintf("Register_MODEL_DEMON: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = true;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
		pNode->AddChild("Torso");
		pNode->AddChild("Waist");
		pNode->AddChild("Head");
		pNode->AddChild("#Head");
		pNode->AddChild("L_UpArm");
		pNode->AddChild("L_ForeArm");
		pNode->AddChild("L_Hand");
		pNode->AddChild("R_UpArm");
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("R_Hand");
		pNode->AddChild("L_Thigh");
		pNode->AddChild("L_Calf");
		pNode->AddChild("L_Foot");
		pNode->AddChild("R_Thigh");
		pNode->AddChild("R_Calf");
		pNode->AddChild("R_Foot");
	}

	pNode = pInfo->AddNode("Torso", "models/player/demon/head.abc", "skins/player/demon/demon.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Waist";
		pNode->m_bWhenDead = false;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("#Head");
		pNode->AddChild("L_UpArm");
		pNode->AddChild("L_ForeArm");
		pNode->AddChild("L_Hand");
		pNode->AddChild("R_UpArm");
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("R_Hand");
		pNode->AddChild("Waist");
		pNode->AddChild("L_Thigh");
		pNode->AddChild("L_Calf");
		pNode->AddChild("L_Foot");
		pNode->AddChild("R_Thigh");
		pNode->AddChild("R_Calf");
		pNode->AddChild("R_Foot");
	}

	pNode = pInfo->AddNode("Head", "models/player/demon/head.abc", "skins/player/demon/demon_head.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Torso";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("#Head");
	}

	pNode = pInfo->AddNode("L_UpArm", "models/player/demon/L_UpArm.abc", "skins/player/demon/demon.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Torso";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = true;
		pNode->AddChild("L_ForeArm");
		pNode->AddChild("L_Hand");
	}

	pNode = pInfo->AddNode("R_UpArm", "models/player/demon/R_UpArm.abc", "skins/player/demon/demon.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Torso";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("R_Hand");
	}

	pNode = pInfo->AddNode("L_ForeArm", "models/player/demon/L_ForeArm.abc", "skins/player/demon/demon.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_UpArm";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = true;
		pNode->AddChild("L_Hand");
	}

	pNode = pInfo->AddNode("R_ForeArm", "models/player/demon/R_ForeArm.abc", "skins/player/demon/demon.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_UpArm";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = true;
		pNode->AddChild("R_Hand");
	}

	pNode = pInfo->AddNode("L_Hand", "models/player/demon/L_Hand.abc", "skins/player/demon/demon.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_ForeArm";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("R_Hand", "models/player/demon/R_Hand.abc", "skins/player/demon/demon.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_ForeArm";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Waist", "models/player/demon/waist.abc", "skins/player/demon/demon.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Root";
		pNode->m_bWhenDead = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->AddChild("L_Thigh");
		pNode->AddChild("L_Calf");
		pNode->AddChild("L_Foot");
		pNode->AddChild("R_Thigh");
		pNode->AddChild("R_Calf");
		pNode->AddChild("R_Foot");
	}

	pNode = pInfo->AddNode("L_Thigh", "models/player/demon/L_Thigh.abc", "skins/player/demon/demon.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Waist";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("L_Calf");
		pNode->AddChild("L_Foot");
	}

	pNode = pInfo->AddNode("R_Thigh", "models/player/demon/R_Thigh.abc", "skins/player/demon/demon.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Waist";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("R_Calf");
		pNode->AddChild("R_Foot");
	}

	pNode = pInfo->AddNode("L_Calf", "models/player/demon/L_Calf.abc", "skins/player/demon/demon.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_Thigh";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("L_Foot");
	}

	pNode = pInfo->AddNode("R_Calf", "models/player/demon/R_Calf.abc", "skins/player/demon/demon.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_Thigh";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("R_Foot");
	}

	pNode = pInfo->AddNode("L_Foot", "models/player/demon/L_Foot.abc", "skins/player/demon/demon.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_Calf";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("R_Foot", "models/player/demon/R_Foot.abc", "skins/player/demon/demon.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_Calf";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e2950
GibInfo* Register_MODEL_CANNONBALL()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("cannonball");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/cannonball.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/cannonball.dtx");
	}

	pInfo = g_ModelMgr.BeginRegisterModel("cannonball");
	if(!pInfo)
		DebugPrintf("Register_MODEL_CANNONBALL: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = true;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("Cannonball2");
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("Cannonball2", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->m_bWhenDead = false;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e2a70
GibInfo* Register_MODEL_BUSTERFLASH()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("busterflash");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/busterflash.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/busterflash.dtx");
	}

	pInfo = g_ModelMgr.BeginRegisterModel("busterflash");
	if(!pInfo)
		DebugPrintf("Register_MODEL_BUSTSERFLASH: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = true;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("Busterflash");
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("Busterflash", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->m_bWhenDead = false;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e2b90
GibInfo* Register_MODEL_STUMP()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("stump");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/stump.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/stump.dtx");
	}

	pInfo = g_ModelMgr.BeginRegisterModel("stump");
	if(!pInfo)
		DebugPrintf("Register_MODEL_STUMP: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = true;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("d_Torso");
		pNode->AddChild("d_L_Thigh");
		pNode->AddChild("d_L_Calf");
		pNode->AddChild("d_L_Foot");
		pNode->AddChild("d_R_Thigh");
		pNode->AddChild("d_R_Calf");
		pNode->AddChild("d_R_Foot");
		pNode->AddChild("NODE_Normal");
		pNode->AddChild("NODE_Mouth");
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("d_Torso", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "Root";
		pNode->AddChild("d_L_Thigh");
		pNode->AddChild("d_L_Calf");
		pNode->AddChild("d_L_Foot");
		pNode->AddChild("d_R_Thigh");
		pNode->AddChild("d_R_Calf");
		pNode->AddChild("d_R_Foot");
		pNode->AddChild("NODE_Normal");
		pNode->AddChild("NODE_Mouth");
		pNode->m_bWhenDead = false;
		pNode->m_bWhenAlive = false;
		pNode->m_Unknown9b = false;
		pNode->m_bMain = true;
	}

	pNode = pInfo->AddNode("d_L_Thigh", "models/gibs/stump_L_Thigh.abc", "skins/creatures/stump.dtx");
	if(pNode)
	{
		pNode->m_pParent = "d_Torso";
		pNode->AddChild("d_L_Calf");
		pNode->AddChild("d_L_Foot");
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("d_R_Thigh", "models/gibs/stump_R_Thigh.abc", "skins/creatures/stump.dtx");
	if(pNode)
	{
		pNode->m_pParent = "d_Torso";
		pNode->AddChild("d_R_Calf");
		pNode->AddChild("d_R_Foot");
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("d_L_Calf", "models/gibs/stump_L_Calf.abc", "skins/creatures/stump.dtx");
	if(pNode)
	{
		pNode->m_pParent = "d_L_Thigh";
		pNode->AddChild("d_L_Foot");
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("d_R_Calf", "models/gibs/stump_R_Calf.abc", "skins/creatures/stump.dtx");
	if(pNode)
	{
		pNode->m_pParent = "d_R_Thigh";
		pNode->AddChild("d_R_Foot");
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("d_L_Foot", "models/gibs/stump_L_Foot.abc", "skins/creatures/stump.dtx");
	if(pNode)
	{
		pNode->m_pParent = "d_L_Calf";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("d_R_Foot", "models/gibs/stump_R_Foot.abc", "skins/creatures/stump.dtx");
	if(pNode)
	{
		pNode->m_pParent = "d_R_Calf";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("NODE_Normal", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "d_Torso";
		pNode->m_bWhenAlive = false;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("NODE_Mouth", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "d_Torso";
		pNode->m_bWhenAlive = false;
		pNode->m_bWhenDead = false;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e32c0
GibInfo* Register_MODEL_UNIPSYCHO()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("unipsycho");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/unipsycho.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/unipsycho.dtx");
	}

	pInfo = g_ModelMgr.BeginRegisterModel("unipsycho");
	if(!pInfo)
		DebugPrintf("Register_MODEL_UNIPSYCHO: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = true;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("Axel");
		pNode->AddChild("Wheel");
		pNode->AddChild("Legs");
		pNode->AddChild("Torso");
		pNode->AddChild("Head");
		pNode->AddChild("L_Up_Arm");
		pNode->AddChild("R_Up_Arm");
		pNode->AddChild("L_ForeArm");
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("#head");
		pNode->AddChild("#lhand");
		pNode->AddChild("#rhand");
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("Axel", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "Root";
		pNode->AddChild("Wheel");
		pNode->AddChild("Legs");
		pNode->AddChild("Torso");
		pNode->AddChild("Head");
		pNode->AddChild("L_Up_Arm");
		pNode->AddChild("R_Up_Arm");
		pNode->AddChild("L_ForeArm");
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("#head");
		pNode->AddChild("#lhand");
		pNode->AddChild("#rhand");
		pNode->m_bWhenAlive = false;
		pNode->m_bWhenDead = true;
		pNode->m_bMain = true;
	}

	pNode = pInfo->AddNode("Wheel", "models/creatures/uniwheel.abc", "skins/creatures/unipsycho.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Axel";
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Legs", "models/creatures/UniLegs.abc", "skins/creatures/unipsycho.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Axel";
		pNode->AddChild("Torso");
		pNode->AddChild("Head");
		pNode->AddChild("L_Up_Arm");
		pNode->AddChild("R_Up_Arm");
		pNode->AddChild("L_ForeArm");
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("#head");
		pNode->AddChild("#lhand");
		pNode->AddChild("#rhand");
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
	}

	pNode = pInfo->AddNode("Torso", "models/gibs/uni_torso.abc", "skins/creatures/unipsycho.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Legs";
		pNode->AddChild("Head");
		pNode->AddChild("L_Up_Arm");
		pNode->AddChild("R_Up_Arm");
		pNode->AddChild("L_ForeArm");
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("#head");
		pNode->AddChild("#lhand");
		pNode->AddChild("#rhand");
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Head", "models/gibs/uni_head.abc", "skins/gibs/unipsycho_head.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Torso";
		pNode->AddChild("#head");
		pNode->m_bWhenAlive = false;
		pNode->m_bWhenDead = true;
	}

	pNode = pInfo->AddNode("L_Up_Arm", "models/gibs/uni_L_UpArm.abc", "skins/creatures/unipsycho.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Torso";
		pNode->AddChild("L_ForeArm");
		pNode->AddChild("#lhand");
		pNode->m_bWhenAlive = false;
		pNode->m_bWhenDead = true;
	}

	pNode = pInfo->AddNode("R_Up_Arm", "models/gibs/uni_R_UpArm.abc", "skins/creatures/unipsycho.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Torso";
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("#rhand");
		pNode->m_bWhenAlive = false;
		pNode->m_bWhenDead = true;
	}

	pNode = pInfo->AddNode("L_ForeArm", "models/gibs/unipsycho_L_ForeArm.abc", "skins/creatures/unipsycho.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_Up_Arm";
		pNode->AddChild("#lhand");
		pNode->m_bWhenAlive = false;
		pNode->m_bWhenDead = true;
	}

	pNode = pInfo->AddNode("R_ForeArm", "models/gibs/unipsycho_R_ForeArm.abc", "skins/creatures/unipsycho.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_Up_Arm";
		pNode->AddChild("#rhand");
		pNode->m_bWhenAlive = false;
		pNode->m_bWhenDead = true;
	}

	pNode = pInfo->AddNode("#lhand", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "L_ForeArm";
		pNode->m_bWhenAlive = false;
		pNode->m_bWhenDead = true;
	}

	pNode = pInfo->AddNode("#rhand", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "R_ForeArm";
		pNode->m_bWhenAlive = false;
		pNode->m_bWhenDead = true;
	}

	pNode = pInfo->AddNode("#head", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "Head";
		pNode->m_bWhenAlive = false;
		pNode->m_bWhenDead = true;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e3d00
GibInfo* Register_MODEL_ARACHNICLOWN()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("arachniclown");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/arachniclown.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/arachniclown.dtx");
	}

	pInfo = g_ModelMgr.BeginRegisterModel("arachniclown");
	if(!pInfo)
		DebugPrintf("Register_MODEL_CANNONBALL: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = true;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("Abdomen");
		pNode->AddChild("LowerTorso");
		pNode->AddChild("UpperTorso");
		pNode->AddChild("Head");
		pNode->AddChild("L_Hair");
		pNode->AddChild("R_Hair");
		pNode->AddChild("L_UpperArm");
		pNode->AddChild("L_Forearm");
		pNode->AddChild("L_Hand");
		pNode->AddChild("R_UpperArm");
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("R_Hand");
		pNode->AddChild("Leg_front_1");
		pNode->AddChild("Leg_front_2");
		pNode->AddChild("Leg_front_3");
		pNode->AddChild("L_FrontLeg_1");
		pNode->AddChild("L_FrontLeg_2");
		pNode->AddChild("L_FrontLeg_3");
		pNode->AddChild("R_FrontLeg_1");
		pNode->AddChild("R_FrontLeg_2");
		pNode->AddChild("R_FrontLeg_3");
		pNode->AddChild("L_RearLeg_1");
		pNode->AddChild("L_RearLeg_2");
		pNode->AddChild("L_RearLeg_3");
		pNode->AddChild("R_RearLeg_1");
		pNode->AddChild("R_RearLeg_2");
		pNode->AddChild("R_RearLeg_3");
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("Abdomen", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "Root";
		pNode->AddChild("LowerTorso");
		pNode->AddChild("UpperTorso");
		pNode->AddChild("Head");
		pNode->AddChild("L_Hair");
		pNode->AddChild("R_Hair");
		pNode->AddChild("L_UpperArm");
		pNode->AddChild("L_Forearm");
		pNode->AddChild("L_Hand");
		pNode->AddChild("R_UpperArm");
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("R_Hand");
		pNode->AddChild("Leg_front_1");
		pNode->AddChild("Leg_front_2");
		pNode->AddChild("Leg_front_3");
		pNode->AddChild("L_FrontLeg_1");
		pNode->AddChild("L_FrontLeg_2");
		pNode->AddChild("L_FrontLeg_3");
		pNode->AddChild("R_FrontLeg_1");
		pNode->AddChild("R_FrontLeg_2");
		pNode->AddChild("R_FrontLeg_3");
		pNode->AddChild("L_RearLeg_1");
		pNode->AddChild("L_RearLeg_2");
		pNode->AddChild("L_RearLeg_3");
		pNode->AddChild("R_RearLeg_1");
		pNode->AddChild("R_RearLeg_2");
		pNode->AddChild("R_RearLeg_3");
		pNode->m_bWhenDead = false;
		pNode->m_bMain = true;
	}

	pNode = pInfo->AddNode("LowerTorso", "models/gibs/Aclown_LowTorso.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Abdomen";
		pNode->AddChild("UpperTorso");
		pNode->AddChild("Head");
		pNode->AddChild("L_Hair");
		pNode->AddChild("R_Hair");
		pNode->AddChild("L_UpperArm");
		pNode->AddChild("L_Forearm");
		pNode->AddChild("L_Hand");
		pNode->AddChild("R_UpperArm");
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("R_Hand");
	}

	pNode = pInfo->AddNode("UpperTorso", "models/gibs/Aclown_UpTorso.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "LowerTorso";
		pNode->AddChild("Head");
		pNode->AddChild("L_Hair");
		pNode->AddChild("R_Hair");
		pNode->AddChild("L_UpperArm");
		pNode->AddChild("L_Forearm");
		pNode->AddChild("L_Hand");
		pNode->AddChild("R_UpperArm");
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("R_Hand");
	}

	pNode = pInfo->AddNode("Head", "models/gibs/Aclown_Head.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "UpperTorso";
		pNode->AddChild("L_Hair");
		pNode->AddChild("R_Hair");
	}

	pNode = pInfo->AddNode("L_Hair", "models/gibs/Aclown_L_Hair.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Head";
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("R_Hair", "models/gibs/Aclown_R_Hair.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Head";
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("L_UpperArm", "models/gibs/Aclown_L_UpArm.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "UpperTorso";
		pNode->AddChild("L_Forearm");
		pNode->AddChild("L_Hand");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("L_Forearm", "models/gibs/Aclown_L_Forearm.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_UpperArm";
		pNode->AddChild("L_Hand");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("L_Hand", "models/gibs/Aclown_L_Hand.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_Forearm";
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("R_UpperArm", "models/gibs/Aclown_R_UpArm.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "UpperTorso";
		pNode->AddChild("R_Forearm");
		pNode->AddChild("R_Hand");
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("R_Forearm", "models/gibs/Aclown_R_Forearm.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_UpperArm";
		pNode->AddChild("R_Hand");
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("R_Hand", "models/gibs/Aclown_R_Hand.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_Forearm";
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Leg_Front_1", "models/gibs/Aclown_Leg1.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Abdomen";
		pNode->AddChild("Leg_Front_2");
		pNode->AddChild("Leg_Front_3");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("Leg_Front_2", "models/gibs/Aclown_Leg2.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Leg_Front_1";
		pNode->AddChild("Leg_Front_3");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("Leg_Front_3", "models/gibs/Aclown_Leg3.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Leg_Front_2";
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("L_FrontLeg_1", "models/gibs/Aclown_Leg1.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Abdomen";
		pNode->AddChild("L_FrontLeg_2");
		pNode->AddChild("L_FrontLeg_3");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("L_FrontLeg_2", "models/gibs/Aclown_Leg2.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_FrontLeg_1";
		pNode->AddChild("L_FrontLeg_3");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("L_FrontLeg_3", "models/gibs/Aclown_Leg3.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_FrontLeg_2";
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("R_FrontLeg_1", "models/gibs/Aclown_Leg1.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Abdomen";
		pNode->AddChild("R_FrontLeg_2");
		pNode->AddChild("R_FrontLeg_3");
	}

	pNode = pInfo->AddNode("R_FrontLeg_2", "models/gibs/Aclown_Leg2.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_FrontLeg_1";
		pNode->AddChild("R_FrontLeg_3");
	}

	pNode = pInfo->AddNode("R_FrontLeg_3", "models/gibs/Aclown_Leg3.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_FrontLeg_2";
	}

	pNode = pInfo->AddNode("L_RearLeg_1", "models/gibs/Aclown_Leg1.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Abdomen";
		pNode->AddChild("L_RearLeg_2");
		pNode->AddChild("L_RearLeg_3");
	}

	pNode = pInfo->AddNode("L_RearLeg_2", "models/gibs/Aclown_Leg2.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_RearLeg_1";
		pNode->AddChild("L_RearLeg_3");
	}

	pNode = pInfo->AddNode("L_RearLeg_3", "models/gibs/Aclown_Leg3.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_RearLeg_2";
	}

	pNode = pInfo->AddNode("R_RearLeg_1", "models/gibs/Aclown_Leg1.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Abdomen";
		pNode->AddChild("R_RearLeg_2");
		pNode->AddChild("R_RearLeg_3");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("R_RearLeg_2", "models/gibs/Aclown_Leg2.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_RearLeg_1";
		pNode->AddChild("R_RearLeg_3");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("R_RearLeg_3", "models/gibs/Aclown_Leg3.abc", "skins/creatures/arachniclown.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_RearLeg_2";
		pNode->m_bWhenAlive = true;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e4fc0
GibInfo* Register_MODEL_FATLADY()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("FatLady");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/FatLady.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/FatLady.dtx");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/Fat_Gibs.dtx");
	}

	pInfo = g_ModelMgr.BeginRegisterModel("FatLady");
	if(!pInfo)
		DebugPrintf("Register_MODEL_FATLADY: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = false;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("FatLady");
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("FatLady", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "Root";
		pNode->m_bWhenDead = false;
		pNode->m_bMain = true;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e5100
GibInfo* Register_MODEL_ROTSACK()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("rot_crawl");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/rot_crawl.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/rot_crawl.dtx");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/rotsack_gibs.dtx");
	}

	pInfo = g_ModelMgr.BeginRegisterModel("rot_crawl");
	if(!pInfo)
		DebugPrintf("Register_MODEL_ROTSACK: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = false;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("Rotsack");
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("Rotsack", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "Root";
		pNode->m_bWhenDead = false;
		pNode->m_bMain = true;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e5240
GibInfo* Register_MODEL_ROTSACK_HANGING()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("rot_hang");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/rot_hang.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/rot_hang.dtx");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/rotsack_gibs.dtx");
	}

	pInfo = g_ModelMgr.BeginRegisterModel("rot_hang");
	if(!pInfo)
		DebugPrintf("Register_MODEL_ROTSACK_HANGING: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = false;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("Rotsack");
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("Rotsack", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "Root";
		pNode->m_bWhenDead = false;
		pNode->m_bMain = true;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e5380
GibInfo* Register_MODEL_GASBAG()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("gasbag");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/gasbag.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/gasbag.dtx");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/gasbag_gibs.dtx");
	}

	pInfo = g_ModelMgr.BeginRegisterModel("gasbag");
	if(!pInfo)
		DebugPrintf("Register_MODEL_GASBAG: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = false;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("Gasbag");
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("Gasbag", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "Root";
		pNode->m_bWhenDead = false;
		pNode->m_bMain = true;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e54c0
GibInfo* Register_MODEL_LARVA()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("larva");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/larva.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/larva.dtx");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/larva_gibs.dtx");
	}

	pInfo = g_ModelMgr.BeginRegisterModel("larva");
	if(!pInfo)
		DebugPrintf("Register_MODEL_LARVA: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = true;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("SegmentB");
		pNode->AddChild("SegmentA");
		pNode->AddChild("Head");
		pNode->AddChild("Jaw");
		pNode->AddChild("l_leg1");
		pNode->AddChild("l_leg2");
		pNode->AddChild("l_leg3");
		pNode->AddChild("r_leg1");
		pNode->AddChild("r_leg2");
		pNode->AddChild("r_leg3");
		pNode->AddChild("SegmentC");
		pNode->AddChild("SegmentD");
		pNode->AddChild("SegmentE");
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("SegmentB", "models/gibs/larva_segmentb.abc", "skins/creatures/larvagib.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Root";
		pNode->m_bWhenDead = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->AddChild("SegmentA");
		pNode->AddChild("Head");
		pNode->AddChild("Jaw");
		pNode->AddChild("l_leg1");
		pNode->AddChild("l_leg2");
		pNode->AddChild("l_leg3");
		pNode->AddChild("r_leg1");
		pNode->AddChild("r_leg2");
		pNode->AddChild("r_leg3");
		pNode->AddChild("SegmentC");
		pNode->AddChild("SegmentD");
		pNode->AddChild("SegmentE");
	}

	pNode = pInfo->AddNode("SegmentA", "models/gibs/larva_segmentb.abc", "skins/creatures/larvagib.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentB";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("SegmentA");
		pNode->AddChild("Head");
		pNode->AddChild("Jaw");
		pNode->AddChild("l_leg1");
		pNode->AddChild("l_leg2");
		pNode->AddChild("l_leg3");
		pNode->AddChild("r_leg1");
		pNode->AddChild("r_leg2");
		pNode->AddChild("r_leg3");
	}

	pNode = pInfo->AddNode("Head", "models/gibs/larva_head.abc", "skins/creatures/larvagib.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("Head");
		pNode->AddChild("Jaw");
	}

	pNode = pInfo->AddNode("Jaw", "models/gibs/larva_jaw.abc", "skins/creatures/larvagib.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Head";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("l_leg1", "models/gibs/larva_l_leg1.abc", "skins/creatures/larvagib.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("l_leg2");
		pNode->AddChild("l_leg3");
	}

	pNode = pInfo->AddNode("l_leg2", "models/gibs/larva_l_leg2.abc", "skins/creatures/larvagib.dtx");
	if(pNode)
	{
		pNode->m_pParent = "l_leg1";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("l_leg3");
	}

	pNode = pInfo->AddNode("l_leg3", "models/gibs/larva_l_leg3.abc", "skins/creatures/larvagib.dtx");
	if(pNode)
	{
		pNode->m_pParent = "l_leg2";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("r_leg1", "models/gibs/larva_r_leg1.abc", "skins/creatures/larvagib.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("r_leg2");
		pNode->AddChild("r_leg3");
	}

	pNode = pInfo->AddNode("r_leg2", "models/gibs/larva_r_leg2.abc", "skins/creatures/larvagib.dtx");
	if(pNode)
	{
		pNode->m_pParent = "r_leg1";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("r_leg3");
	}

	pNode = pInfo->AddNode("r_leg3", "models/gibs/larva_r_leg3.abc", "skins/creatures/larvagib.dtx");
	if(pNode)
	{
		pNode->m_pParent = "r_leg2";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("SegmentC", "models/gibs/larva_segmentC.abc", "skins/creatures/larvagib.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentB";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("SegmentD");
		pNode->AddChild("SegmentE");
	}

	pNode = pInfo->AddNode("SegmentD", "models/gibs/larva_segmentD.abc", "skins/creatures/larvagib.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentC";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("SegmentE");
	}

	pNode = pInfo->AddNode("SegmentE", "models/gibs/larva_segmentE.abc", "skins/creatures/larvagib.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentD";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e5fc0
GibInfo* Register_MODEL_BLADEMASTER()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("BladeMaster");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/blademaster.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/blademaster.dtx");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/blade_gibs.dtx");
	}

	pInfo = g_ModelMgr.BeginRegisterModel("BladeMaster");
	if(!pInfo)
		DebugPrintf("Register_MODEL_BLADEMASTER: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = true;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
		pNode->AddChild("Torso");
		pNode->AddChild("Waist");
		pNode->AddChild("Head");
		pNode->AddChild("L_UpArm");
		pNode->AddChild("L_ForeArm");
		pNode->AddChild("L_Hand");
		pNode->AddChild("R_UpArm");
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("R_Hand");
		pNode->AddChild("L_Thigh");
		pNode->AddChild("L_Calf");
		pNode->AddChild("L_Foot");
		pNode->AddChild("R_Thigh");
		pNode->AddChild("R_Calf");
		pNode->AddChild("R_Foot");
		pNode->AddChild("R_Knife");
		pNode->AddChild("L_Knife");
	}

	pNode = pInfo->AddNode("Torso", "models/gibs/blade_torso.abc", "skins/creatures/bladegibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Root";
		pNode->m_bWhenDead = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->AddChild("Head");
		pNode->AddChild("L_UpArm");
		pNode->AddChild("L_ForeArm");
		pNode->AddChild("L_Hand");
		pNode->AddChild("R_UpArm");
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("R_Hand");
		pNode->AddChild("Waist");
		pNode->AddChild("L_Thigh");
		pNode->AddChild("L_Calf");
		pNode->AddChild("L_Foot");
		pNode->AddChild("R_Thigh");
		pNode->AddChild("R_Calf");
		pNode->AddChild("R_Foot");
		pNode->AddChild("L_Knife");
		pNode->AddChild("R_Knife");
	}

	pNode = pInfo->AddNode("Head", "models/gibs/blade_head.abc", "skins/creatures/bladegibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Torso";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("L_UpArm", "models/gibs/blade_L_UpArm.abc", "skins/creatures/bladegibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Torso";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = true;
		pNode->AddChild("L_ForeArm");
		pNode->AddChild("L_Hand");
		pNode->AddChild("L_Knife");
	}

	pNode = pInfo->AddNode("R_UpArm", "models/gibs/blade_R_UpArm.abc", "skins/creatures/bladegibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Torso";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("R_ForeArm");
		pNode->AddChild("R_Hand");
		pNode->AddChild("R_Knife");
	}

	pNode = pInfo->AddNode("L_ForeArm", "models/gibs/blade_L_ForeArm.abc", "skins/creatures/bladegibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_UpArm";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = true;
		pNode->AddChild("L_Hand");
		pNode->AddChild("L_Knife");
	}

	pNode = pInfo->AddNode("R_ForeArm", "models/gibs/blade_R_ForeArm.abc", "skins/creatures/bladegibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_UpArm";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("R_Hand");
		pNode->AddChild("R_Knife");
	}

	pNode = pInfo->AddNode("L_Hand", "models/gibs/blade_L_Hand.abc", "skins/creatures/bladegibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_ForeArm";
		pNode->AddChild("L_Knife");
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("L_Knife", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "L_Hand";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("R_Hand", "models/gibs/blade_R_Hand.abc", "skins/creatures/bladegibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_ForeArm";
		pNode->AddChild("R_Knife");
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("R_Knife", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "R_Hand";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Waist", "models/gibs/blade_waist.abc", "skins/creatures/bladegibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Torso";
		pNode->m_bWhenDead = false;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("L_Thigh");
		pNode->AddChild("L_Calf");
		pNode->AddChild("L_Foot");
		pNode->AddChild("R_Thigh");
		pNode->AddChild("R_Calf");
		pNode->AddChild("R_Foot");
	}

	pNode = pInfo->AddNode("L_Thigh", "models/gibs/blade_L_Thigh.abc", "skins/creatures/bladegibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Waist";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("L_Calf");
		pNode->AddChild("L_Foot");
	}

	pNode = pInfo->AddNode("R_Thigh", "models/gibs/blade_R_Thigh.abc", "skins/creatures/bladegibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Waist";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("R_Calf");
		pNode->AddChild("R_Foot");
	}

	pNode = pInfo->AddNode("L_Calf", "models/gibs/blade_L_Calf.abc", "skins/creatures/bladegibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_Thigh";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("L_Foot");
	}

	pNode = pInfo->AddNode("R_Calf", "models/gibs/blade_R_Calf.abc", "skins/creatures/bladegibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_Thigh";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("R_Foot");
	}

	pNode = pInfo->AddNode("L_Foot", "models/gibs/blade_L_Foot.abc", "skins/creatures/bladegibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "L_Calf";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("R_Foot", "models/gibs/blade_R_Foot.abc", "skins/creatures/bladegibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "R_Calf";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e6d40
GibInfo* Register_MODEL_STRUTTER_FIRE()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("StrutterFire");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/strutter.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/strutter.dtx");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/strutter.dtx");
	}

	pInfo = g_ModelMgr.BeginRegisterModel("StrutterFire");
	if(!pInfo)
		DebugPrintf("Register_MODEL_STRUTTER_FIRE: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = true;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
		pNode->AddChild("SegmentA");
		pNode->AddChild("SegmentB");
		pNode->AddChild("RF_Leg1");
		pNode->AddChild("RF_Leg2");
		pNode->AddChild("LF_Leg1");
		pNode->AddChild("LF_Leg2");
		pNode->AddChild("RR_Leg1");
		pNode->AddChild("RR_Leg2");
		pNode->AddChild("LR_Leg1");
		pNode->AddChild("LR_Leg2");
		pNode->AddChild("#NULL_Beak1");
		pNode->AddChild("#NULL_Beak2");
		pNode->AddChild("#NULL_Beak3");
		pNode->AddChild("Beak1");
		pNode->AddChild("Beak2");
		pNode->AddChild("Beak3");
		pNode->AddChild("Spike1");
		pNode->AddChild("Spike2");
		pNode->AddChild("Spike3");
		pNode->AddChild("Spike4");
		pNode->AddChild("Spike5");
		pNode->AddChild("Spike6");
		pNode->AddChild("Spike7");
		pNode->AddChild("Spike8");
		pNode->AddChild("Spike9");
		pNode->AddChild("Spike10");
		pNode->AddChild("Spike11");
		pNode->AddChild("Spike12");
		pNode->AddChild("Spike13");
	}

	pNode = pInfo->AddNode("SegmentA", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "Root";
		pNode->m_bWhenDead = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->AddChild("SegmentB");
		pNode->AddChild("RF_Leg1");
		pNode->AddChild("RF_Leg2");
		pNode->AddChild("LF_Leg1");
		pNode->AddChild("LF_Leg2");
		pNode->AddChild("RR_Leg1");
		pNode->AddChild("RR_Leg2");
		pNode->AddChild("LR_Leg1");
		pNode->AddChild("LR_Leg2");
		pNode->AddChild("#NULL_Beak1");
		pNode->AddChild("#NULL_Beak2");
		pNode->AddChild("#NULL_Beak3");
		pNode->AddChild("Beak1");
		pNode->AddChild("Beak2");
		pNode->AddChild("Beak3");
		pNode->AddChild("Spike1");
		pNode->AddChild("Spike2");
		pNode->AddChild("Spike3");
		pNode->AddChild("Spike4");
		pNode->AddChild("Spike5");
		pNode->AddChild("Spike6");
		pNode->AddChild("Spike7");
		pNode->AddChild("Spike8");
		pNode->AddChild("Spike9");
		pNode->AddChild("Spike10");
		pNode->AddChild("Spike11");
		pNode->AddChild("Spike12");
		pNode->AddChild("Spike13");
	}

	pNode = pInfo->AddNode("SegmentB", "models/gibs/strut_SegmentB.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("SegmentB");
		pNode->AddChild("RR_Leg1");
		pNode->AddChild("RR_Leg2");
		pNode->AddChild("LR_Leg1");
		pNode->AddChild("LR_Leg2");
	}

	pNode = pInfo->AddNode("RR_Leg1", "models/gibs/strut_RR_Leg1.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentB";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("RR_Leg2");
	}

	pNode = pInfo->AddNode("RR_Leg2", "models/gibs/strut_RR_Leg2.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "RR_Leg1";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("LR_Leg1", "models/gibs/strut_LR_Leg1.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentB";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("LR_Leg2");
	}

	pNode = pInfo->AddNode("LR_Leg2", "models/gibs/strut_LR_Leg2.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "LR_Leg1";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("RF_Leg1", "models/gibs/strut_RF_Leg1.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentB";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("RF_Leg2");
	}

	pNode = pInfo->AddNode("RF_Leg2", "models/gibs/strut_RF_Leg2.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "RF_Leg1";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("LF_Leg1", "models/gibs/strut_LF_Leg1.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentB";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("LF_Leg2");
	}

	pNode = pInfo->AddNode("LF_Leg2", "models/gibs/strut_LF_Leg2.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "LF_Leg1";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("#NULL_Beak1", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("Beak1");
	}

	pNode = pInfo->AddNode("Beak1", "models/gibs/strut_Beak1.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Beak1";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("#NULL_Beak2", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("Beak2");
	}

	pNode = pInfo->AddNode("Beak2", "models/gibs/strut_Beak2.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Beak2";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("#NULL_Beak3", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("Beak3");
	}

	pNode = pInfo->AddNode("Beak3", "models/gibs/strut_Beak3.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Beak3";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike1", "models/gibs/strut_Spike1.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike2", "models/gibs/strut_Spike1.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike3", "models/gibs/strut_Spike1.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike4", "models/gibs/strut_Spike1.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike5", "models/gibs/strut_Spike1.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike6", "models/gibs/strut_Spike1.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike7", "models/gibs/strut_Spike1.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike8", "models/gibs/strut_Spike1.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike9", "models/gibs/strut_Spike1.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike10", "models/gibs/strut_Spike1.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike11", "models/gibs/strut_Spike1.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike12", "models/gibs/strut_Spike1.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike13", "models/gibs/strut_Spike1.abc", "skins/creatures/strutter.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e8090
GibInfo* Register_MODEL_STRUTTER_ICE()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("StrutterIce");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/strutter.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/strutter2.dtx");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/strutter2.dtx");
	}

	pInfo = g_ModelMgr.BeginRegisterModel("StrutterIce");
	if(!pInfo)
		DebugPrintf("Register_MODEL_STRUTTER_ICE: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = true;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
		pNode->AddChild("SegmentA");
		pNode->AddChild("SegmentB");
		pNode->AddChild("RF_Leg1");
		pNode->AddChild("RF_Leg2");
		pNode->AddChild("LF_Leg1");
		pNode->AddChild("LF_Leg2");
		pNode->AddChild("RR_Leg1");
		pNode->AddChild("RR_Leg2");
		pNode->AddChild("LR_Leg1");
		pNode->AddChild("LR_Leg2");
		pNode->AddChild("#NULL_Beak1");
		pNode->AddChild("#NULL_Beak2");
		pNode->AddChild("#NULL_Beak3");
		pNode->AddChild("Beak1");
		pNode->AddChild("Beak2");
		pNode->AddChild("Beak3");
		pNode->AddChild("Spike1");
		pNode->AddChild("Spike2");
		pNode->AddChild("Spike3");
		pNode->AddChild("Spike4");
		pNode->AddChild("Spike5");
		pNode->AddChild("Spike6");
		pNode->AddChild("Spike7");
		pNode->AddChild("Spike8");
		pNode->AddChild("Spike9");
		pNode->AddChild("Spike10");
		pNode->AddChild("Spike11");
		pNode->AddChild("Spike12");
		pNode->AddChild("Spike13");
	}

	pNode = pInfo->AddNode("SegmentA", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "Root";
		pNode->m_bWhenDead = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->AddChild("SegmentB");
		pNode->AddChild("RF_Leg1");
		pNode->AddChild("RF_Leg2");
		pNode->AddChild("LF_Leg1");
		pNode->AddChild("LF_Leg2");
		pNode->AddChild("RR_Leg1");
		pNode->AddChild("RR_Leg2");
		pNode->AddChild("LR_Leg1");
		pNode->AddChild("LR_Leg2");
		pNode->AddChild("#NULL_Beak1");
		pNode->AddChild("#NULL_Beak2");
		pNode->AddChild("#NULL_Beak3");
		pNode->AddChild("Beak1");
		pNode->AddChild("Beak2");
		pNode->AddChild("Beak3");
		pNode->AddChild("Spike1");
		pNode->AddChild("Spike2");
		pNode->AddChild("Spike3");
		pNode->AddChild("Spike4");
		pNode->AddChild("Spike5");
		pNode->AddChild("Spike6");
		pNode->AddChild("Spike7");
		pNode->AddChild("Spike8");
		pNode->AddChild("Spike9");
		pNode->AddChild("Spike10");
		pNode->AddChild("Spike11");
		pNode->AddChild("Spike12");
		pNode->AddChild("Spike13");
	}

	pNode = pInfo->AddNode("SegmentB", "@0models/gibs/strut_SegmentB.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("SegmentB");
		pNode->AddChild("RR_Leg1");
		pNode->AddChild("RR_Leg2");
		pNode->AddChild("LR_Leg1");
		pNode->AddChild("LR_Leg2");
	}

	pNode = pInfo->AddNode("RR_Leg1", "@0models/gibs/strut_RR_Leg1.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentB";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("RR_Leg2");
	}

	pNode = pInfo->AddNode("RR_Leg2", "@0models/gibs/strut_RR_Leg2.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "RR_Leg1";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("LR_Leg1", "@0models/gibs/strut_LR_Leg1.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentB";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("LR_Leg2");
	}

	pNode = pInfo->AddNode("LR_Leg2", "@0models/gibs/strut_LR_Leg2.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "LR_Leg1";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("RF_Leg1", "@0models/gibs/strut_RF_Leg1.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentB";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("RF_Leg2");
	}

	pNode = pInfo->AddNode("RF_Leg2", "@0models/gibs/strut_RF_Leg2.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "RF_Leg1";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("LF_Leg1", "@0models/gibs/strut_LF_Leg1.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentB";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("LF_Leg2");
	}

	pNode = pInfo->AddNode("LF_Leg2", "@0models/gibs/strut_LF_Leg2.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "LF_Leg1";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("#NULL_Beak1", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("Beak1");
	}

	pNode = pInfo->AddNode("Beak1", "@0models/gibs/strut_Beak1.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Beak1";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("#NULL_Beak2", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("Beak2");
	}

	pNode = pInfo->AddNode("Beak2", "@0models/gibs/strut_Beak2.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Beak2";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("#NULL_Beak3", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
		pNode->AddChild("Beak3");
	}

	pNode = pInfo->AddNode("Beak3", "@0models/gibs/strut_Beak3.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "Beak3";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike1", "@0models/gibs/strut_Spike1.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike2", "@0models/gibs/strut_Spike1.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike3", "@0models/gibs/strut_Spike1.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike4", "@0models/gibs/strut_Spike1.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike5", "@0models/gibs/strut_Spike1.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike6", "@0models/gibs/strut_Spike1.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike7", "@0models/gibs/strut_Spike1.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike8", "@0models/gibs/strut_Spike1.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike9", "@0models/gibs/strut_Spike1.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike10", "@0models/gibs/strut_Spike1.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike11", "@0models/gibs/strut_Spike1.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike12", "@0models/gibs/strut_Spike1.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("Spike13", "@0models/gibs/strut_Spike1.abc", "skins/creatures/strutter2.dtx");
	if(pNode)
	{
		pNode->m_pParent = "SegmentA";
		pNode->m_bWhenDead = true;
		pNode->m_bWhenAlive = false;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e93e0
GibInfo* Register_MODEL_TICKLER()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("Tickler");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/tickler.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/tickler.dtx");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/tickler_gibs.dtx");
	}

	pInfo = g_ModelMgr.BeginRegisterModel("Tickler");
	if(!pInfo)
		DebugPrintf("Register_MODEL_TICKLER: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = false;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("d_tickler");
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("d_tickler", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "Root";
		pNode->m_bWhenDead = false;
		pNode->m_bMain = true;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e9520
GibInfo* Register_MODEL_STRONGMAN()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("Strongman");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/strongman.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/strongman.dtx");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/ball_gibs.dtx");
	}

	pInfo = g_ModelMgr.BeginRegisterModel("Strongman");
	if(!pInfo)
		DebugPrintf("Register_MODEL_STRONGMAN: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = false;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("d_Strongman_Stretched");
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("d_Strongman_Stretched", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "Root";
		pNode->m_bWhenDead = false;
		pNode->m_bMain = true;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e9660
GibInfo* Register_MODEL_GRINDER()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("Grinder");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/grinder.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/grinder.dtx");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/grinder_gibs.dtx");
	}

	pInfo = g_ModelMgr.BeginRegisterModel("Grinder");
	if(!pInfo)
		DebugPrintf("Register_MODEL_GRINDER: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = false;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("d_Grinder_Stretched");
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("d_Grinder_Stretched", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "Root";
		pNode->m_bWhenDead = false;
		pNode->m_bMain = true;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// 0x100e97b0
GibInfo* Register_MODEL_MEANIE_BEANIE()
{
	GibInfo *pInfo = g_ModelMgr.FindInfo("MeanieBeanie");
	if(pInfo)
		return pInfo;

	if(g_CacheList.m_bActive == true)
	{
		g_CacheList.Add(FT_MODEL, "models/creatures/MeanieBeanie.abc");
		g_CacheList.Add(FT_TEXTURE, "skins/creatures/MeanieBeanie.dtx");
	}

	pInfo = g_ModelMgr.BeginRegisterModel("MeanieBeanie");
	if(!pInfo)
		DebugPrintf("Register_MODEL_MEANIE_BEANIE: BeginRegisterModel returned NULL.");
	pInfo->m_bCanBreak = true;

	GibNode *pNode = pInfo->AddNode("Root", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = 0;
		pNode->AddChild("body");
		pNode->AddChild("head");
		pNode->AddChild("nose");
		pNode->AddChild("rotor");
		pNode->AddChild("l_hair");
		pNode->AddChild("r_hair");
		pNode->AddChild("l_uparm");
		pNode->AddChild("l_forearm");
		pNode->AddChild("l_hand");
		pNode->AddChild("r_uparm");
		pNode->AddChild("r_forearm");
		pNode->AddChild("r_hand");
		pNode->AddChild("l_leg");
		pNode->AddChild("l_foot");
		pNode->AddChild("r_leg");
		pNode->AddChild("r_foot");
		pNode->m_bFixed = true;
		pNode->m_Unknown9b = false;
		pNode->m_bWhenAlive = false;
		pNode->m_bMain = true;
		pNode->m_bWhenDead = false;
	}

	pNode = pInfo->AddNode("body", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "root";
		pNode->AddChild("head");
		pNode->AddChild("nose");
		pNode->AddChild("rotor");
		pNode->AddChild("l_hair");
		pNode->AddChild("r_hair");
		pNode->AddChild("l_uparm");
		pNode->AddChild("l_forearm");
		pNode->AddChild("l_hand");
		pNode->AddChild("r_uparm");
		pNode->AddChild("r_forearm");
		pNode->AddChild("r_hand");
		pNode->AddChild("l_leg");
		pNode->AddChild("l_foot");
		pNode->AddChild("r_leg");
		pNode->AddChild("r_foot");
		pNode->m_bWhenDead = false;
		pNode->m_bMain = true;
	}

	pNode = pInfo->AddNode("head", "models/gibs/Meanie_head.abc", "models/gibs/Meanie_gibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "body";
		pNode->AddChild("head");
		pNode->AddChild("nose");
		pNode->AddChild("rotor");
		pNode->AddChild("l_hair");
		pNode->AddChild("r_hair");
	}

	pNode = pInfo->AddNode("rotor", 0, 0);
	if(pNode)
	{
		pNode->m_pParent = "head";
		pNode->m_bWhenAlive = false;
	}

	pNode = pInfo->AddNode("nose", "models/gibs/Meanie_nose.abc", "models/gibs/Meanie_gibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "head";
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("l_hair", "models/gibs/Meanie_l_hair.abc", "models/gibs/Meanie_gibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "head";
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("r_hair", "models/gibs/Meanie_r_hair.abc", "models/gibs/Meanie_gibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "head";
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("l_uparm", "models/gibs/Meanie_l_uparm.abc", "models/gibs/Meanie_gibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "body";
		pNode->AddChild("l_forearm");
		pNode->AddChild("l_hand");
	}

	pNode = pInfo->AddNode("l_forearm", "models/gibs/Meanie_l_forearm.abc", "models/gibs/Meanie_gibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "l_uparm";
		pNode->AddChild("l_hand");
	}

	pNode = pInfo->AddNode("l_hand", "models/gibs/Meanie_l_hand.abc", "models/gibs/Meanie_gibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "l_forearm";
	}

	pNode = pInfo->AddNode("pin", "models/creatures/pin.abc", "models/creatures/pin.dtx");
	if(pNode)
	{
		pNode->m_pParent = "l_hand";
	}

	pNode = pInfo->AddNode("r_uparm", "models/gibs/Meanie_r_uparm.abc", "models/gibs/Meanie_gibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "body";
		pNode->AddChild("r_forearm");
		pNode->AddChild("r_hand");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("r_forearm", "models/gibs/Meanie_r_forearm.abc", "models/gibs/Meanie_gibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "r_uparm";
		pNode->AddChild("r_hand");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("r_hand", "models/gibs/Meanie_r_hand.abc", "models/gibs/Meanie_gibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "r_forearm";
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("l_leg", "models/gibs/Meanie_l_leg.abc", "models/gibs/Meanie_gibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "body";
		pNode->AddChild("l_foot");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("l_foot", "models/gibs/Meanie_l_foot.abc", "models/gibs/Meanie_gibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "l_leg";
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("r_leg", "models/gibs/Meanie_r_leg.abc", "models/gibs/Meanie_gibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "body";
		pNode->AddChild("r_foot");
		pNode->m_bWhenAlive = true;
	}

	pNode = pInfo->AddNode("r_foot", "models/gibs/Meanie_r_foot.abc", "models/gibs/Meanie_gibs.dtx");
	if(pNode)
	{
		pNode->m_pParent = "r_leg";
		pNode->m_bWhenAlive = true;
	}

	g_ModelMgr.EndRegisterModel();
	return pInfo;
}


// ----------------------------------------------------------------------- //
//	The files of the players
// ----------------------------------------------------------------------- //

// Gives the name of the skin with its extension. In a multiplayer game the file ends with "_m".
#define MAKE_SKINNAME(buf, pSkin) \
	if(g_pServerShell->IsMultiplayer()) \
	{ \
		if(pSkin[strlen(pSkin) - 4] != '.') \
			_snprintf(buf, sizeof(buf) - 1, "%s_m.dtx", pSkin); \
		else \
			_snprintf(buf, sizeof(buf) - 1, "%s", pSkin); \
	} \
	else \
	{ \
		if(pSkin[strlen(pSkin) - 4] != '.') \
			_snprintf(buf, sizeof(buf) - 1, "%s.dtx", pSkin); \
		else \
			_snprintf(buf, sizeof(buf) - 1, "%s", pSkin); \
	}

// 0x100ea2a0
static void CacheParts(PlayerPart *pPart, int nCharacter)
{
	char buf[256];

	for(int i=0; pPart[i].m_nNode != PART_END; i++)
	{
		g_CacheList.Add(FT_MODEL, pPart[i].m_Models[nCharacter]);
		char *pSkin = pPart[i].m_Skins[nCharacter];
		MAKE_SKINNAME(buf, pSkin)
		g_CacheList.Add(FT_TEXTURE, buf);
	}
}


// 0x100ea380
static void CacheAttachments(PlayerAttachment *pAttachment)
{
	char buf[256];

	for(int i=0; pAttachment[i].m_nNode != PART_END; i++)
	{
		g_CacheList.Add(FT_MODEL, pAttachment[i].m_pModel);
		char *pSkin = pAttachment[i].m_pSkin;
		MAKE_SKINNAME(buf, pSkin)
		g_CacheList.Add(FT_TEXTURE, buf);
	}
}


// 0x100ea460
static void CachePlayerParts(int nCharacter)
{
	for(int i=0; s_PlayerParts[i]; i++)
		CacheParts(s_PlayerParts[i], nCharacter);

	if(nCharacter == 0)
		CacheAttachments(s_StarbearerAttachments);
	else if(nCharacter == 1)
		CacheAttachments(s_BeastKingAttachments);
	else if(nCharacter == 2)
		CacheAttachments(s_CelestialAttachments);
	else if(nCharacter == 3)
		CacheAttachments(s_DemonAttachments);
}


// 0x100ea4e0
static void CacheWeapon(PlayerWeaponModel *pWeapon)
{
	for(int i=0; pWeapon[i].m_nNode != PART_END; i++)
	{
		if(pWeapon[i].m_pModel)
			g_CacheList.Add(FT_MODEL, pWeapon[i].m_pModel);
		if(pWeapon[i].m_pSkin)
			g_CacheList.Add(FT_TEXTURE, pWeapon[i].m_pSkin);
	}
}


// 0x100ea530
static void CachePlayerWeapons(int nCharacter)
{
	if(nCharacter == 0)
	{
		CacheWeapon(s_ThornBladeModels);
		CacheWeapon(s_EndModels);
	}
	else if(nCharacter == 1)
	{
		CacheWeapon(s_BeastClawsModels);
		CacheWeapon(s_SpiritLanceModels);
	}
	else if(nCharacter == 2)
	{
		CacheWeapon(s_TwisterModels);
		CacheWeapon(s_GalaxionModels);
	}

	CacheWeapon(s_NoneModels);
	CacheWeapon(s_ScourgeModels);
	CacheWeapon(s_MagmaCannonModels);
	CacheWeapon(s_ZeroCannonModels);
	CacheWeapon(s_WindBladeModels);
}
