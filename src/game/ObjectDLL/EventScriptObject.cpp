// EventScriptObject.cpp -- the events of a CScriptObject.
//
// object.lto 0x100bb1e0 to 0x100bc0c0. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicEvent.h"
#include "Print.h"
#include "SaveLoad.h"
#include "Random.h"
#include "ScriptObject.h"
#include "TextUtil.h"


class CCinematicEventScriptObjectPlay : public CCinematicEvent
{
	public:

						CCinematicEventScriptObjectPlay()	{}
						CCinematicEventScriptObjectPlay(char *pName);

		virtual char*	GetName()	{return "CCinematicEventScriptObjectPlay";}	// 0x100bb300
		virtual void	Start();				// 0x100bb3f0
		virtual void	Update(float fTime);	// 0x100bb470
		virtual bool	IsDone();				// 0x100bb4a0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bb610
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100bb690

						CCinematicEventScriptObjectPlay(char *pName, float fMin, float fMax);	// 0x100bb370
						~CCinematicEventScriptObjectPlay();	// 0x100bb3e0

		void			StartObject();			// 0x100bb430

		FixedString<256>		m_Name;		// +0x108
		bool		m_bDelay;		// +0x208
		float		m_fTimeLeft;		// +0x20c
		float		m_fMin;		// +0x210
		float		m_fMax;		// +0x214
};

