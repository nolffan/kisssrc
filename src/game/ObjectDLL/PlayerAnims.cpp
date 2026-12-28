// PlayerAnims.cpp -- the animations of the players.
//
// object.lto 0x100eac50 to 0x100ee650. The names of the animations are in the
// retail binary. The other names are ours.

#include <string.h>
#include "MsgIds.h"
#include "ItemTypes.h"
#include "PlayerAnims.h"
#include "PlayerObj.h"
#include "Random.h"
#include "lmessage.h"

extern ServerDE	*g_pServerDE;
extern CommonLT	*g_pCommonLT;

extern DVector	g_vPlayerDims;			// 0x10168650: 20, 46, 20
extern DVector	g_vPlayerCrouchDims;	// 0x10168640: 20, 14, 20
extern DVector	g_vPlayerNegDims;		// 0x10168660: -20, -46, -20

static PlayerAnimTable	s_AnimTables[4];	// 0x101643d0: one for each character


PlayerAnimTable::PlayerAnimTable()
{
	memset(m_BodyNames, 0, sizeof(m_BodyNames));
	memset(m_TorsoNames, 0, sizeof(m_TorsoNames));
	m_bBodyLoaded = false;
	m_bTorsoLoaded = false;
}


PlayerAnimTable::~PlayerAnimTable()
{
	for(int i=0; i < NUM_ANIMS; i++)
	{
		if(m_BodyNames[i])
			delete[] m_BodyNames[i];
		if(m_TorsoNames[i])
			delete[] m_TorsoNames[i];
	}
}


