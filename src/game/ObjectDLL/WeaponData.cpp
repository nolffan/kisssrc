// WeaponData.cpp -- the data of the weapons from the file of the external data.
//
// object.lto 0x100dd530 to 0x100dda30. The names of the functions are ours.

#include "WeaponType.h"
#include "ExternalData.h"


void LoadWeaponData()
{
	g_ExternalData.GetFloat("Fists", "MinDamage", &g_Fists.m_fMinDamage);
	g_ExternalData.GetFloat("Fists", "MaxDamage", &g_Fists.m_fMaxDamage);
	g_ExternalData.GetFloat("Fists", "MeleeRange", &g_Fists.m_fReach);
	g_ExternalData.GetInt("Fists", "BaseAmmoCount", &g_Fists.m_Unknownc4);

	g_ExternalData.GetFloat("Thornblade", "MinDamage", &g_ThornBlade.m_fMinDamage);
	g_ExternalData.GetFloat("Thornblade", "MaxDamage", &g_ThornBlade.m_fMaxDamage);
	g_ExternalData.GetFloat("Thornblade", "MeleeRange", &g_ThornBlade.m_fReach);
	g_ExternalData.GetInt("Thornblade", "BaseAmmoCount", &g_ThornBlade.m_Unknownc4);

	g_ExternalData.GetFloat("Punisher", "MinDamage", &g_Punisher.m_fMinDamage);
	g_ExternalData.GetFloat("Punisher", "MaxDamage", &g_Punisher.m_fMaxDamage);
	g_ExternalData.GetFloat("Punisher", "MeleeRange", &g_Punisher.m_fReach);
	g_ExternalData.GetInt("Punisher", "BaseAmmoCount", &g_Punisher.m_Unknownc4);

	g_ExternalData.GetFloat("MagmaCannon", "MinDamage", &g_MagmaCannon.m_fMinDamage);
	g_ExternalData.GetFloat("MagmaCannon", "MaxDamage", &g_MagmaCannon.m_fMaxDamage);
	g_ExternalData.GetInt("MagmaCannon", "AmmoPerShot", &g_MagmaCannon.m_nAmmoPerShot);
	g_ExternalData.GetInt("MagmaCannon", "BaseAmmoCount", &g_MagmaCannon.m_Unknownc4);

	g_ExternalData.GetFloat("ZeroCannon", "MinDamage", &g_ZeroCannon.m_fMinDamage);
	g_ExternalData.GetFloat("ZeroCannon", "MaxDamage", &g_ZeroCannon.m_fMaxDamage);
	g_ExternalData.GetInt("ZeroCannon", "AmmoPerShot", &g_ZeroCannon.m_nAmmoPerShot);
	g_ExternalData.GetInt("ZeroCannon", "BaseAmmoCount", &g_ZeroCannon.m_Unknownc4);

	g_ExternalData.GetFloat("Scourge", "MinDamage", &g_Scourge.m_fMinDamage);
	g_ExternalData.GetFloat("Scourge", "MaxDamage", &g_Scourge.m_fMaxDamage);
	g_ExternalData.GetFloat("Scourge", "MeleeRange", &g_Scourge.m_fReach);
	g_ExternalData.GetInt("Scourge", "BaseAmmoCount", &g_Scourge.m_Unknownc4);

	g_ExternalData.GetFloat("BeastClaws", "MinDamage", &g_BeastClaws.m_fMinDamage);
	g_ExternalData.GetFloat("BeastClaws", "MaxDamage", &g_BeastClaws.m_fMaxDamage);
	g_ExternalData.GetFloat("BeastClaws", "MeleeRange", &g_BeastClaws.m_fReach);
	g_ExternalData.GetInt("BeastClaws", "BaseAmmoCount", &g_BeastClaws.m_Unknownc4);

	g_ExternalData.GetFloat("Windblade", "MinDamage", &g_WindBlade.m_fMinDamage);
	g_ExternalData.GetFloat("Windblade", "MaxDamage", &g_WindBlade.m_fMaxDamage);
	g_ExternalData.GetInt("Windblade", "AmmoPerShot", &g_WindBlade.m_nAmmoPerShot);
	g_ExternalData.GetInt("Windblade", "BaseAmmoCount", &g_WindBlade.m_Unknownc4);

	g_ExternalData.GetFloat("Stargaze", "MinDamage", &g_Stargaze.m_fMinDamage);
	g_ExternalData.GetFloat("Stargaze", "MaxDamage", &g_Stargaze.m_fMaxDamage);
	g_ExternalData.GetInt("Stargaze", "AmmoPerShot", &g_Stargaze.m_nAmmoPerShot);
	g_ExternalData.GetInt("Stargaze", "BaseAmmoCount", &g_Stargaze.m_Unknownc4);

	g_ExternalData.GetFloat("Galaxion", "MinDamage", &g_Galaxion.m_fMinDamage);
	g_ExternalData.GetFloat("Galaxion", "MaxDamage", &g_Galaxion.m_fMaxDamage);
	g_ExternalData.GetInt("Galaxion", "AmmoPerShot", &g_Galaxion.m_nAmmoPerShot);
	g_ExternalData.GetInt("Galaxion", "BaseAmmoCount", &g_Galaxion.m_Unknownc4);

	g_ExternalData.GetFloat("Draco", "MinDamage", &g_Draco.m_fMinDamage);
	g_ExternalData.GetFloat("Draco", "MaxDamage", &g_Draco.m_fMaxDamage);
	g_ExternalData.GetInt("Draco", "AmmoPerShot", &g_Draco.m_nAmmoPerShot);
	g_ExternalData.GetInt("Draco", "BaseAmmoCount", &g_Draco.m_Unknownc4);

	g_ExternalData.GetFloat("SpiritLance", "MinDamage", &g_SpiritLance.m_fMinDamage);
	g_ExternalData.GetFloat("SpiritLance", "MaxDamage", &g_SpiritLance.m_fMaxDamage);
	g_ExternalData.GetInt("SpiritLance", "AmmoPerShot", &g_SpiritLance.m_nAmmoPerShot);
	g_ExternalData.GetInt("SpiritLance", "BaseAmmoCount", &g_SpiritLance.m_Unknownc4);

	g_ExternalData.GetFloat("Twister", "MinDamage", &g_Twister.m_fMinDamage);
	g_ExternalData.GetFloat("Twister", "MaxDamage", &g_Twister.m_fMaxDamage);
	g_ExternalData.GetInt("Twister", "BaseAmmoCount", &g_Twister.m_Unknownc4);
}
