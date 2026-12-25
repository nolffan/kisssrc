// GibDetail.cpp -- the number of the gibs that a dead character gives.
//
// object.lto 0x100d6c40 to 0x100d6ca0. The names are ours.

#include "BaseClass.h"
#include "GibDetail.h"

GibDetail	g_GibDetail;					// 0x1015bb94


void GibDetail::Update()
{
	HCONSOLEVAR hVar = g_pCommonLT->GetConVar("GibDetail");
	if(hVar)
		m_nGibs = (int)g_pCommonLT->GetVarValueFloat(hVar);
	else
		m_nGibs = (int)0.0f;
}