// The table gives the name in the model for each animation. If the model does
// not have it, a different animation takes its place.
void PlayerAnimTable::Load(HOBJECT hObject, int nPart)
{
	if(nPart == ANIMPART_BODY)
	{
		if(m_bBodyLoaded == true)
			return;
		m_bBodyLoaded = true;
	}
	else if(nPart == ANIMPART_TORSO)
	{
		if(m_bTorsoLoaded == true)
			return;
		m_bTorsoLoaded = true;
	}

	SetFirst(hObject, ANIM_STAND, "Stand", nPart);
	Set(hObject, ANIM_STANDTHORNBLADE, "StandThornblade", ANIM_STAND, nPart);
	Set(hObject, ANIM_STANDBEASTCLAWS, "StandBeastClaws", ANIM_STAND, nPart);
	Set(hObject, ANIM_STANDTWISTER, "StandTwister", ANIM_STAND, nPart);
	Set(hObject, ANIM_STANDPUNISHER, "StandPunisher", ANIM_STAND, nPart);
	Set(hObject, ANIM_STANDSCOURGE, "StandScourge", ANIM_STAND, nPart);
	Set(hObject, ANIM_STANDZEROCANNON, "StandZeroCannon", ANIM_STAND, nPart);
	Set(hObject, ANIM_STANDMAGMACANNON, "StandMagmaCannon", ANIM_STAND, nPart);
	Set(hObject, ANIM_STANDWINDBLADE, "StandWindblade", ANIM_STAND, nPart);
	Set(hObject, ANIM_STANDDRACO, "StandDraco", ANIM_STAND, nPart);
	Set(hObject, ANIM_STANDGALAXION, "StandGalaxion", ANIM_STAND, nPart);
	Set(hObject, ANIM_STANDSPIRITLANCE, "StandSpiritLance", ANIM_STAND, nPart);
	Set(hObject, ANIM_STANDSTARGAZE, "StandStargaze", ANIM_STAND, nPart);
	Set(hObject, ANIM_STANDFIRING, "StandFiring", ANIM_STAND, nPart);
	Set(hObject, ANIM_STANDMELEE, "StandMelee", ANIM_STAND, nPart);
	Set(hObject, ANIM_STANDATTACKTHORNBLADE, "StandAttackThornblade", ANIM_STANDMELEE, nPart);
	Set(hObject, ANIM_STANDATTACKBEASTCLAWS, "StandAttackBeastClaws", ANIM_STANDMELEE, nPart);
	Set(hObject, ANIM_STANDATTACKTWISTER, "StandAttackTwister", ANIM_STANDFIRING, nPart);
	Set(hObject, ANIM_STANDATTACKPUNISHER, "StandAttackPunisher", ANIM_STANDMELEE, nPart);
	Set(hObject, ANIM_STANDATTACKSCOURGE, "StandAttackScourge", ANIM_STANDMELEE, nPart);
	Set(hObject, ANIM_STANDATTACKZEROCANNON, "StandAttackZeroCannon", ANIM_STANDFIRING, nPart);
	Set(hObject, ANIM_STANDATTACKMAGMACANNON, "StandAttackMagmaCannon", ANIM_STANDFIRING, nPart);
	Set(hObject, ANIM_STANDATTACKWINDBLADE, "StandAttackWindblade", ANIM_STANDMELEE, nPart);
#ifdef KISSSRC_MODERN
	Set(hObject, ANIM_STANDATTACKDRACO, "StandAttackDraco", ANIM_STANDATTACKZEROCANNON, nPart);
#else
	Set(hObject, ANIM_STANDATTACKDRACO, "StandAttackZeroCannon", ANIM_STANDFIRING, nPart);
#endif
	Set(hObject, ANIM_STANDATTACKGALAXION, "StandAttackGalaxion", ANIM_STANDFIRING, nPart);
	Set(hObject, ANIM_STANDATTACKSPIRITLANCE, "StandAttackSpiritLance", ANIM_STANDFIRING, nPart);
	Set(hObject, ANIM_STANDATTACKSTARGAZE, "StandAttackStargaze", ANIM_STANDFIRING, nPart);
	Set(hObject, ANIM_DEATHA, "DeathA", ANIM_STAND, nPart);
	Set(hObject, ANIM_DEATHB, "DeathB", ANIM_DEATHA, nPart);
	Set(hObject, ANIM_DEATHC, "DeathC", ANIM_DEATHA, nPart);
	Set(hObject, ANIM_DEATHD, "DeathD", ANIM_DEATHA, nPart);
	Set(hObject, ANIM_DEATHE, "DeathE", ANIM_DEATHA, nPart);
	Set(hObject, ANIM_RUN, "Run", ANIM_STAND, nPart);
	Set(hObject, ANIM_RUNFIRING, "RunFiring", ANIM_RUN, nPart);
	Set(hObject, ANIM_RUNMELEE, "RunMelee", ANIM_RUN, nPart);
	Set(hObject, ANIM_RUNTHORNBLADE, "RunThornblade", ANIM_RUN, nPart);
	Set(hObject, ANIM_RUNBEASTCLAWS, "RunBeastClaws", ANIM_RUN, nPart);
	Set(hObject, ANIM_RUNTWISTER, "RunTwister", ANIM_RUN, nPart);
	Set(hObject, ANIM_RUNPUNISHER, "RunPunisher", ANIM_RUN, nPart);
	Set(hObject, ANIM_RUNSCOURGE, "RunScourge", ANIM_RUN, nPart);
	Set(hObject, ANIM_RUNZEROCANNON, "RunZeroCannon", ANIM_RUN, nPart);
	Set(hObject, ANIM_RUNMAGMACANNON, "RunMagmaCannon", ANIM_RUN, nPart);
	Set(hObject, ANIM_RUNWINDBLADE, "RunWindblade", ANIM_RUN, nPart);
	Set(hObject, ANIM_RUNDRACO, "RunDraco", ANIM_RUN, nPart);
	Set(hObject, ANIM_RUNGALAXION, "RunGalaxion", ANIM_RUN, nPart);
	Set(hObject, ANIM_RUNSPIRITLANCE, "RunSpiritLance", ANIM_RUN, nPart);
	Set(hObject, ANIM_RUNSTARGAZE, "RunStargaze", ANIM_RUN, nPart);
	Set(hObject, ANIM_RUNATTACKTHORNBLADE, "RunAttackThornblade", ANIM_RUNMELEE, nPart);
	Set(hObject, ANIM_RUNATTACKBEASTCLAWS, "RunAttackBeastClaws", ANIM_RUNMELEE, nPart);
	Set(hObject, ANIM_RUNATTACKTWISTER, "RunAttackTwister", ANIM_RUNMELEE, nPart);
	Set(hObject, ANIM_RUNATTACKPUNISHER, "RunAttackPunisher", ANIM_RUNMELEE, nPart);
	Set(hObject, ANIM_RUNATTACKSCOURGE, "RunAttackScourge", ANIM_RUNMELEE, nPart);
	Set(hObject, ANIM_RUNATTACKZEROCANNON, "RunAttackZeroCannon", ANIM_RUNFIRING, nPart);
	Set(hObject, ANIM_RUNATTACKMAGMACANNON, "RunAttackMagmaCannon", ANIM_RUNFIRING, nPart);
	Set(hObject, ANIM_RUNATTACKWINDBLADE, "RunAttackWindblade", ANIM_RUNFIRING, nPart);
	Set(hObject, ANIM_RUNATTACKDRACO, "RunAttackDraco", ANIM_RUNFIRING, nPart);
	Set(hObject, ANIM_RUNATTACKGALAXION, "RunAttackGalaxion", ANIM_RUNFIRING, nPart);
	Set(hObject, ANIM_RUNATTACKSPIRITLANCE, "RunAttackSpiritLance", ANIM_RUNFIRING, nPart);
	Set(hObject, ANIM_RUNATTACKSTARGAZE, "RunAttackStargaze", ANIM_RUNFIRING, nPart);
	Set(hObject, ANIM_JUMP, "Jump", ANIM_RUN, nPart);
#ifdef KISSSRC_MODERN
	Set(hObject, ANIM_LAND, "Land", ANIM_JUMP, nPart);
#else
	Set(hObject, ANIM_LAND, "Jump", ANIM_RUN, nPart);
#endif
	Set(hObject, ANIM_WALK, "Walk", ANIM_STAND, nPart);
	Set(hObject, ANIM_WALKFIRING, "WalkFiring", ANIM_WALK, nPart);
	Set(hObject, ANIM_WALKMELEE, "WalkMelee", ANIM_WALK, nPart);
	Set(hObject, ANIM_WALKTHORNBLADE, "WalkThornblade", ANIM_WALK, nPart);
	Set(hObject, ANIM_WALKBEASTCLAWS, "WalkBeastClaws", ANIM_WALK, nPart);
	Set(hObject, ANIM_WALKTWISTER, "WalkTwister", ANIM_WALK, nPart);
	Set(hObject, ANIM_WALKPUNISHER, "WalkPunisher", ANIM_WALK, nPart);
	Set(hObject, ANIM_WALKSCOURGE, "WalkScourge", ANIM_WALK, nPart);
	Set(hObject, ANIM_WALKZEROCANNON, "WalkZeroCannon", ANIM_WALK, nPart);
	Set(hObject, ANIM_WALKMAGMACANNON, "WalkMagmaCannon", ANIM_WALK, nPart);
	Set(hObject, ANIM_WALKWINDBLADE, "WalkWindblade", ANIM_WALK, nPart);
	Set(hObject, ANIM_WALKDRACO, "WalkDraco", ANIM_WALK, nPart);
	Set(hObject, ANIM_WALKGALAXION, "WalkGalaxion", ANIM_WALK, nPart);
	Set(hObject, ANIM_WALKSPIRITLANCE, "WalkSpiritLance", ANIM_WALK, nPart);
	Set(hObject, ANIM_WALKSTARGAZE, "WalkStargaze", ANIM_WALK, nPart);
	Set(hObject, ANIM_WALKATTACKTHORNBLADE, "WalkAttackThornblade", ANIM_WALKMELEE, nPart);
	Set(hObject, ANIM_WALKATTACKBEASTCLAWS, "WalkAttackBeastClaws", ANIM_WALKMELEE, nPart);
	Set(hObject, ANIM_WALKATTACKTWISTER, "WalkAttackTwister", ANIM_WALKMELEE, nPart);
	Set(hObject, ANIM_WALKATTACKPUNISHER, "WalkAttackPunisher", ANIM_WALKMELEE, nPart);
	Set(hObject, ANIM_WALKATTACKSCOURGE, "WalkAttackScourge", ANIM_WALKMELEE, nPart);
	Set(hObject, ANIM_WALKATTACKZEROCANNON, "WalkAttackZeroCannon", ANIM_WALKFIRING, nPart);
	Set(hObject, ANIM_WALKATTACKMAGMACANNON, "WalkAttackMagmaCannon", ANIM_WALKFIRING, nPart);
	Set(hObject, ANIM_WALKATTACKWINDBLADE, "WalkAttackWindblade", ANIM_WALKMELEE, nPart);
	Set(hObject, ANIM_WALKATTACKDRACO, "WalkAttackDraco", ANIM_WALKFIRING, nPart);
	Set(hObject, ANIM_WALKATTACKGALAXION, "WalkAttackGalaxion", ANIM_WALKFIRING, nPart);
	Set(hObject, ANIM_WALKATTACKSPIRITLANCE, "WalkAttackSpiritLance", ANIM_WALKFIRING, nPart);
	Set(hObject, ANIM_WALKATTACKSTARGAZE, "WalkAttackStargaze", ANIM_WALKFIRING, nPart);
	Set(hObject, ANIM_CROUCH, "Crouch", ANIM_STAND, nPart);
	Set(hObject, ANIM_CROUCHFIRING, "CrouchFiring", ANIM_CROUCH, nPart);
	Set(hObject, ANIM_CROUCHMELEE, "CrouchMelee", ANIM_CROUCH, nPart);
	Set(hObject, ANIM_CROUCHTHORNBLADE, "CrouchThornblade", ANIM_CROUCH, nPart);
	Set(hObject, ANIM_CROUCHBEASTCLAWS, "CrouchBeastClaws", ANIM_CROUCH, nPart);
	Set(hObject, ANIM_CROUCHTWISTER, "CrouchTwister", ANIM_CROUCH, nPart);
	Set(hObject, ANIM_CROUCHPUNISHER, "CrouchPunisher", ANIM_CROUCH, nPart);
	Set(hObject, ANIM_CROUCHSCOURGE, "CrouchScourge", ANIM_CROUCH, nPart);
	Set(hObject, ANIM_CROUCHZEROCANNON, "CrouchZeroCannon", ANIM_CROUCH, nPart);
	Set(hObject, ANIM_CROUCHMAGMACANNON, "CrouchMagmaCannon", ANIM_CROUCH, nPart);
	Set(hObject, ANIM_CROUCHWINDBLADE, "CrouchWindblade", ANIM_CROUCH, nPart);
	Set(hObject, ANIM_CROUCHDRACO, "CrouchDraco", ANIM_CROUCH, nPart);
	Set(hObject, ANIM_CROUCHGALAXION, "CrouchGalaxion", ANIM_CROUCH, nPart);
	Set(hObject, ANIM_CROUCHSPIRITLANCE, "CrouchSpiritLance", ANIM_CROUCH, nPart);
	Set(hObject, ANIM_CROUCHSTARGAZE, "CrouchStargaze", ANIM_CROUCH, nPart);
	Set(hObject, ANIM_CROUCHATTACKTHORNBLADE, "CrouchAttackThornblade", ANIM_CROUCHMELEE, nPart);
	Set(hObject, ANIM_CROUCHATTACKBEASTCLAWS, "CrouchAttackBeastClaws", ANIM_CROUCHMELEE, nPart);
	Set(hObject, ANIM_CROUCHATTACKTWISTER, "CrouchAttackTwister", ANIM_CROUCHMELEE, nPart);
	Set(hObject, ANIM_CROUCHATTACKPUNISHER, "CrouchAttackPunisher", ANIM_CROUCHMELEE, nPart);
	Set(hObject, ANIM_CROUCHATTACKSCOURGE, "CrouchAttackScourge", ANIM_CROUCHMELEE, nPart);
	Set(hObject, ANIM_CROUCHATTACKZEROCANNON, "CrouchAttackZeroCannon", ANIM_CROUCHFIRING, nPart);
	Set(hObject, ANIM_CROUCHATTACKMAGMACANNON, "CrouchAttackMagmaCannon", ANIM_CROUCHFIRING, nPart);
	Set(hObject, ANIM_CROUCHATTACKWINDBLADE, "CrouchAttackWindblade", ANIM_CROUCHMELEE, nPart);
	Set(hObject, ANIM_CROUCHATTACKDRACO, "CrouchAttackDraco", ANIM_CROUCHFIRING, nPart);
	Set(hObject, ANIM_CROUCHATTACKGALAXION, "CrouchAttackGalaxion", ANIM_CROUCHFIRING, nPart);
	Set(hObject, ANIM_CROUCHATTACKSPIRITLANCE, "CrouchAttackSpiritLance", ANIM_CROUCHFIRING, nPart);
	Set(hObject, ANIM_CROUCHATTACKSTARGAZE, "CrouchAttackStargaze", ANIM_CROUCHFIRING, nPart);
	Set(hObject, ANIM_CROUCHRUN, "CrouchRun", ANIM_CROUCH, nPart);
	Set(hObject, ANIM_CROUCHRUNFIRING, "CrouchRunFiring", ANIM_CROUCHRUN, nPart);
	Set(hObject, ANIM_CROUCHRUNMELEE, "CrouchRunMelee", ANIM_CROUCHRUN, nPart);
	Set(hObject, ANIM_CROUCHRUNTHORNBLADE, "CrouchRunThornblade", ANIM_CROUCHRUN, nPart);
	Set(hObject, ANIM_CROUCHRUNBEASTCLAWS, "CrouchRunBeastClaws", ANIM_CROUCHRUN, nPart);
	Set(hObject, ANIM_CROUCHRUNTWISTER, "CrouchRunTwister", ANIM_CROUCHRUN, nPart);
	Set(hObject, ANIM_CROUCHRUNPUNISHER, "CrouchRunPunisher", ANIM_CROUCHRUN, nPart);
	Set(hObject, ANIM_CROUCHRUNSCOURGE, "CrouchRunScourge", ANIM_CROUCHRUN, nPart);
	Set(hObject, ANIM_CROUCHRUNZEROCANNON, "CrouchRunZeroCannon", ANIM_CROUCHRUN, nPart);
	Set(hObject, ANIM_CROUCHRUNMAGMACANNON, "CrouchRunMagmaCannon", ANIM_CROUCHRUN, nPart);
	Set(hObject, ANIM_CROUCHRUNWINDBLADE, "CrouchRunWindblade", ANIM_CROUCHRUN, nPart);
	Set(hObject, ANIM_CROUCHRUNDRACO, "CrouchRunDraco", ANIM_CROUCHRUN, nPart);
	Set(hObject, ANIM_CROUCHRUNGALAXION, "CrouchRunGalaxion", ANIM_CROUCHRUN, nPart);
	Set(hObject, ANIM_CROUCHRUNSPIRITLANCE, "CrouchRunSpiritLance", ANIM_CROUCHRUN, nPart);
	Set(hObject, ANIM_CROUCHRUNSTARGAZE, "CrouchRunStargaze", ANIM_CROUCHRUN, nPart);
	Set(hObject, ANIM_CROUCHRUNATTACKTHORNBLADE, "CrouchRunAttackThornblade", ANIM_CROUCHRUNMELEE, nPart);
	Set(hObject, ANIM_CROUCHRUNATTACKBEASTCLAWS, "CrouchRunAttackBeastClaws", ANIM_CROUCHRUNMELEE, nPart);
	Set(hObject, ANIM_CROUCHRUNATTACKTWISTER, "CrouchRunAttackTwister", ANIM_CROUCHRUNMELEE, nPart);
	Set(hObject, ANIM_CROUCHRUNATTACKPUNISHER, "CrouchRunAttackPunisher", ANIM_CROUCHRUNMELEE, nPart);
	Set(hObject, ANIM_CROUCHRUNATTACKSCOURGE, "CrouchRunAttackScourge", ANIM_CROUCHRUNMELEE, nPart);
	Set(hObject, ANIM_CROUCHRUNATTACKZEROCANNON, "CrouchRunAttackZeroCannon", ANIM_CROUCHRUNFIRING, nPart);
	Set(hObject, ANIM_CROUCHRUNATTACKMAGMACANNON, "CrouchRunAttackMagmaCannon", ANIM_CROUCHRUNFIRING, nPart);
	Set(hObject, ANIM_CROUCHRUNATTACKWINDBLADE, "CrouchRunAttackWindblade", ANIM_CROUCHRUNMELEE, nPart);
	Set(hObject, ANIM_CROUCHRUNATTACKDRACO, "CrouchRunAttackDraco", ANIM_CROUCHRUNFIRING, nPart);
	Set(hObject, ANIM_CROUCHRUNATTACKGALAXION, "CrouchRunAttackGalaxion", ANIM_CROUCHRUNFIRING, nPart);
	Set(hObject, ANIM_CROUCHRUNATTACKSPIRITLANCE, "CrouchRunAttackSpiritLance", ANIM_CROUCHRUNFIRING, nPart);
	Set(hObject, ANIM_CROUCHRUNATTACKSTARGAZE, "CrouchRunAttackStargaze", ANIM_CROUCHRUNFIRING, nPart);
	Set(hObject, ANIM_CROUCHWALK, "CrouchWalk", ANIM_CROUCH, nPart);
	Set(hObject, ANIM_CROUCHWALKFIRING, "CrouchWalkFiring", ANIM_CROUCHWALK, nPart);
	Set(hObject, ANIM_CROUCHWALKMELEE, "CrouchWalkMelee", ANIM_CROUCHWALK, nPart);
	Set(hObject, ANIM_CROUCHWALKTHORNBLADE, "CrouchWalkThornblade", ANIM_CROUCHWALK, nPart);
	Set(hObject, ANIM_CROUCHWALKBEASTCLAWS, "CrouchWalkBeastClaws", ANIM_CROUCHWALK, nPart);
	Set(hObject, ANIM_CROUCHWALKTWISTER, "CrouchWalkTwister", ANIM_CROUCHWALK, nPart);
	Set(hObject, ANIM_CROUCHWALKPUNISHER, "CrouchWalkPunisher", ANIM_CROUCHWALK, nPart);
	Set(hObject, ANIM_CROUCHWALKSCOURGE, "CrouchWalkScourge", ANIM_CROUCHWALK, nPart);
	Set(hObject, ANIM_CROUCHWALKZEROCANNON, "CrouchWalkZeroCannon", ANIM_CROUCHWALK, nPart);
	Set(hObject, ANIM_CROUCHWALKMAGMACANNON, "CrouchWalkMagmaCannon", ANIM_CROUCHWALK, nPart);
	Set(hObject, ANIM_CROUCHWALKWINDBLADE, "CrouchWalkWindblade", ANIM_CROUCHWALK, nPart);
	Set(hObject, ANIM_CROUCHWALKDRACO, "CrouchWalkDraco", ANIM_CROUCHWALK, nPart);
	Set(hObject, ANIM_CROUCHWALKGALAXION, "CrouchWalkGalaxion", ANIM_CROUCHWALK, nPart);
	Set(hObject, ANIM_CROUCHWALKSPIRITLANCE, "CrouchWalkSpiritLance", ANIM_CROUCHWALK, nPart);
	Set(hObject, ANIM_CROUCHWALKSTARGAZE, "CrouchWalkStargaze", ANIM_CROUCHWALK, nPart);
	Set(hObject, ANIM_CROUCHWALKATTACKTHORNBLADE, "CrouchWalkAttackThornblade", ANIM_CROUCHWALKMELEE, nPart);
	Set(hObject, ANIM_CROUCHWALKATTACKBEASTCLAWS, "CrouchWalkAttackBeastClaws", ANIM_CROUCHWALKMELEE, nPart);
	Set(hObject, ANIM_CROUCHWALKATTACKTWISTER, "CrouchWalkAttackTwister", ANIM_CROUCHWALKMELEE, nPart);
	Set(hObject, ANIM_CROUCHWALKATTACKPUNISHER, "CrouchWalkAttackPunisher", ANIM_CROUCHWALKMELEE, nPart);
	Set(hObject, ANIM_CROUCHWALKATTACKSCOURGE, "CrouchWalkAttackScourge", ANIM_CROUCHWALKMELEE, nPart);
	Set(hObject, ANIM_CROUCHWALKATTACKZEROCANNON, "CrouchWalkAttackZeroCannon", ANIM_CROUCHWALKFIRING, nPart);
	Set(hObject, ANIM_CROUCHWALKATTACKMAGMACANNON, "CrouchWalkAttackMagmaCannon", ANIM_CROUCHWALKFIRING, nPart);
	Set(hObject, ANIM_CROUCHWALKATTACKWINDBLADE, "CrouchWalkAttackWindblade", ANIM_CROUCHWALKMELEE, nPart);
	Set(hObject, ANIM_CROUCHWALKATTACKDRACO, "CrouchWalkAttackDraco", ANIM_CROUCHWALKFIRING, nPart);
	Set(hObject, ANIM_CROUCHWALKATTACKGALAXION, "CrouchWalkAttackGalaxion", ANIM_CROUCHWALKFIRING, nPart);
	Set(hObject, ANIM_CROUCHWALKATTACKSPIRITLANCE, "CrouchWalkAttackSpiritLance", ANIM_CROUCHWALKFIRING, nPart);
	Set(hObject, ANIM_CROUCHWALKATTACKSTARGAZE, "CrouchWalkAttackStargaze", ANIM_CROUCHWALKFIRING, nPart);
	Set(hObject, ANIM_CROUCHJUMP, "CrouchJump", ANIM_CROUCH, nPart);
	Set(hObject, ANIM_CROUCHLAND, "CrouchLand", ANIM_CROUCH, nPart);
	Set(hObject, ANIM_CROUCHDEATHA, "CrouchDeathA", ANIM_CROUCH, nPart);
	Set(hObject, ANIM_CROUCHDEATHB, "CrouchDeathB", ANIM_CROUCHDEATHA, nPart);
	Set(hObject, ANIM_CROUCHDEATHC, "CrouchDeathC", ANIM_CROUCHDEATHA, nPart);
	Set(hObject, ANIM_CROUCHDEATHD, "CrouchDeathD", ANIM_CROUCHDEATHA, nPart);
	Set(hObject, ANIM_CROUCHDEATHE, "CrouchDeathE", ANIM_CROUCHDEATHA, nPart);
	Set(hObject, ANIM_POWERUP, "PowerUp", ANIM_STAND, nPart);
}


