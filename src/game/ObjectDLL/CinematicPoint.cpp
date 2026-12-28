// CinematicPoint.cpp -- CCinematicPoint, a point of a path.
//
// object.lto 0x100c3500 to 0x100c3b00.

#include "CinematicPoint.h"
#include "ObjectCreate.h"
#include "Print.h"
#include "PropReader.h"
#include "SaveLoad.h"


BEGIN_CLASS(CCinematicPoint)
	ADD_LONGINTPROP_FLAG(sequence_number, 0, 0)
END_CLASS_DEFAULT_FLAGS(CCinematicPoint, CBaseClass, NULL, NULL, 0)


#define MAX_POINT_POS	5

// These have a destructor: the compiler registers it for the static data.
class PointPos : public DVector
{
	public:
				PointPos()		{}
				~PointPos()		{}
};

class PointRotation : public Rotation
{
	public:
				~PointRotation()	{}
};

static int				s_nPointPos;		// 0x10159ff8
static CCinematicPoint	*s_pFirst;			// 0x10159ffc


CCinematicPoint::CCinematicPoint(DBYTE nType) : CBaseClass(nType)
{
	m_pNext = 0;
	m_nNumber = 0;
}


CCinematicPoint::~CCinematicPoint()
{
#ifdef KISSSRC_MODERN
	// (retail clears the full list)
	for(CCinematicPoint **ppPoint = &s_pFirst; *ppPoint; ppPoint = &(*ppPoint)->m_pNext)
	{
		if(*ppPoint == this)
		{
			*ppPoint = m_pNext;
			break;
		}
	}
#else
	// This clears the full list.
	ClearCinematicPoints();
#endif
}


void CCinematicPoint::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType == 1)
	{
		PropReader prop;
		prop.GetString16(m_Name, "Name");
		m_Name.ToLower();
		prop.GetLong(&m_nNumber, "sequence_number");
	}
}


void CCinematicPoint::InitialUpdate(int nType)
{
	if(nType == 1)
		AddCinematicPoint(this);
	g_pServerDE->SetObjectState(m_hObject, OBJSTATE_INACTIVE);
}


DVector* CCinematicPoint::GetPos()
{
	static PointPos s_Pos[MAX_POINT_POS];	// 0x10159f68

	s_nPointPos++;
	if(s_nPointPos >= MAX_POINT_POS)
		s_nPointPos = 0;

	g_pServerDE->GetObjectPos(m_hObject, &s_Pos[s_nPointPos]);
	return &s_Pos[s_nPointPos];
}


DRotation* CCinematicPoint::GetRotation()
{
	static PointRotation s_Rotation;		// 0x10159f50

	g_pServerDE->GetObjectRotation(m_hObject, &s_Rotation);
	return &s_Rotation;
}


int CCinematicPoint::Compare(CCinematicPoint *pPoint)
{
	if(!pPoint)
		return 0;

	int nResult = stricmp(m_Name, pPoint->m_Name);
	if(nResult == 0)
	{
		if(m_nNumber < pPoint->m_nNumber)
			return -1;
		return m_nNumber > pPoint->m_nNumber;
	}
	return nResult;
}


void AddCinematicPoint(CCinematicPoint *pPoint)
{
	if(!pPoint)
		return;

	if(!s_pFirst)
	{
		s_pFirst = pPoint;
		return;
	}

	int nResult = pPoint->Compare(s_pFirst);
	if(nResult < 0)
	{
		pPoint->m_pNext = s_pFirst;
		s_pFirst = pPoint;
		return;
	}
	if(nResult == 0)
	{
		PrintAll("Duplicate cinematic points found: name: %s  number: %d", pPoint->m_Name.m_Text, pPoint->m_nNumber);
		return;
	}

	CCinematicPoint *pPrev = s_pFirst;
	CCinematicPoint *pCur = s_pFirst->m_pNext;
	while(pCur)
	{
		nResult = pPoint->Compare(pCur);
		if(nResult < 0)
		{
			pPoint->m_pNext = pCur;
			pPrev->m_pNext = pPoint;
			return;
		}
		if(nResult == 0)
		{
			PrintAll("Duplicate cinematic points found: name: %s  number: %d", pPoint->m_Name.m_Text, pPoint->m_nNumber);
			return;
		}
		pPrev = pCur;
		pCur = pCur->m_pNext;
	}
	pPrev->m_pNext = pPoint;
}


void ClearCinematicPoints()
{
	s_pFirst = 0;
}


CCinematicPoint* FindCinematicPoint(char *pName, int nNumber)
{
	CCinematicPoint *pPoint = s_pFirst;
	while(pPoint)
	{
		int nResult = stricmp(pName, pPoint->m_Name);
		if(nResult < 0)
			break;
		if(nResult <= 0)
		{
			if(nNumber < pPoint->m_nNumber)
				break;
			if(nNumber <= pPoint->m_nNumber)
				return pPoint;
		}
		pPoint = pPoint->m_pNext;
	}
	return 0;
}


void GetCinematicPoints(char *pName, int nStart, int nEnd, CinematicPointList *pList)
{
	pList->RemoveAll();
	pList->SetSize(1);

	CCinematicPoint *pFirst = s_pFirst;
	while(pFirst)
	{
		int nResult = stricmp(pName, pFirst->m_Name);
		if(nResult < 0)
			return;
		if(nResult == 0 && nStart <= pFirst->m_nNumber)
		{
			if(nEnd < pFirst->m_nNumber)
				return;
			break;
		}
		pFirst = pFirst->m_pNext;
	}

	if(!pFirst)
		return;

	int nPoints = 1;
	CCinematicPoint *pPoint = pFirst->m_pNext;
	while(pPoint)
	{
		if(stricmp(pName, pPoint->m_Name) != 0)
			break;
		if(pPoint->m_nNumber > nEnd)
			break;
		pPoint = pPoint->m_pNext;
		nPoints++;
	}

	pList->SetSize(nPoints);
	for(int i=0; i < nPoints && pFirst; i++)
	{
		pList->AddItem(pFirst);
		pFirst = pFirst->m_pNext;
	}
}


void CCinematicPoint::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nNumber);
}


void CCinematicPoint::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_nNumber = g_pServerDE->ReadFromMessageDWord(hRead);
	AddCinematicPoint(this);
}