DECLARE_EVENT(CCinematicEventScriptObjectPlay)
REGISTER_COMMAND(CCinematicEventScriptObjectPlay, "script_object_play")
REGISTER_EVENT(CCinematicEventScriptObjectPlay)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectPlay::CCinematicEventScriptObjectPlay   [0x100bb310]
// ----------------------------------------------------------------------- //
CCinematicEventScriptObjectPlay::CCinematicEventScriptObjectPlay(char *pName)
{
	m_Name.Set(pName);
	m_bDelay = false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectPlay::CCinematicEventScriptObjectPlay   [0x100bb370]
// ----------------------------------------------------------------------- //
CCinematicEventScriptObjectPlay::CCinematicEventScriptObjectPlay(char *pName, float fMin, float fMax)
{
	m_Name.Set(pName);
	m_fMin = fMin;
	m_bDelay = true;
	m_fMax = fMax;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectPlay::~CCinematicEventScriptObjectPlay   [0x100bb3e0]
// ----------------------------------------------------------------------- //
CCinematicEventScriptObjectPlay::~CCinematicEventScriptObjectPlay()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectPlay::Start   [0x100bb3f0]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptObjectPlay::Start()
{
	if(m_bDelay == true)
		m_fTimeLeft = Random(m_fMin, m_fMax);
	else
		StartObject();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectPlay::StartObject   [0x100bb430]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptObjectPlay::StartObject()
{
	CScriptObject *pObject = CScriptObject::Find(m_Name);
	if(!pObject)
	{
		PrintAll("%s Could not find CScriptObject with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pObject->Start();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectPlay::Update   [0x100bb470]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptObjectPlay::Update(float fTime)
{
	m_fTimeLeft -= fTime;
	if(m_fTimeLeft <= 0.0f)
		StartObject();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectPlay::IsDone   [0x100bb4a0]
// ----------------------------------------------------------------------- //
bool CCinematicEventScriptObjectPlay::IsDone()
{
	if(!m_bDelay)
		return true;
	if(m_fTimeLeft <= 0.0f)
		return true;
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventScriptObjectPlay   [0x100bb4d0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventScriptObjectPlay(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs < 1)
		return 0;
	if(nArgs == 1)
		return new CCinematicEventScriptObjectPlay(ppArgs[0]);
	if(nArgs == 3)
	{
		float fMin, fMax;
		if(!ParseUnsignedFloat(ppArgs[1], &fMin))
		{
			PrintAll("%s Invalid delay minimum.", pContext);
			return 0;
		}
		if(!ParseUnsignedFloat(ppArgs[2], &fMax))
		{
			PrintAll("%s Invalid delay maximum.", pContext);
			return 0;
		}
		if(fMin > fMax)
		{
			PrintAll("%s Bad min/max.  Minimum can't be greater than max.", pContext);
			return 0;
		}

		return new CCinematicEventScriptObjectPlay(ppArgs[0], fMin, fMax);
	}

	PrintAll("%s Bad arguments to command \"script_object_play\"", pContext);
	return 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectPlay::Save   [0x100bb610]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptObjectPlay::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageByte(hWrite, m_bDelay);
	SaveFloat(hWrite, m_fTimeLeft);
	SaveFloat(hWrite, m_fMin);
	SaveFloat(hWrite, m_fMax);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectPlay::Load   [0x100bb690]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptObjectPlay::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_bDelay = g_pServerDE->ReadFromMessageByte(hRead) ? true : false;
	m_fTimeLeft = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fMin = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fMax = g_pServerDE->ReadFromMessageFloat(hRead);
}


class CCinematicEventScriptObjectEnable : public CCinematicEvent
{
	public:

						CCinematicEventScriptObjectEnable()	{}
						CCinematicEventScriptObjectEnable(char *pName);
						~CCinematicEventScriptObjectEnable();	// 0x100bb8c0

		virtual char*	GetName()	{return "CCinematicEventScriptObjectEnable";}	// 0x100bb860
		virtual void	Start();				// 0x100bb8d0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventScriptObjectEnable)
REGISTER_COMMAND(CCinematicEventScriptObjectEnable, "script_object_enable")
REGISTER_EVENT(CCinematicEventScriptObjectEnable)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectEnable::CCinematicEventScriptObjectEnable   [0x100bb870]
// ----------------------------------------------------------------------- //
CCinematicEventScriptObjectEnable::CCinematicEventScriptObjectEnable(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectEnable::~CCinematicEventScriptObjectEnable   [0x100bb8c0]
// ----------------------------------------------------------------------- //
CCinematicEventScriptObjectEnable::~CCinematicEventScriptObjectEnable()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectEnable::Start   [0x100bb8d0]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptObjectEnable::Start()
{
	CScriptObject *pObject = CScriptObject::Find(m_Name);
	if(!pObject)
	{
		PrintAll("%s Could not find CScriptObject with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pObject->Enable();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventScriptObjectEnable   [0x100bb910]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventScriptObjectEnable(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs < 1)
		return 0;
	if(nArgs != 1)
		PrintAll("%s Too many arguments to command \"script_object_enable\"", pContext);

	return new CCinematicEventScriptObjectEnable(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectEnable::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptObjectEnable::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectEnable::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptObjectEnable::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventScriptObjectDisable : public CCinematicEvent
{
	public:

						CCinematicEventScriptObjectDisable()	{}
						CCinematicEventScriptObjectDisable(char *pName);
						~CCinematicEventScriptObjectDisable();	// 0x100bbb20

		virtual char*	GetName()	{return "CCinematicEventScriptObjectDisable";}	// 0x100bbac0
		virtual void	Start();				// 0x100bbb30
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventScriptObjectDisable)
REGISTER_COMMAND(CCinematicEventScriptObjectDisable, "script_object_disable")
REGISTER_EVENT(CCinematicEventScriptObjectDisable)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectDisable::CCinematicEventScriptObjectDisable   [0x100bbad0]
// ----------------------------------------------------------------------- //
CCinematicEventScriptObjectDisable::CCinematicEventScriptObjectDisable(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectDisable::~CCinematicEventScriptObjectDisable   [0x100bbb20]
// ----------------------------------------------------------------------- //
CCinematicEventScriptObjectDisable::~CCinematicEventScriptObjectDisable()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectDisable::Start   [0x100bbb30]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptObjectDisable::Start()
{
	CScriptObject *pObject = CScriptObject::Find(m_Name);
	if(!pObject)
	{
		PrintAll("%s Could not find CScriptObject with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pObject->Disable();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventScriptObjectDisable   [0x100bbb70]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventScriptObjectDisable(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs < 1)
		return 0;
	if(nArgs != 1)
		PrintAll("%s Too many arguments to command \"script_object_disable\"", pContext);

	return new CCinematicEventScriptObjectDisable(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectDisable::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptObjectDisable::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectDisable::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptObjectDisable::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventScriptObjectReset : public CCinematicEvent
{
	public:

						CCinematicEventScriptObjectReset()	{}
						CCinematicEventScriptObjectReset(char *pName);
						~CCinematicEventScriptObjectReset();	// 0x100bbd80

		virtual char*	GetName()	{return "CCinematicEventScriptObjectReset";}	// 0x100bbd20
		virtual void	Start();				// 0x100bbd90
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventScriptObjectReset)
REGISTER_COMMAND(CCinematicEventScriptObjectReset, "script_object_reset")
REGISTER_EVENT(CCinematicEventScriptObjectReset)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectReset::CCinematicEventScriptObjectReset   [0x100bbd30]
// ----------------------------------------------------------------------- //
CCinematicEventScriptObjectReset::CCinematicEventScriptObjectReset(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectReset::~CCinematicEventScriptObjectReset   [0x100bbd80]
// ----------------------------------------------------------------------- //
CCinematicEventScriptObjectReset::~CCinematicEventScriptObjectReset()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectReset::Start   [0x100bbd90]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptObjectReset::Start()
{
	CScriptObject *pObject = CScriptObject::Find(m_Name);
	if(!pObject)
	{
		PrintAll("%s Could not find CScriptObject with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pObject->Reset();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventScriptObjectReset   [0x100bbdd0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventScriptObjectReset(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs < 1)
		return 0;
	if(nArgs != 1)
		PrintAll("%s Too many arguments to command \"script_object_reset\"", pContext);

	return new CCinematicEventScriptObjectReset(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectReset::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptObjectReset::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectReset::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptObjectReset::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventScriptObjectAbort : public CCinematicEvent
{
	public:

						CCinematicEventScriptObjectAbort()	{}
						CCinematicEventScriptObjectAbort(char *pName);
						~CCinematicEventScriptObjectAbort();	// 0x100bbfe0

		virtual char*	GetName()	{return "CCinematicEventScriptObjectAbort";}	// 0x100bbf80
		virtual void	Start();				// 0x100bbff0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b8930

		FixedString<256>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventScriptObjectAbort)
REGISTER_COMMAND(CCinematicEventScriptObjectAbort, "script_object_abort")
REGISTER_EVENT(CCinematicEventScriptObjectAbort)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectAbort::CCinematicEventScriptObjectAbort   [0x100bbf90]
// ----------------------------------------------------------------------- //
CCinematicEventScriptObjectAbort::CCinematicEventScriptObjectAbort(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectAbort::~CCinematicEventScriptObjectAbort   [0x100bbfe0]
// ----------------------------------------------------------------------- //
CCinematicEventScriptObjectAbort::~CCinematicEventScriptObjectAbort()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectAbort::Start   [0x100bbff0]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptObjectAbort::Start()
{
	CScriptObject *pObject = CScriptObject::Find(m_Name);
	if(!pObject)
	{
		PrintAll("%s Could not find CScriptObject with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pObject->Stop();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventScriptObjectAbort   [0x100bc030]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventScriptObjectAbort(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs < 1)
		return 0;
	if(nArgs != 1)
		PrintAll("%s Too many arguments to command \"script_object_abort\"", pContext);

	return new CCinematicEventScriptObjectAbort(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectAbort::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptObjectAbort::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventScriptObjectAbort::Load   [0x100b8930]
// ----------------------------------------------------------------------- //
void CCinematicEventScriptObjectAbort::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}