PlayerAnims::PlayerAnims()
{
	m_nBody = ANIM_INVALID;
	m_nTorso = ANIM_INVALID;
	m_fTorsoEnd = 0.0f;
	m_fUnknown0c = 0.0f;
}


PlayerAnims::~PlayerAnims()
{
}


void PlayerAnims::Load(HOBJECT hObject, int nCharacter, int nPart)
{
	m_fTorsoEnd = 0.0f;
	s_AnimTables[nCharacter].Load(hObject, nPart);
}


int PlayerAnims::GetWalkAttackAnim(CPlayerObj *pPlayer, bool bCrouch, int nPart)
{
	if(!s_AnimTables[pPlayer->GetCharacter()].GetIndices(nPart))
		return NUM_ANIMS;

	if(!pPlayer->m_pWeapon)
		return (bCrouch == true) ? ANIM_CROUCHWALK : ANIM_WALK;

	int nWeapon = pPlayer->m_pWeapon->GetID();
	if(bCrouch == true)
	{
		switch(nWeapon)
		{
			case ITEM_THORNBLADE:		return ANIM_CROUCHWALKATTACKTHORNBLADE;
			case ITEM_BEASTCLAWS:		return ANIM_CROUCHWALKATTACKBEASTCLAWS;
			case ITEM_TWISTER:			return ANIM_CROUCHWALKATTACKTWISTER;
			case ITEM_PUNISHER:			return ANIM_CROUCHWALKATTACKPUNISHER;
			case ITEM_SCOURGE:			return ANIM_CROUCHWALKATTACKSCOURGE;
			case ITEM_ZEROCANNON:		return ANIM_CROUCHWALKATTACKZEROCANNON;
			case ITEM_MAGMACANNON:		return ANIM_CROUCHWALKATTACKMAGMACANNON;
			case ITEM_WINDBLADE:		return ANIM_CROUCHWALKATTACKWINDBLADE;
			case ITEM_DRACO:			return ANIM_CROUCHWALKATTACKDRACO;
			case ITEM_GALAXION:			return ANIM_CROUCHWALKATTACKGALAXION;
			case ITEM_SPIRITLANCE:		return ANIM_CROUCHWALKATTACKSPIRITLANCE;
			case ITEM_STARGAZE:			return ANIM_CROUCHWALKATTACKSTARGAZE;
		}
		return ANIM_CROUCHWALKMELEE;
	}
	else
	{
		switch(nWeapon)
		{
			case ITEM_THORNBLADE:		return ANIM_WALKATTACKTHORNBLADE;
			case ITEM_BEASTCLAWS:		return ANIM_WALKATTACKBEASTCLAWS;
			case ITEM_TWISTER:			return ANIM_WALKATTACKTWISTER;
			case ITEM_PUNISHER:			return ANIM_WALKATTACKPUNISHER;
			case ITEM_SCOURGE:			return ANIM_WALKATTACKSCOURGE;
			case ITEM_ZEROCANNON:		return ANIM_WALKATTACKZEROCANNON;
			case ITEM_MAGMACANNON:		return ANIM_WALKATTACKMAGMACANNON;
			case ITEM_WINDBLADE:		return ANIM_WALKATTACKWINDBLADE;
			case ITEM_DRACO:			return ANIM_WALKATTACKDRACO;
			case ITEM_GALAXION:			return ANIM_WALKATTACKGALAXION;
			case ITEM_SPIRITLANCE:		return ANIM_WALKATTACKSPIRITLANCE;
			case ITEM_STARGAZE:			return ANIM_WALKATTACKSTARGAZE;
		}
		return ANIM_WALKMELEE;
	}
}


