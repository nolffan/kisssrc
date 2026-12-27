// EventExplosion.cpp -- the event that makes an explosion at a point.
//
// object.lto 0x100b4ec0 to 0x100b54f0. The names of the events and of the commands are in the
// retail binary. The other names are ours.

#include "BossCommon.h"
#include "CinematicEvent.h"
#include "CinematicPoint.h"
#include "Damage.h"
#include "Print.h"
#include "SaveLoad.h"
#include "SphereList.h"
#include "TextUtil.h"
#include "VectorNorm.h"
#include "MsgIds.h"

#define SFX_EXPLOSION		0x36
#define EXPLOSION_RADIUS	150.0f

// The damage at a distance from the point.
// Gives the length of the vector, which becomes a unit vector.
inline float NormalizeDir(DVector *pVec)
{
	float fLen = VEC_MAGSQR(*pVec);
	if(fLen < 0.0001f)
	{
		VEC_SET(*pVec, 0.0f, 0.0f, 1.0f);
		return 0.0f;
	}
	fLen = (float)sqrt(fLen);
	float fScale = 1.0f / fLen;
	pVec->x *= fScale;
	pVec->y *= fScale;
	pVec->z *= fScale;
	return fLen;
}

static Curve	s_Curve;						// 0x10159820

static struct ExplosionCurve
{
	ExplosionCurve()							// 0x100b4e60
	{
		s_Curve.SetLine(0.0f, 1.0f, 45.0f, 1.0f);
		s_Curve.AddPoint(EXPLOSION_RADIUS, 0.0f);
	}
} s_InitCurve;


class CCinematicEventExplosion : public CCinematicEvent
{
	public:

						CCinematicEventExplosion()	{}
						CCinematicEventExplosion(char *pPath, int nPoint, float fDamage);
						~CCinematicEventExplosion();	// 0x100b5050

		virtual char*	GetName()	{return "CCinematicEventExplosion";}	// 0x100b4fe0
		virtual void	Start();				// 0x100b5060
		virtual void	Save(HMESSAGEWRITE hWrite);	// 0x100b5420
		virtual void	Load(HMESSAGEREAD hRead);	// 0x100b5470

		FixedString<32>		m_Path;		// +0x108
		int		m_nPoint;		// +0x128
		float		m_fDamage;		// +0x12c: 0: no damage
};

DECLARE_EVENT(CCinematicEventExplosion)
REGISTER_COMMAND(CCinematicEventExplosion, "explosion")
REGISTER_EVENT(CCinematicEventExplosion)


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventExplosion::CCinematicEventExplosion   [0x100b4ff0]
// ----------------------------------------------------------------------- //
CCinematicEventExplosion::CCinematicEventExplosion(char *pPath, int nPoint, float fDamage)
{
	m_Path.Set(pPath);
	m_nPoint = nPoint;
	m_fDamage = fDamage;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventExplosion::~CCinematicEventExplosion   [0x100b5050]
// ----------------------------------------------------------------------- //
CCinematicEventExplosion::~CCinematicEventExplosion()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventExplosion::Start   [0x100b5060]
// ----------------------------------------------------------------------- //
void CCinematicEventExplosion::Start()
{
	CCinematicPoint *pPoint = FindCinematicPoint(m_Path, m_nPoint);
	if(!pPoint)
	{
		PrintAll("%s Could not find point: (\"%s\", %d)", m_Context.m_Text, m_Path.m_Text, m_nPoint);
		return;
	}

	LMessage *pMsg = CreateMessage();
	if(!pMsg)
		return;

	pMsg->WriteObject(0);
	pMsg->WriteByte(SFX_EXPLOSION);
	DVector vPos = *pPoint->GetPos();
	pMsg->WriteVector(vPos);
	g_pServerDE->SendToClient(*pMsg, MID_SFX, 0, MESSAGE_GUARANTEED);
	pMsg->Release();

	if(m_fDamage > 0.0f)
	{
		SphereList list(&vPos, EXPLOSION_RADIUS);
		HOBJECT hObject = 0;
		while(list.GetNextObject(&hObject))
		{
			DVector vObject;
			DVector vDir;

			g_pServerDE->GetObjectPos(hObject, &vObject);
			VEC_SUB(vDir, vObject, vPos);
			float fDist = NormalizeDir(&vDir);
			float fDamage = s_Curve.Get(fDist) * m_fDamage;
			if(fDamage > 0.0f)
			{
				CBaseClass *pObject = CBaseClass::FromHandle(hObject);
				if(pObject)
				{
					DamageInfo damage(fDamage, vDir, vObject, 0, 0, 0x20, 1, false, 0);
					pObject->Unknown20(&damage);
				}
			}
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ParseCCinematicEventExplosion   [0x100b5330]
// ----------------------------------------------------------------------- //
static CCinematicEvent* ParseCCinematicEventExplosion(char *pContext, int nArgs, char **ppArgs)
{
	if(nArgs != 2 && nArgs != 3)
	{
		PrintAll("%s Wrong number of arguments to command \"explosion\"", pContext);
		return 0;
	}

	int nPoint;
	if(!ParseInt(ppArgs[1], &nPoint))
	{
		PrintAll("%s Invalid point number.", pContext);
		return 0;
	}

	float fDamage = 0.0f;
	if(nArgs == 3 && !ParseUnsignedFloat(ppArgs[2], &fDamage))
	{
		PrintAll("%s Invalid damage amount.", pContext);
		return 0;
	}

	return new CCinematicEventExplosion(ppArgs[0], nPoint, fDamage);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventExplosion::Save   [0x100b5420]
// ----------------------------------------------------------------------- //
void CCinematicEventExplosion::Save(HMESSAGEWRITE hWrite)
{
	CCinematicEvent::Save(hWrite);
	g_pServerDE->WriteToMessageString(hWrite, m_Path);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nPoint);
	SaveFloat(hWrite, m_fDamage);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	CCinematicEventExplosion::Load   [0x100b5470]
// ----------------------------------------------------------------------- //
void CCinematicEventExplosion::Load(HMESSAGEREAD hRead)
{
	CCinematicEvent::Load(hRead);
	m_Path.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_nPoint = g_pServerDE->ReadFromMessageDWord(hRead);
	m_fDamage = g_pServerDE->ReadFromMessageFloat(hRead);
}
