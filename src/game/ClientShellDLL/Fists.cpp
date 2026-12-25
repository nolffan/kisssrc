// Fists.cpp -- the fists, which are the weapon without a weapon.
//
// cshell.dll 0x20086750 to 0x20086870. The names are ours.

#include "Fists.h"


FistsWeapon::FistsWeapon(CClientShell *pShell)
{
	m_pType = &g_Fists;
	SetShell(pShell);
}


bool FistsWeapon::Select(int nWeapon, bool bSend)
{
	return ClientWeapon::Select(nWeapon, bSend) ? true : false;
}


bool FistsWeapon::SelectReady(bool bSend)
{
	return ClientWeapon::SelectReady(bSend) ? true : false;
}


void FistsWeapon::Fire(int nIndex, DVector vPos, Rotation rRot)
{
	SendAttack(nIndex, vPos, rRot, 0);
}