int PlayerAnims::GetRunAttackAnim(CPlayerObj *pPlayer, bool bCrouch, int nPart)
{
	if(!s_AnimTables[pPlayer->GetCharacter()].GetIndices(nPart))
		return NUM_ANIMS;

	if(!pPlayer->m_pWeapon)
		return (bCrouch == true) ? ANIM_CROUCHRUN : ANIM_RUN;

	int nWeapon = pPlayer->m_pWeapon->GetID();
	if(bCrouch == true)
	{
		switch(nWeapon)
		{
			case ITEM_THORNBLADE:		return ANIM_CROUCHRUNATTACKTHORNBLADE;
			case ITEM_BEASTCLAWS:		return ANIM_CROUCHRUNATTACKBEASTCLAWS;
			case ITEM_TWISTER:			return ANIM_CROUCHRUNATTACKTWISTER;
			case ITEM_PUNISHER:			return ANIM_CROUCHRUNATTACKPUNISHER;
			case ITEM_SCOURGE:			return ANIM_CROUCHRUNATTACKSCOURGE;
			case ITEM_ZEROCANNON:		return ANIM_CROUCHRUNATTACKZEROCANNON;
			case ITEM_MAGMACANNON:		return ANIM_CROUCHRUNATTACKMAGMACANNON;
			case ITEM_WINDBLADE:		return ANIM_CROUCHRUNATTACKWINDBLADE;
			case ITEM_DRACO:			return ANIM_CROUCHRUNATTACKDRACO;
			case ITEM_GALAXION:			return ANIM_CROUCHRUNATTACKGALAXION;
			case ITEM_SPIRITLANCE:		return ANIM_CROUCHRUNATTACKSPIRITLANCE;
			case ITEM_STARGAZE:			return ANIM_CROUCHRUNATTACKSTARGAZE;
		}
		return ANIM_CROUCHRUNMELEE;
	}
	else
	{
		switch(nWeapon)
		{
			case ITEM_THORNBLADE:		return ANIM_RUNATTACKTHORNBLADE;
			case ITEM_BEASTCLAWS:		return ANIM_RUNATTACKBEASTCLAWS;
			case ITEM_TWISTER:			return ANIM_RUNATTACKTWISTER;
			case ITEM_PUNISHER:			return ANIM_RUNATTACKPUNISHER;
			case ITEM_SCOURGE:			return ANIM_RUNATTACKSCOURGE;
			case ITEM_ZEROCANNON:		return ANIM_RUNATTACKZEROCANNON;
			case ITEM_MAGMACANNON:		return ANIM_RUNATTACKMAGMACANNON;
			case ITEM_WINDBLADE:		return ANIM_RUNATTACKWINDBLADE;
			case ITEM_DRACO:			return ANIM_RUNATTACKDRACO;
			case ITEM_GALAXION:			return ANIM_RUNATTACKGALAXION;
			case ITEM_SPIRITLANCE:		return ANIM_RUNATTACKSPIRITLANCE;
			case ITEM_STARGAZE:			return ANIM_RUNATTACKSTARGAZE;
		}
		return ANIM_RUNMELEE;
	}
}


