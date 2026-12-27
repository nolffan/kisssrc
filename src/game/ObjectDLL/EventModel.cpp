// EventModel.cpp -- the events of a CModel.
//
// object.lto 0x100b98e0 to 0x100ba440. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicEvent.h"
#include "Model.h"
#include "Print.h"


class CCinematicEventModelAnimLoop : public CCinematicEvent
{
	public:

						CCinematicEventModelAnimLoop()	{}
						CCinematicEventModelAnimLoop(char *pName, char *pAnim);
						~CCinematicEventModelAnimLoop();	// 0x100b9aa0

		virtual char*	GetName()	{return "CCinematicEventModelAnimLoop";}	// 0x100b9a10
		virtual void	Start();				// 0x100b9ab0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100b9ee0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b9b90

		FixedString<32>		m_Name;		// +0x108
		FixedString<32>		m_Anim;		// +0x128
};

DECLARE_EVENT(CCinematicEventModelAnimLoop)
REGISTER_COMMAND(CCinematicEventModelAnimLoop, "model_anim_loop")
REGISTER_EVENT(CCinematicEventModelAnimLoop)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventModelAnimLoop::CCinematicEventModelAnimLoop   [0x100b9a20]
// ----------------------------------------------------------------------- //
CCinematicEventModelAnimLoop::CCinematicEventModelAnimLoop(char *pName, char *pAnim)
{
	m_Name.Set(pName);
	m_Anim.Set(pAnim);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventModelAnimLoop::~CCinematicEventModelAnimLoop   [0x100b9aa0]
// ----------------------------------------------------------------------- //
CCinematicEventModelAnimLoop::~CCinematicEventModelAnimLoop()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventModelAnimLoop::Start   [0x100b9ab0]
// ----------------------------------------------------------------------- //
void CCinematicEventModelAnimLoop::Start()
{
	CModel *pModel = CModel::Find(m_Name);
	if(!pModel)
	{
		PrintAll("%s Cant find model with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	if(!pModel->LoopAnim(m_Anim))
		PrintAll("%s Error setting animation \"%s\"", m_Context.m_Text, m_Anim.m_Text);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventModelAnimLoop   [0x100b9b10]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventModelAnimLoop(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 2)
	{
		PrintAll("%s Too many arguments to command \"CCinematicEventModelAnimLoop\"", pContext);
		return 0;
	}

	return new CCinematicEventModelAnimLoop(ppArgs[0], ppArgs[1]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventModelAnimLoop::Save   [0x100b9ee0]
// ----------------------------------------------------------------------- //
void CCinematicEventModelAnimLoop::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageString(hWrite, m_Anim);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventModelAnimLoop::Load   [0x100b9b90]
// ----------------------------------------------------------------------- //
void CCinematicEventModelAnimLoop::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_Anim.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventModelAnim : public CCinematicEvent
{
	public:

						CCinematicEventModelAnim()	{}
						CCinematicEventModelAnim(char *pName, char *pAnim);
						~CCinematicEventModelAnim();	// 0x100b9de0

		virtual char*	GetName()	{return "CCinematicEventModelAnim";}	// 0x100b9d50
		virtual void	Start();				// 0x100b9df0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100b9ee0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b9b90

		FixedString<32>		m_Name;		// +0x108
		FixedString<32>		m_Anim;		// +0x128
};

DECLARE_EVENT(CCinematicEventModelAnim)
REGISTER_COMMAND(CCinematicEventModelAnim, "model_anim")
REGISTER_EVENT(CCinematicEventModelAnim)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventModelAnim::CCinematicEventModelAnim   [0x100b9d60]
// ----------------------------------------------------------------------- //
CCinematicEventModelAnim::CCinematicEventModelAnim(char *pName, char *pAnim)
{
	m_Name.Set(pName);
	m_Anim.Set(pAnim);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventModelAnim::~CCinematicEventModelAnim   [0x100b9de0]
// ----------------------------------------------------------------------- //
CCinematicEventModelAnim::~CCinematicEventModelAnim()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventModelAnim::Start   [0x100b9df0]
// ----------------------------------------------------------------------- //
void CCinematicEventModelAnim::Start()
{
	CModel *pModel = CModel::Find(m_Name);
	if(!pModel)
	{
		PrintAll("%s Cant find model with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	if(!pModel->PlayAnim(m_Anim))
		PrintAll("%s Error setting animation \"%s\"", m_Context.m_Text, m_Anim.m_Text);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventModelAnim   [0x100b9e60]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventModelAnim(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 2)
	{
		PrintAll("%s Too many arguments to command \"CCinematicEventModelAnim\"", pContext);
		return 0;
	}

	return new CCinematicEventModelAnim(ppArgs[0], ppArgs[1]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventModelAnim::Save   [0x100b9ee0]
// ----------------------------------------------------------------------- //
void CCinematicEventModelAnim::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageString(hWrite, m_Anim);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventModelAnim::Load   [0x100b9b90]
// ----------------------------------------------------------------------- //
void CCinematicEventModelAnim::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_Anim.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventModelAppear : public CCinematicEvent
{
	public:

						CCinematicEventModelAppear()	{}
						CCinematicEventModelAppear(char *pName);
						~CCinematicEventModelAppear();	// 0x100ba0b0

		virtual char*	GetName()	{return "CCinematicEventModelAppear";}	// 0x100ba050
		virtual void	Start();				// 0x100ba0c0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100ba180

		FixedString<32>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventModelAppear)
REGISTER_COMMAND(CCinematicEventModelAppear, "model_appear")
REGISTER_EVENT(CCinematicEventModelAppear)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventModelAppear::CCinematicEventModelAppear   [0x100ba060]
// ----------------------------------------------------------------------- //
CCinematicEventModelAppear::CCinematicEventModelAppear(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventModelAppear::~CCinematicEventModelAppear   [0x100ba0b0]
// ----------------------------------------------------------------------- //
CCinematicEventModelAppear::~CCinematicEventModelAppear()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventModelAppear::Start   [0x100ba0c0]
// ----------------------------------------------------------------------- //
void CCinematicEventModelAppear::Start()
{
	CModel *pModel = CModel::Find(m_Name);
	if(!pModel)
	{
		PrintAll("%s Cant find model with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pModel->Show();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventModelAppear   [0x100ba100]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventModelAppear(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Too many arguments to command \"CCinematicEventModelAppear\"", pContext);
		return 0;
	}

	return new CCinematicEventModelAppear(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventModelAppear::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventModelAppear::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventModelAppear::Load   [0x100ba180]
// ----------------------------------------------------------------------- //
void CCinematicEventModelAppear::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventModelDisappear : public CCinematicEvent
{
	public:

						CCinematicEventModelDisappear()	{}
						CCinematicEventModelDisappear(char *pName);
						~CCinematicEventModelDisappear();	// 0x100ba360

		virtual char*	GetName()	{return "CCinematicEventModelDisappear";}	// 0x100ba300
		virtual void	Start();				// 0x100ba370
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100ba180

		FixedString<32>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventModelDisappear)
REGISTER_COMMAND(CCinematicEventModelDisappear, "model_disappear")
REGISTER_EVENT(CCinematicEventModelDisappear)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventModelDisappear::CCinematicEventModelDisappear   [0x100ba310]
// ----------------------------------------------------------------------- //
CCinematicEventModelDisappear::CCinematicEventModelDisappear(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventModelDisappear::~CCinematicEventModelDisappear   [0x100ba360]
// ----------------------------------------------------------------------- //
CCinematicEventModelDisappear::~CCinematicEventModelDisappear()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventModelDisappear::Start   [0x100ba370]
// ----------------------------------------------------------------------- //
void CCinematicEventModelDisappear::Start()
{
	CModel *pModel = CModel::Find(m_Name);
	if(!pModel)
	{
		PrintAll("%s Cant find model with name \"%s\"", m_Context.m_Text, m_Name.m_Text);
		return;
	}
	pModel->Hide();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventModelDisappear   [0x100ba3b0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventModelDisappear(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 1)
	{
		PrintAll("%s Too many arguments to command \"CCinematicEventModelDisappear\"", pContext);
		return 0;
	}

	return new CCinematicEventModelDisappear(ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventModelDisappear::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventModelDisappear::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventModelDisappear::Load   [0x100ba180]
// ----------------------------------------------------------------------- //
void CCinematicEventModelDisappear::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}
