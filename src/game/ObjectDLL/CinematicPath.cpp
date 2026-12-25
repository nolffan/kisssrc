// CinematicPath.cpp -- CCinematicPath, a path through cinematic points.
//
// object.lto 0x100c2e30 to 0x100c3430.

#include "CinematicPath.h"
#include "NamedList.h"
#include "ObjectCreate.h"
#include "PropReader.h"
#include "ResetList.h"
#include "SaveLoad.h"


BEGIN_CLASS(CCinematicPath)
	ADD_STRINGPROP_FLAG(point_base_name, NULL, 0)
	ADD_LONGINTPROP_FLAG(start_number, 0, 0)
	ADD_LONGINTPROP_FLAG(end_number, 9999, 0)
END_CLASS_DEFAULT_FLAGS(CCinematicPath, CBaseClass, NULL, NULL, 0)


static NamedList<CCinematicPath>	s_List(100);		// 0x10159ea8


static void AddToList(CCinematicPath *pItem)
{
	s_List.Add(pItem);
}


inline bool CompareName(char *pName, CCinematicPath *pItem)		// 0x1002f500
{
	if(pName && pItem)
		return stricmp(pName, pItem->GetName()) == 0;
	return false;
}


CCinematicPath* CCinematicPath::Find(char *pName)
{
	return s_List.FindName(pName, CompareName);
}


static void ClearList()
{
	s_List.Clear();
}


static void RemoveFromList(CCinematicPath *pItem)
{
	s_List.Remove(pItem);
}


static ResetFunction	s_Reset(ClearList);		// 0x10159ea0


CCinematicPath::CCinematicPath()
{
	m_bPointsRead = false;
}


CCinematicPath::~CCinematicPath()
{
	// The list does not own the points.
	m_Points.RemoveAll();
	RemoveFromList(this);
}


void CCinematicPath::PreCreate(ObjectCreate *pCreate, int nType)
{
	if(nType == 1)
	{
		PropReader prop;
		prop.GetString16(m_Name, "Name");
		m_Name.ToLower();
		prop.GetString16(m_PointName, "point_base_name");
		prop.GetLong(&m_nStart, "start_number");
		prop.GetLong(&m_nEnd, "end_number");
	}

	if(m_nStart < 0)
		m_nStart = 0;
	if(m_nEnd > 10000)
		m_nEnd = 10000;
	if(m_nStart > m_nEnd)
		m_nStart = m_nEnd;
}


void CCinematicPath::InitialUpdate(int nType)
{
	AddToList(this);
	SetNextUpdate(0.001f);
}


void CCinematicPath::Update()
{
	ReadPoints();
}


void CCinematicPath::ReadPoints()
{
	if(m_bPointsRead != true)
	{
		GetCinematicPoints(m_PointName, m_nStart, m_nEnd, &m_Points);
		m_bPointsRead = true;
	}
}


int CCinematicPath::GetNumPoints()
{
	ReadPoints();
	return m_Points.m_nItems;
}


CCinematicPoint* CCinematicPath::GetPoint(int i)
{
	if(i >= 0 && i < m_Points.m_nItems)
	{
		ReadPoints();
		return m_Points.Get(i);
	}
	return 0;
}


void CCinematicPath::GetPointPos(int i, DVector *pPos)
{
	if(i >= 0 && i < m_Points.m_nItems)
	{
		ReadPoints();
		CCinematicPoint *pPoint = m_Points.Get(i);
		if(pPoint)
			*pPos = *pPoint->GetPos();
	}
}


char* CCinematicPath::GetName()
{
	return m_Name;
}


void CCinematicPath::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	g_pServerDE->WriteToMessageString(hWrite, m_Name);
	g_pServerDE->WriteToMessageString(hWrite, m_PointName);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nStart);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nEnd);
}


void CCinematicPath::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	m_Name.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_PointName.Set(g_pServerDE->ReadFromMessageString(hRead));
	m_nStart = g_pServerDE->ReadFromMessageDWord(hRead);
	m_nEnd = g_pServerDE->ReadFromMessageDWord(hRead);
}