int PlayerAnims::GetStandAttackAnim(CPlayerObj *pPlayer, bool bCrouch, int nPart)
{
	if(!s_AnimTables[pPlayer->GetCharacter()].GetIndices(nPart))
		return NUM_ANIMS;

	if(!pPlayer->m_pWeapon)
		return (bCrouch == true) ? ANIM_CROUCH : ANIM_STAND;

	int nWeapon = pPlayer->m_pWeapon->GetID();
	if(bCrouch == true)
	{
		switch(nWeapon)
		{
			case ITEM_THORNBLADE:		return ANIM_CROUCHATTACKTHORNBLADE;
			case ITEM_BEASTCLAWS:		return ANIM_CROUCHATTACKBEASTCLAWS;
			case ITEM_TWISTER:			return ANIM_CROUCHATTACKTWISTER;
			case ITEM_PUNISHER:			return ANIM_CROUCHATTACKPUNISHER;
			case ITEM_SCOURGE:			return ANIM_CROUCHATTACKSCOURGE;
			case ITEM_ZEROCANNON:		return ANIM_CROUCHATTACKZEROCANNON;
			case ITEM_MAGMACANNON:		return ANIM_CROUCHATTACKMAGMACANNON;
			case ITEM_WINDBLADE:		return ANIM_CROUCHATTACKWINDBLADE;
			case ITEM_DRACO:			return ANIM_CROUCHATTACKDRACO;
			case ITEM_GALAXION:			return ANIM_CROUCHATTACKGALAXION;
			case ITEM_SPIRITLANCE:		return ANIM_CROUCHATTACKSPIRITLANCE;
			case ITEM_STARGAZE:			return ANIM_CROUCHATTACKSTARGAZE;
		}
		return ANIM_CROUCHMELEE;
	}
	else
	{
		switch(nWeapon)
		{
			case ITEM_THORNBLADE:		return ANIM_STANDATTACKTHORNBLADE;
			case ITEM_BEASTCLAWS:		return ANIM_STANDATTACKBEASTCLAWS;
			case ITEM_TWISTER:			return ANIM_STANDATTACKTWISTER;
			case ITEM_PUNISHER:			return ANIM_STANDATTACKPUNISHER;
			case ITEM_SCOURGE:			return ANIM_STANDATTACKSCOURGE;
			case ITEM_ZEROCANNON:		return ANIM_STANDATTACKZEROCANNON;
			case ITEM_MAGMACANNON:		return ANIM_STANDATTACKMAGMACANNON;
			case ITEM_WINDBLADE:		return ANIM_STANDATTACKWINDBLADE;
			case ITEM_DRACO:			return ANIM_STANDATTACKDRACO;
			case ITEM_GALAXION:			return ANIM_STANDATTACKGALAXION;
			case ITEM_SPIRITLANCE:		return ANIM_STANDATTACKSPIRITLANCE;
			case ITEM_STARGAZE:			return ANIM_STANDATTACKSTARGAZE;
		}
		return ANIM_STANDMELEE;
	}
}


