// EventTrigger.cpp -- the events of doors, volumes, particle systems, spawners and sparks.
//
// object.lto 0x100bdf90 to 0x100bf390. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include <stdlib.h>
#include "BaseSpawner.h"
#include "CharMgr.h"
#include "CinematicEvent.h"
#include "DoorRotating2WayVertical.h"
#include "DoorRotatingStayOpen.h"
#include "DoorSliding.h"
#include "ParticleSystem.h"
#include "Print.h"
#include "SaveLoad.h"
#include "Spark.h"
#include "Volume.h"


enum VolumeAction
{
	VOLUMEACTION_OPEN,
	VOLUMEACTION_CLOSE,
	VOLUMEACTION_OPEN_TIME,
	VOLUMEACTION_CLOSE_TIME,
	VOLUMEACTION_FORCE_OPEN,
	VOLUMEACTION_FORCE_CLOSED
};

class CCinematicEventTriggerDoor : public CCinematicEvent
{
	public:

						CCinematicEventTriggerDoor()	{}
						CCinematicEventTriggerDoor(char *pName, bool bOpen);
						~CCinematicEventTriggerDoor();	// 0x100be630

		virtual char*	GetName()	{return "CCinematicEventTriggerDoor";}	// 0x100be0b0
		virtual void	Start();				// 0x100be640
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100beb10
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100be7f0

		FixedString<256>		m_Name;		// +0x108
		bool		m_bOpen;		// +0x208
};

DECLARE_EVENT(CCinematicEventTriggerDoor)
REGISTER_COMMAND(CCinematicEventTriggerDoor, "trigger_sliding_door")
REGISTER_EVENT(CCinematicEventTriggerDoor)
static ScriptCommand s_CommandCCinematicEventTriggerDoor2("trigger_door", ParseCCinematicEventTriggerDoor);


class CCinematicEventTriggerVolume : public CCinematicEvent
{
	public:

						CCinematicEventTriggerVolume()	{}
						CCinematicEventTriggerVolume(char *pName, int nAction, float fTime);
						~CCinematicEventTriggerVolume();	// 0x100beba0

		virtual char*	GetName()	{return "CCinematicEventTriggerVolume";}	// 0x100be230
		virtual void	Start();				// 0x100bebb0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100beda0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100bedf0

		char		m_Name[127];		// +0x108
		int		m_nAction;		// +0x188: a VolumeAction
		float		m_fActionTime;		// +0x18c
};

DECLARE_EVENT(CCinematicEventTriggerVolume)
REGISTER_COMMAND(CCinematicEventTriggerVolume, "trigger_volume")
REGISTER_EVENT(CCinematicEventTriggerVolume)


class CCinematicEventTriggerParticleSys : public CCinematicEvent
{
	public:

						CCinematicEventTriggerParticleSys()	{}
						CCinematicEventTriggerParticleSys(char *pName, int nAction, float fTime=0.0f);
						~CCinematicEventTriggerParticleSys();	// 0x100beeb0

		virtual char*	GetName()	{return "CCinematicEventTriggerParticleSys";}	// 0x100be360
		virtual void	Start();				// 0x100beec0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bf130
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100bf320

		char		m_Name[127];		// +0x108
		int		m_nAction;		// +0x188: 0: on, 1: off
};

DECLARE_EVENT(CCinematicEventTriggerParticleSys)
REGISTER_COMMAND(CCinematicEventTriggerParticleSys, "trigger_particlesys")
REGISTER_EVENT(CCinematicEventTriggerParticleSys)


class CCinematicEventTriggerSpawner : public CCinematicEvent
{
	public:

						CCinematicEventTriggerSpawner()	{}
						CCinematicEventTriggerSpawner(char *pName, int nAction, float fTime=0.0f);
						~CCinematicEventTriggerSpawner();	// 0x100bf010

		virtual char*	GetName()	{return "CCinematicEventTriggerSpawner";}	// 0x100be490
		virtual void	Start();				// 0x100bf020
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bf130
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100bf320

