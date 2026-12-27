// EventWater.cpp -- the events of the water meshes.
//
// object.lto 0x100bfc90 to 0x100c0820. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "CinematicEvent.h"
#include "Print.h"
#include "SaveLoad.h"
#include "TextUtil.h"
#include "WaterMesh.h"


class CCinematicEventWaterOn : public CCinematicEvent
{
	public:

						CCinematicEventWaterOn()	{}
						CCinematicEventWaterOn(char *pName);
						~CCinematicEventWaterOn();	// 0x100bfe10

		virtual char*	GetName()	{return "CCinematicEventWaterOn";}	// 0x100bfdb0
		virtual void	Start();				// 0x100bfe20
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100bfed0

		FixedString<16>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventWaterOn)
REGISTER_COMMAND(CCinematicEventWaterOn, "water_on")
REGISTER_EVENT(CCinematicEventWaterOn)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterOn::CCinematicEventWaterOn   [0x100bfdc0]
// ----------------------------------------------------------------------- //
CCinematicEventWaterOn::CCinematicEventWaterOn(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterOn::~CCinematicEventWaterOn   [0x100bfe10]
// ----------------------------------------------------------------------- //
CCinematicEventWaterOn::~CCinematicEventWaterOn()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterOn::Start   [0x100bfe20]
// ----------------------------------------------------------------------- //
void CCinematicEventWaterOn::Start()
{
	g_WaterMeshes.Show(m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventWaterOn   [0x100bfe40]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventWaterOn(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs > 1)
	{
		PrintAll("%s Wrong number of arguments to command \"water_on\"", pContext);
		return 0;
	}

	return new CCinematicEventWaterOn(nArgs == 0 ? "" : ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterOn::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventWaterOn::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterOn::Load   [0x100bfed0]
// ----------------------------------------------------------------------- //
void CCinematicEventWaterOn::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventWaterOff : public CCinematicEvent
{
	public:

						CCinematicEventWaterOff()	{}
						CCinematicEventWaterOff(char *pName);
						~CCinematicEventWaterOff();	// 0x100c00b0

		virtual char*	GetName()	{return "CCinematicEventWaterOff";}	// 0x100c0050
		virtual void	Start();				// 0x100c00c0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100bd5b0
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100bfed0

		FixedString<16>		m_Name;		// +0x108
};

DECLARE_EVENT(CCinematicEventWaterOff)
REGISTER_COMMAND(CCinematicEventWaterOff, "water_off")
REGISTER_EVENT(CCinematicEventWaterOff)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterOff::CCinematicEventWaterOff   [0x100c0060]
// ----------------------------------------------------------------------- //
CCinematicEventWaterOff::CCinematicEventWaterOff(char *pName)
{
	m_Name.Set(pName);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterOff::~CCinematicEventWaterOff   [0x100c00b0]
// ----------------------------------------------------------------------- //
CCinematicEventWaterOff::~CCinematicEventWaterOff()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterOff::Start   [0x100c00c0]
// ----------------------------------------------------------------------- //
void CCinematicEventWaterOff::Start()
{
	g_WaterMeshes.Hide(m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventWaterOff   [0x100c00e0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventWaterOff(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs > 1)
	{
		PrintAll("%s Wrong number of arguments to command \"water_off\"", pContext);
		return 0;
	}

	return new CCinematicEventWaterOff(nArgs == 0 ? "" : ppArgs[0]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterOff::Save   [0x100bd5b0]
// ----------------------------------------------------------------------- //
void CCinematicEventWaterOff::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterOff::Load   [0x100bfed0]
// ----------------------------------------------------------------------- //
void CCinematicEventWaterOff::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
}


class CCinematicEventWaterFrame : public CCinematicEvent
{
	public:

						CCinematicEventWaterFrame()	{}
						CCinematicEventWaterFrame(char *pName, int nFrame, float fTime);
						~CCinematicEventWaterFrame();	// 0x100c0310

		virtual char*	GetName()	{return "CCinematicEventWaterFrame";}	// 0x100c02a0
		virtual void	Start();				// 0x100c0320
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100c0410
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100c0460

		FixedString<16>		m_Name;		// +0x108
		int		m_nFrame;		// +0x118
		float		m_fFrameTime;		// +0x11c
};

DECLARE_EVENT(CCinematicEventWaterFrame)
REGISTER_COMMAND(CCinematicEventWaterFrame, "water_frame")
REGISTER_EVENT(CCinematicEventWaterFrame)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterFrame::CCinematicEventWaterFrame   [0x100c02b0]
// ----------------------------------------------------------------------- //
CCinematicEventWaterFrame::CCinematicEventWaterFrame(char *pName, int nFrame, float fTime)
{
	m_Name.Set(pName);
	m_nFrame = nFrame;
	m_fFrameTime = fTime;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterFrame::~CCinematicEventWaterFrame   [0x100c0310]
// ----------------------------------------------------------------------- //
CCinematicEventWaterFrame::~CCinematicEventWaterFrame()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterFrame::Start   [0x100c0320]
// ----------------------------------------------------------------------- //
void CCinematicEventWaterFrame::Start()
{
	g_WaterMeshes.SetKeyframe(m_Name, m_nFrame, m_fFrameTime);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventWaterFrame   [0x100c0340]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventWaterFrame(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 3)
	{
		PrintAll("%s Wrong number of arguments to command \"water_frame\"", pContext);
		return 0;
	}

	char *pName = ppArgs[0];
	int nFrame;
	if(!ParseInt(ppArgs[1], &nFrame))
	{
		PrintAll("%s Invalid frame number specified in command \"water_frame\"", pContext);
		return 0;
	}
	float fTime;
	if(!ParseUnsignedFloat(ppArgs[2], &fTime))
	{
		PrintAll("%s Invalid time specified in command \"water_frame\"", pContext);
		return 0;
	}

	return new CCinematicEventWaterFrame(pName, nFrame, fTime);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterFrame::Save   [0x100c0410]
// ----------------------------------------------------------------------- //
void CCinematicEventWaterFrame::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nFrame);
	SaveFloat(hWrite, m_fFrameTime);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterFrame::Load   [0x100c0460]
// ----------------------------------------------------------------------- //
void CCinematicEventWaterFrame::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_nFrame = g_pServerDE->ReadFromMessageDWord(hRead);
	m_fFrameTime = g_pServerDE->ReadFromMessageFloat(hRead);
}


class CCinematicEventWaterTexture : public CCinematicEvent
{
	public:

						CCinematicEventWaterTexture()	{}
						CCinematicEventWaterTexture(char *pName, char *pTexture);
						~CCinematicEventWaterTexture();	// 0x100c06a0

		virtual char*	GetName()	{return "CCinematicEventWaterTexture";}	// 0x100c0610
		virtual void	Start();				// 0x100c06b0
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100c0750
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100c0790

		FixedString<16>		m_Name;		// +0x108
		FixedString<256>		m_Texture;		// +0x118
};

DECLARE_EVENT(CCinematicEventWaterTexture)
REGISTER_COMMAND(CCinematicEventWaterTexture, "water_texture")
REGISTER_EVENT(CCinematicEventWaterTexture)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterTexture::CCinematicEventWaterTexture   [0x100c0620]
// ----------------------------------------------------------------------- //
CCinematicEventWaterTexture::CCinematicEventWaterTexture(char *pName, char *pTexture)
{
	m_Name.Set(pName);
	m_Texture.Set(pTexture);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterTexture::~CCinematicEventWaterTexture   [0x100c06a0]
// ----------------------------------------------------------------------- //
CCinematicEventWaterTexture::~CCinematicEventWaterTexture()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterTexture::Start   [0x100c06b0]
// ----------------------------------------------------------------------- //
void CCinematicEventWaterTexture::Start()
{
	g_WaterMeshes.SetText(m_Name, m_Texture);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventWaterTexture   [0x100c06d0]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventWaterTexture(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 2)
	{
		PrintAll("%s Wrong number of arguments to command \"water_texture\"", pContext);
		return 0;
	}

	return new CCinematicEventWaterTexture(ppArgs[0], ppArgs[1]);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterTexture::Save   [0x100c0750]
// ----------------------------------------------------------------------- //
void CCinematicEventWaterTexture::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageString(hWrite, m_Texture);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventWaterTexture::Load   [0x100c0790]
// ----------------------------------------------------------------------- //
void CCinematicEventWaterTexture::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_Texture.Set(g_pServerDE->ReadFromMessageString(hRead));
}