int PlayerAnims::GetWalkAnim(CPlayerObj *pPlayer, bool bCrouch, int nPart)
{
	if(!s_AnimTables[pPlayer->GetCharacter()].GetIndices(nPart))
		return NUM_ANIMS;

	if(!pPlayer->m_pWeapon)
		return (bCrouch == true) ? ANIM_CROUCHWALK : ANIM_WALK;

	int nWeapon = pPlayer->m_pWeapon->GetID();
	if(bCrouch == true)
	{
		switch(nWeapon)
		{
			case ITEM_THORNBLADE:		return ANIM_CROUCHWALKTHORNBLADE;
			case ITEM_BEASTCLAWS:		return ANIM_CROUCHWALKBEASTCLAWS;
			case ITEM_TWISTER:			return ANIM_CROUCHWALKTWISTER;
			case ITEM_PUNISHER:			return ANIM_CROUCHWALKPUNISHER;
			case ITEM_SCOURGE:			return ANIM_CROUCHWALKSCOURGE;
			case ITEM_ZEROCANNON:		return ANIM_CROUCHWALKZEROCANNON;
			case ITEM_MAGMACANNON:		return ANIM_CROUCHWALKMAGMACANNON;
			case ITEM_WINDBLADE:		return ANIM_CROUCHWALKWINDBLADE;
			case ITEM_DRACO:			return ANIM_CROUCHWALKDRACO;
			case ITEM_GALAXION:			return ANIM_CROUCHWALKGALAXION;
			case ITEM_SPIRITLANCE:		return ANIM_CROUCHWALKSPIRITLANCE;
			case ITEM_STARGAZE:			return ANIM_CROUCHWALKSTARGAZE;
		}
		return ANIM_CROUCHWALKMELEE;
	}
	else
	{
		switch(nWeapon)
		{
			case ITEM_THORNBLADE:		return ANIM_WALKTHORNBLADE;
			case ITEM_BEASTCLAWS:		return ANIM_WALKBEASTCLAWS;
			case ITEM_TWISTER:			return ANIM_WALKTWISTER;
			case ITEM_PUNISHER:			return ANIM_WALKPUNISHER;
			case ITEM_SCOURGE:			return ANIM_WALKSCOURGE;
			case ITEM_ZEROCANNON:		return ANIM_WALKZEROCANNON;
			case ITEM_MAGMACANNON:		return ANIM_WALKMAGMACANNON;
			case ITEM_WINDBLADE:		return ANIM_WALKWINDBLADE;
			case ITEM_DRACO:			return ANIM_WALKDRACO;
			case ITEM_GALAXION:			return ANIM_WALKGALAXION;
			case ITEM_SPIRITLANCE:		return ANIM_WALKSPIRITLANCE;
			case ITEM_STARGAZE:			return ANIM_WALKSTARGAZE;
		}
		return ANIM_WALK;
	}
}