		char		m_Name[127];		// +0x108
		int		m_nAction;		// +0x188: 0: on, 1: off
};

DECLARE_EVENT(CCinematicEventTriggerSpawner)
REGISTER_COMMAND(CCinematicEventTriggerSpawner, "trigger_spawner")
REGISTER_EVENT(CCinematicEventTriggerSpawner)


class CCinematicEventTriggerSpark : public CCinematicEvent
{
	public:

						CCinematicEventTriggerSpark()	{}
						CCinematicEventTriggerSpark(char *pName, int nAction, float fTime=0.0f);
						~CCinematicEventTriggerSpark();	// 0x100bf1b0

		virtual char*	GetName()	{return "CCinematicEventTriggerSpark";}	// 0x100be5c0
		virtual void	Start();				// 0x100bf1c0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bf130
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100bf320

		char		m_Name[127];		// +0x108
		int		m_nAction;		// +0x188: 0: on, 1: off
};

DECLARE_EVENT(CCinematicEventTriggerSpark)
REGISTER_COMMAND(CCinematicEventTriggerSpark, "trigger_spark")
REGISTER_EVENT(CCinematicEventTriggerSpark)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerDoor::CCinematicEventTriggerDoor   [0x100be5d0]
// ----------------------------------------------------------------------- //
CCinematicEventTriggerDoor::CCinematicEventTriggerDoor(char *pName, bool bOpen)
{
	m_Name.Set(pName);
	m_bOpen = bOpen;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerDoor::~CCinematicEventTriggerDoor   [0x100be630]
// ----------------------------------------------------------------------- //
CCinematicEventTriggerDoor::~CCinematicEventTriggerDoor()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerDoor::Start   [0x100be640]
// ----------------------------------------------------------------------- //
void CCinematicEventTriggerDoor::Start()
{
	CDoorSliding *pSliding = CDoorSliding::Find(m_Name);
	if(pSliding)
	{
		if(m_bOpen == true)
			pSliding->Open();
		else
			pSliding->Close();
		return;
	}

	CDoorRotatingStayOpen *pStayOpen = CDoorRotatingStayOpen::Find(m_Name);
	if(pStayOpen)
	{
		if(m_bOpen == true)
			pStayOpen->Open();
		else
			pStayOpen->Close();
		return;
	}

	CDoorRotating2WayVertical *pRotating = CDoorRotating2WayVertical::Find(m_Name);
	if(pRotating)
	{
		DVector vPlayer;
		GetPlayerPos(&vPlayer);
		if(m_bOpen == true)
			pRotating->OpenFrom(&vPlayer);
		else
			pRotating->Close();
		return;
	}

	PrintAll("%s Could not door with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventTriggerDoor   [0x100be720]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventTriggerDoor(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 2)
	{
		PrintAll("%s Wrong number of arguments to command \"trigger_door\"", pContext);
		return 0;
	}

	bool bOpen;
	if(stricmp(ppArgs[1], "open") == 0)
		bOpen = true;
	else if(stricmp(ppArgs[1], "close") == 0)
		bOpen = false;
	else
	{
		PrintAll("%s Invalid parameter to command \"trigger_door\", use \"open\" or \"close\"", pContext);
		return 0;
	}

	return new CCinematicEventTriggerDoor(ppArgs[0], bOpen);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerDoor::Save   [0x100beb10]
// ----------------------------------------------------------------------- //
void CCinematicEventTriggerDoor::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOpen);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerDoor::Load   [0x100be7f0]
// ----------------------------------------------------------------------- //
void CCinematicEventTriggerDoor::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_bOpen = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
}


class CCinematicEventTeleportDoor : public CCinematicEvent
{
	public:

						CCinematicEventTeleportDoor()	{}
						CCinematicEventTeleportDoor(char *pName, bool bOpen);
						~CCinematicEventTeleportDoor();	// 0x100bea00

		virtual char*	GetName()	{return "CCinematicEventTeleportDoor";}	// 0x100be990
		virtual void	Start();				// 0x100bea10
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100beb10
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100be7f0

		FixedString<256>		m_Name;		// +0x108
		bool		m_bOpen;		// +0x208
};

DECLARE_EVENT(CCinematicEventTeleportDoor)
REGISTER_COMMAND(CCinematicEventTeleportDoor, "teleport_door")
REGISTER_EVENT(CCinematicEventTeleportDoor)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTeleportDoor::CCinematicEventTeleportDoor   [0x100be9a0]
// ----------------------------------------------------------------------- //
CCinematicEventTeleportDoor::CCinematicEventTeleportDoor(char *pName, bool bOpen)
{
	m_Name.Set(pName);
	m_bOpen = bOpen;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTeleportDoor::~CCinematicEventTeleportDoor   [0x100bea00]
// ----------------------------------------------------------------------- //
CCinematicEventTeleportDoor::~CCinematicEventTeleportDoor()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTeleportDoor::Start   [0x100bea10]
// ----------------------------------------------------------------------- //
void CCinematicEventTeleportDoor::Start()
{
	CDoorSliding *pDoor = CDoorSliding::Find(m_Name);
	if(pDoor)
	{
		if(m_bOpen == true)
			pDoor->ForceOpen();
		else
			pDoor->ForceClosed();
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventTeleportDoor   [0x100bea40]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventTeleportDoor(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 2)
	{
		PrintAll("%s Wrong number of arguments to command \"teleport_door\"", pContext);
		return 0;
	}

	bool bOpen;
	if(stricmp(ppArgs[1], "open") == 0)
		bOpen = true;
	else if(stricmp(ppArgs[1], "close") == 0)
		bOpen = false;
	else
	{
		PrintAll("%s Invalid parameter to command \"teleport_door\", use \"open\" or \"close\"", pContext);
		return 0;
	}

	return new CCinematicEventTeleportDoor(ppArgs[0], bOpen);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTeleportDoor::Save   [0x100beb10]
// ----------------------------------------------------------------------- //
void CCinematicEventTeleportDoor::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageByte(hWrite, m_bOpen);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTeleportDoor::Load   [0x100be7f0]
// ----------------------------------------------------------------------- //
void CCinematicEventTeleportDoor::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_bOpen = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerVolume::CCinematicEventTriggerVolume   [0x100beb50]
// ----------------------------------------------------------------------- //
CCinematicEventTriggerVolume::CCinematicEventTriggerVolume(char *pName, int nAction, float fTime)
{
	strncpy(m_Name, pName, sizeof(m_Name)-1);
	m_Name[sizeof(m_Name)-1] = 0;
	m_nAction = nAction;
	m_fActionTime = fTime;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerVolume::~CCinematicEventTriggerVolume   [0x100beba0]
// ----------------------------------------------------------------------- //
CCinematicEventTriggerVolume::~CCinematicEventTriggerVolume()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerVolume::Start   [0x100bebb0]
// ----------------------------------------------------------------------- //
void CCinematicEventTriggerVolume::Start()
{
	CVolume *pVolume = CVolume::Find(m_Name);
	if(pVolume)
	{
		switch(m_nAction)
		{
			case VOLUMEACTION_OPEN:			pVolume->Open(); break;
			case VOLUMEACTION_CLOSE:		pVolume->Close(); break;
			case VOLUMEACTION_OPEN_TIME:	pVolume->SetOpenTime(m_fActionTime); break;
			case VOLUMEACTION_CLOSE_TIME:	pVolume->SetCloseTime(m_fActionTime); break;
			case VOLUMEACTION_FORCE_OPEN:	pVolume->ForceOpen(); break;
			case VOLUMEACTION_FORCE_CLOSED:	pVolume->ForceClosed(); break;
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventTriggerVolume   [0x100bec30]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventTriggerVolume(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 2 && nArgs != 3)
	{
		PrintAll("%s Wrong number of arguments to command \"trigger_volume\"", pContext);
		return 0;
	}

	int nAction;
	float fTime = 0.0f;
	if(stricmp(ppArgs[1], "open") == 0)
		nAction = VOLUMEACTION_OPEN;
	else if(stricmp(ppArgs[1], "close") == 0)
		nAction = VOLUMEACTION_CLOSE;
	else if(stricmp(ppArgs[1], "open_time") == 0)
	{
		nAction = VOLUMEACTION_OPEN_TIME;
		fTime = (float)atof(ppArgs[2]);
	}
	else if(stricmp(ppArgs[1], "close_time") == 0)
	{
		nAction = VOLUMEACTION_CLOSE_TIME;
		fTime = (float)atof(ppArgs[2]);
	}
	else if(stricmp(ppArgs[1], "teleport_open") == 0)
		nAction = VOLUMEACTION_FORCE_OPEN;
	else if(stricmp(ppArgs[1], "teleport_closed") == 0)
		nAction = VOLUMEACTION_FORCE_CLOSED;
	else
	{
		PrintAll("%s Invalid parameter to command \"trigger_volume\", use \"open\" or \"close\"", pContext);
		return 0;
	}

	return new CCinematicEventTriggerVolume(ppArgs[0], nAction, fTime);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerVolume::Save   [0x100beda0]
// ----------------------------------------------------------------------- //
void CCinematicEventTriggerVolume::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageByte(hWrite, m_nAction);
	SaveFloat(hWrite, m_fActionTime);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerVolume::Load   [0x100bedf0]
// ----------------------------------------------------------------------- //
void CCinematicEventTriggerVolume::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	strcpy(m_Name, g_pServerDE->ReadFromMessageString(hRead));
	m_nAction = g_pServerDE->ReadFromMessageByte(hRead);
	m_fActionTime = g_pServerDE->ReadFromMessageFloat(hRead);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerParticleSys::CCinematicEventTriggerParticleSys   [0x100bee70]
// ----------------------------------------------------------------------- //
CCinematicEventTriggerParticleSys::CCinematicEventTriggerParticleSys(char *pName, int nAction, float fTime)
{
	strncpy(m_Name, pName, sizeof(m_Name)-1);
	m_Name[sizeof(m_Name)-1] = 0;
	m_nAction = nAction;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerParticleSys::~CCinematicEventTriggerParticleSys   [0x100beeb0]
// ----------------------------------------------------------------------- //
CCinematicEventTriggerParticleSys::~CCinematicEventTriggerParticleSys()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerParticleSys::Start   [0x100beec0]
// ----------------------------------------------------------------------- //
void CCinematicEventTriggerParticleSys::Start()
{
	CParticleSystem *pObject = CParticleSystem::Find(m_Name);
	if(pObject)
	{
		switch(m_nAction)
		{
			case 0:
				pObject->Start();
				break;

			case 1:
				pObject->Stop();
				break;
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventTriggerParticleSys   [0x100bef00]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventTriggerParticleSys(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 2 && nArgs != 3)
	{
		PrintAll("%s Wrong number of arguments to command \"trigger_particlesys\"", pContext);
		return 0;
	}

	int nAction;
	if(stricmp(ppArgs[1], "on") == 0)
		nAction = 0;
	else if(stricmp(ppArgs[1], "off") == 0)
		nAction = 1;
	else
	{
		PrintAll("%s Invalid parameter to command \"trigger_ParticleSys\", use \"on\" or \"off\"", pContext);
		return 0;
	}

	return new CCinematicEventTriggerParticleSys(ppArgs[0], nAction);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerParticleSys::Save   [0x100bf130]
// ----------------------------------------------------------------------- //
void CCinematicEventTriggerParticleSys::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageByte(hWrite, m_nAction);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerParticleSys::Load   [0x100bf320]
// ----------------------------------------------------------------------- //
void CCinematicEventTriggerParticleSys::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	strcpy(m_Name, g_pServerDE->ReadFromMessageString(hRead));
	m_nAction = g_pServerDE->ReadFromMessageByte(hRead);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerSpawner::CCinematicEventTriggerSpawner   [0x100befd0]
// ----------------------------------------------------------------------- //
CCinematicEventTriggerSpawner::CCinematicEventTriggerSpawner(char *pName, int nAction, float fTime)
{
	strncpy(m_Name, pName, sizeof(m_Name)-1);
	m_Name[sizeof(m_Name)-1] = 0;
	m_nAction = nAction;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerSpawner::~CCinematicEventTriggerSpawner   [0x100bf010]
// ----------------------------------------------------------------------- //
CCinematicEventTriggerSpawner::~CCinematicEventTriggerSpawner()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerSpawner::Start   [0x100bf020]
// ----------------------------------------------------------------------- //
void CCinematicEventTriggerSpawner::Start()
{
	CBaseSpawner *pObject = CBaseSpawner::Find(m_Name);
	if(pObject)
	{
		switch(m_nAction)
		{
			case 0:
				pObject->Activate();
				break;

			case 1:
				pObject->Deactivate();
				break;
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventTriggerSpawner   [0x100bf060]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventTriggerSpawner(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 2 && nArgs != 3)
	{
		PrintAll("%s Wrong number of arguments to command \"trigger_Spawner\"", pContext);
		return 0;
	}

	int nAction;
	if(stricmp(ppArgs[1], "on") == 0)
		nAction = 0;
	else if(stricmp(ppArgs[1], "off") == 0)
		nAction = 1;
	else
	{
		PrintAll("%s Invalid parameter to command \"trigger_Spawner\", use \"on\" or \"off\"", pContext);
		return 0;
	}

	return new CCinematicEventTriggerSpawner(ppArgs[0], nAction);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerSpawner::Save   [0x100bf130]
// ----------------------------------------------------------------------- //
void CCinematicEventTriggerSpawner::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageByte(hWrite, m_nAction);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerSpawner::Load   [0x100bf320]
// ----------------------------------------------------------------------- //
void CCinematicEventTriggerSpawner::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	strcpy(m_Name, g_pServerDE->ReadFromMessageString(hRead));
	m_nAction = g_pServerDE->ReadFromMessageByte(hRead);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerSpark::CCinematicEventTriggerSpark   [0x100bf170]
// ----------------------------------------------------------------------- //
CCinematicEventTriggerSpark::CCinematicEventTriggerSpark(char *pName, int nAction, float fTime)
{
	strncpy(m_Name, pName, sizeof(m_Name)-1);
	m_Name[sizeof(m_Name)-1] = 0;
	m_nAction = nAction;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerSpark::~CCinematicEventTriggerSpark   [0x100bf1b0]
// ----------------------------------------------------------------------- //
CCinematicEventTriggerSpark::~CCinematicEventTriggerSpark()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerSpark::Start   [0x100bf1c0]
// ----------------------------------------------------------------------- //
void CCinematicEventTriggerSpark::Start()
{
	CSpark *pObject = CSpark::Find(m_Name);
	if(pObject)
	{
		switch(m_nAction)
		{
			case 0:
				pObject->Start();
				break;

			case 1:
				pObject->Stop();
				break;
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventTriggerSpark   [0x100bf250]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventTriggerSpark(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 2 && nArgs != 3)
	{
		PrintAll("%s Wrong number of arguments to command \"trigger_Spark\"", pContext);
		return 0;
	}

	int nAction;
	if(stricmp(ppArgs[1], "on") == 0)
		nAction = 0;
	else if(stricmp(ppArgs[1], "off") == 0)
		nAction = 1;
	else
	{
		PrintAll("%s Invalid parameter to command \"trigger_Spark\", use \"on\" or \"off\"", pContext);
		return 0;
	}

	return new CCinematicEventTriggerSpark(ppArgs[0], nAction);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerSpark::Save   [0x100bf130]
// ----------------------------------------------------------------------- //
void CCinematicEventTriggerSpark::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageByte(hWrite, m_nAction);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventTriggerSpark::Load   [0x100bf320]
// ----------------------------------------------------------------------- //
void CCinematicEventTriggerSpark::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	strcpy(m_Name, g_pServerDE->ReadFromMessageString(hRead));
	m_nAction = g_pServerDE->ReadFromMessageByte(hRead);
}