int PlayerAnims::GetRunAnim(CPlayerObj *pPlayer, bool bCrouch, int nPart)
{
	if(!s_AnimTables[pPlayer->GetCharacter()].GetIndices(nPart))
		return NUM_ANIMS;

	if(!pPlayer->m_pWeapon)
		return (bCrouch == true) ? ANIM_CROUCHRUN : ANIM_RUN;

	int nWeapon = pPlayer->m_pWeapon->GetID();
	if(bCrouch == true)
	{
		switch(nWeapon)
		{
			case ITEM_THORNBLADE:		return ANIM_CROUCHRUNTHORNBLADE;
			case ITEM_BEASTCLAWS:		return ANIM_CROUCHRUNBEASTCLAWS;
			case ITEM_TWISTER:			return ANIM_CROUCHRUNTWISTER;
			case ITEM_PUNISHER:			return ANIM_CROUCHRUNPUNISHER;
			case ITEM_SCOURGE:			return ANIM_CROUCHRUNSCOURGE;
			case ITEM_ZEROCANNON:		return ANIM_CROUCHRUNZEROCANNON;
			case ITEM_MAGMACANNON:		return ANIM_CROUCHRUNMAGMACANNON;
			case ITEM_WINDBLADE:		return ANIM_CROUCHRUNWINDBLADE;
			case ITEM_DRACO:			return ANIM_CROUCHRUNDRACO;
			case ITEM_GALAXION:			return ANIM_CROUCHRUNGALAXION;
			case ITEM_SPIRITLANCE:		return ANIM_CROUCHRUNSPIRITLANCE;
			case ITEM_STARGAZE:			return ANIM_CROUCHRUNSTARGAZE;
		}
		return ANIM_CROUCHRUN;
	}
	else
	{
		switch(nWeapon)
		{
			case ITEM_THORNBLADE:		return ANIM_RUNTHORNBLADE;
			case ITEM_BEASTCLAWS:		return ANIM_RUNBEASTCLAWS;
			case ITEM_TWISTER:			return ANIM_RUNTWISTER;
			case ITEM_PUNISHER:			return ANIM_RUNPUNISHER;
			case ITEM_SCOURGE:			return ANIM_RUNSCOURGE;
			case ITEM_ZEROCANNON:		return ANIM_RUNZEROCANNON;
			case ITEM_MAGMACANNON:		return ANIM_RUNMAGMACANNON;
			case ITEM_WINDBLADE:		return ANIM_RUNWINDBLADE;
			case ITEM_DRACO:			return ANIM_RUNDRACO;
			case ITEM_GALAXION:			return ANIM_RUNGALAXION;
			case ITEM_SPIRITLANCE:		return ANIM_RUNSPIRITLANCE;
			case ITEM_STARGAZE:			return ANIM_RUNSTARGAZE;
		}
		return ANIM_RUN;
	}
}


int PlayerAnims::GetStandAnim(CPlayerObj *pPlayer, bool bCrouch, int nPart)
{
	if(!s_AnimTables[pPlayer->GetCharacter()].GetIndices(nPart))
		return NUM_ANIMS;

	if(!pPlayer->m_pWeapon)
		return (bCrouch == true) ? ANIM_CROUCH : ANIM_STAND;

	int nWeapon = pPlayer->m_pWeapon->GetID();
	if(bCrouch == true)
	{
		switch(nWeapon)
		{
			case ITEM_THORNBLADE:		return ANIM_CROUCHTHORNBLADE;
			case ITEM_BEASTCLAWS:		return ANIM_CROUCHBEASTCLAWS;
			case ITEM_TWISTER:			return ANIM_CROUCHTWISTER;
			case ITEM_PUNISHER:			return ANIM_CROUCHPUNISHER;
			case ITEM_SCOURGE:			return ANIM_CROUCHSCOURGE;
			case ITEM_ZEROCANNON:		return ANIM_CROUCHZEROCANNON;
			case ITEM_MAGMACANNON:		return ANIM_CROUCHMAGMACANNON;
			case ITEM_WINDBLADE:		return ANIM_CROUCHWINDBLADE;
			case ITEM_DRACO:			return ANIM_CROUCHDRACO;
			case ITEM_GALAXION:			return ANIM_CROUCHGALAXION;
			case ITEM_SPIRITLANCE:		return ANIM_CROUCHSPIRITLANCE;
			case ITEM_STARGAZE:			return ANIM_CROUCHSTARGAZE;
		}
		return ANIM_CROUCH;
	}
	else
	{
		switch(nWeapon)
		{
			case ITEM_THORNBLADE:		return ANIM_STANDTHORNBLADE;
			case ITEM_BEASTCLAWS:		return ANIM_STANDBEASTCLAWS;
			case ITEM_TWISTER:			return ANIM_STANDTWISTER;
			case ITEM_PUNISHER:			return ANIM_STANDPUNISHER;
			case ITEM_SCOURGE:			return ANIM_STANDSCOURGE;
			case ITEM_ZEROCANNON:		return ANIM_STANDZEROCANNON;
			case ITEM_MAGMACANNON:		return ANIM_STANDMAGMACANNON;
			case ITEM_WINDBLADE:		return ANIM_STANDWINDBLADE;
			case ITEM_DRACO:			return ANIM_STANDDRACO;
			case ITEM_GALAXION:			return ANIM_STANDGALAXION;
			case ITEM_SPIRITLANCE:		return ANIM_STANDSPIRITLANCE;
			case ITEM_STARGAZE:			return ANIM_STANDSTARGAZE;
		}
		return ANIM_STAND;
	}
}


void PlayerAnims::GetAnims(CPlayerObj *pPlayer, int *pBody, int *pTorso, int nUnused1, bool *pLoop)
{
	if(pPlayer->m_dwMoveFlags & MOVE_DIRECTIONS)
	{
		if(pPlayer->m_dwMoveFlags & MOVE_WALK)
		{
			if(pPlayer->m_bCrouch == true)
			{
				*pBody = GetWalkAnim(pPlayer, true, ANIMPART_BODY);
				if(pPlayer->m_dwMoveFlags & MOVE_ATTACK)
					*pTorso = GetWalkAttackAnim(pPlayer, true, ANIMPART_TORSO);
				else
					*pTorso = GetWalkAnim(pPlayer, true, ANIMPART_TORSO);
			}
			else
			{
				*pBody = GetWalkAnim(pPlayer, false, ANIMPART_BODY);
				if(pPlayer->m_dwMoveFlags & MOVE_ATTACK)
					*pTorso = GetWalkAttackAnim(pPlayer, false, ANIMPART_TORSO);
				else
					*pTorso = GetWalkAnim(pPlayer, false, ANIMPART_TORSO);
			}
		}
		else
		{
			if(pPlayer->m_bCrouch == true)
			{
				*pBody = GetRunAnim(pPlayer, true, ANIMPART_BODY);
				if(pPlayer->m_dwMoveFlags & MOVE_ATTACK)
					*pTorso = GetRunAttackAnim(pPlayer, true, ANIMPART_TORSO);
				else
					*pTorso = GetRunAnim(pPlayer, true, ANIMPART_TORSO);
			}
			else
			{
				*pBody = GetRunAnim(pPlayer, false, ANIMPART_BODY);
				if(pPlayer->m_dwMoveFlags & MOVE_ATTACK)
					*pTorso = GetRunAttackAnim(pPlayer, false, ANIMPART_TORSO);
				else
					*pTorso = GetRunAnim(pPlayer, false, ANIMPART_TORSO);
			}
		}
	}
	else
	{
		if(pPlayer->m_bCrouch == true)
		{
			*pBody = GetStandAnim(pPlayer, true, ANIMPART_BODY);
			if(pPlayer->m_dwMoveFlags & MOVE_ATTACK)
				*pTorso = GetStandAttackAnim(pPlayer, true, ANIMPART_TORSO);
			else
				*pTorso = GetStandAnim(pPlayer, true, ANIMPART_TORSO);
		}
		else
		{
			*pBody = GetStandAnim(pPlayer, false, ANIMPART_BODY);
			if(pPlayer->m_dwMoveFlags & MOVE_ATTACK)
				*pTorso = GetStandAttackAnim(pPlayer, false, ANIMPART_TORSO);
			else
				*pTorso = GetStandAnim(pPlayer, false, ANIMPART_TORSO);
		}
	}
}


void PlayerAnims::GetDeathAnims(CPlayerObj *pPlayer, int *pBody, int *pTorso)
{
	*pTorso = *pBody = RandomInt(ANIM_DEATHA, ANIM_DEATHE);
}


void PlayerAnims::PlayBodyIndex(CPlayerObj *pPlayer, DDWORD nIndex, bool bLoop, bool bForce)
{
	g_pServerDE->SetModelLooping(pPlayer->m_hObject, bLoop);

	if((m_nBody != nIndex && nIndex != ANIM_INVALID) || bForce == true || m_nBody == ANIM_INVALID)
	{
		g_pServerDE->SetModelAnimation(pPlayer->m_hObject, nIndex);
		if(pPlayer->m_bCrouch == false)
			g_pServerDE->SetObjectDims(pPlayer->m_hObject, &g_vPlayerNegDims, &g_vPlayerDims);
		else
			g_pServerDE->SetObjectDims(pPlayer->m_hObject, &g_vPlayerNegDims, &g_vPlayerCrouchDims);
		m_nBody = nIndex;
	}
}


void PlayerAnims::PlayBody(CPlayerObj *pPlayer, int nAnim, bool bLoop, bool bForce)
{
	PlayBodyIndex(pPlayer, s_AnimTables[pPlayer->GetCharacter()].m_BodyIndices[nAnim], bLoop, bForce);
}


void PlayerAnims::PlayTorso(CPlayerObj *pPlayer, int nAnim, bool bLoop, bool bForce, bool bUnknown)
{
	if(pPlayer->m_bStart == true)
		return;

	DDWORD nIndex = s_AnimTables[pPlayer->GetCharacter()].m_TorsoIndices[nAnim];
	if(nIndex == ANIM_INVALID)
		return;

	bool bAttack = (pPlayer->m_dwMoveFlags & MOVE_ATTACK) != 0;
	if(!bAttack && nIndex == m_nTorso && !bForce && !bUnknown)
		return;

	float fTime = g_pServerDE->GetTime();
	if(fTime < m_fTorsoEnd && !bForce)
		return;

	LMessage *pMsg;
	g_pCommonLT->CreateMessage(pMsg);
	DBYTE nId = (DBYTE)g_pServerDE->GetClientID(pPlayer->m_hClient);
	pMsg->WriteByte(nId);

	// The high bits: 0x8000 loop, 0x4000 play it again, 0x2000 attack.
	DDWORD dwData;
	if(bAttack == true)
	{
		m_fTorsoEnd = s_AnimTables[pPlayer->GetCharacter()].m_TorsoTimes[nAnim] + fTime + (1.0f/15.0f);
		dwData = nIndex | 0x6000;
	}
	else
	{
		dwData = (bLoop == true) ? (nIndex | 0x8000) : (nIndex & 0x7fff);
		if(bUnknown == true)
			dwData |= 0x4000;
	}

	pMsg->WriteWord((D_WORD)dwData);
	g_pServerDE->SendToClient(*pMsg, MID_PLAYER_TORSO_ANIM, 0, 2);
	pMsg->Release();
	m_nTorso = nIndex;
}


int PlayerAnims::FindAnim(CPlayerObj *pPlayer, char *pName, int nPart)
{
	char **ppNames = s_AnimTables[pPlayer->GetCharacter()].GetNames(nPart);

	for(int i=0; i < NUM_ANIMS; i++, ppNames++)
	{
		if(ppNames && stricmp(*ppNames, pName) == 0)
			return i;
	}

	return NUM_ANIMS;
}
