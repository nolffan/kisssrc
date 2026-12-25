// BossBlackwell.cpp -- the controller of the boss Blackwell and its nodes.
//
// object.lto 0x10013a80 to 0x10014330. The names are ours, but for the names
// of the classes and of the properties. The code of CBossCharacterBlackwell
// (0x10014330 to 0x10017700) is not written yet.

#include "BossBlackwell.h"
#include "ObjectCreate.h"
#include "PropReader.h"
#include "SaveLoad.h"


BEGIN_CLASS(CBossControllerBlackwell)
	ADD_VECTORPROP_VAL_FLAG(blackwell_start, 0.0f, 0.0f, 0.0f, 0x4000)
	ADD_ROTATIONPROP_FLAG(blackwell_facing, 0)
	ADD_STRINGPROP_FLAG(ending_cin_obj, "", 0)
	ADD_VECTORPROP_VAL_FLAG(battle_start_pos, 0.0f, 0.0f, 0.0f, 0)
	ADD_VECTORPROP_VAL_FLAG(center_ring_pos, 0.0f, 0.0f, 0.0f, 0)
END_CLASS_DEFAULT_FLAGS(CBossControllerBlackwell, CBossController, NULL, NULL, 0)

IMPLEMENT_GAMECLASS(CBossControllerBlackwell)


CBossControllerBlackwell::CBossControllerBlackwell()
{
	m_bStarted = 0;
}


CBossControllerBlackwell::~CBossControllerBlackwell()
{
}


void CBossControllerBlackwell::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBossController::PreCreate(pCreate, nType);
}


void CBossControllerBlackwell::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);

	if(nType == 1)
	{
		PropReader props;
		DVector vStart;

		props.GetVector(&vStart, "blackwell_start");
		props.GetVector(&m_vCenterRing, "center_ring_pos");
		m_fStartY = vStart.y;

		DRotation rFacing;
		ROT_INIT(rFacing);
		props.GetRotation(&rFacing, "blackwell_facing");
		CBossCharacterBlackwell *pCharacter = CBossCharacterBlackwell::Spawn(&vStart, &rFacing, false, this);
		if(pCharacter)
			m_hCharacter.Set(pCharacter->m_hObject);
		props.GetVector(&m_vBattleStart, "battle_start_pos");
	}
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


void CBossControllerBlackwell::Update()
{
	g_pServerDE->SetNextUpdate(m_hObject, 0.001f);
}


// The scripts of the level send the commands.
void CBossControllerBlackwell::OnCommand(char *pCommand)
{
	if(m_hCharacter.m_hObject)
	{
		CBossCharacterBlackwell *pCharacter = CBossCharacterBlackwell::FromHandle(m_hCharacter.m_hObject);
		if(pCharacter)
		{
			if(stricmp(pCommand, "start") == 0 && !m_bStarted)
			{
				pCharacter->SetGoal(&m_vBattleStart);
				pCharacter->Start();
				m_bStarted = 1;
			}
			if(stricmp(pCommand, "stage_done") == 0)
				pCharacter->OnStageDone();
			if(stricmp(pCommand, "anim_appear") == 0)
				pCharacter->PlayAnim(8);
			if(stricmp(pCommand, "anim_summon") == 0)
				pCharacter->PlayAnim(9);
			if(stricmp(pCommand, "anim_summon_clones") == 0)
				pCharacter->PlayAnim(10);
		}
	}
}


void CBossControllerBlackwell::GetCenterPos(DVector *pPos)
{
	*pPos = m_vCenterRing;
}


void CBossControllerBlackwell::SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam)
{
	CBossController::SaveObject(hWrite, dwParam);

	SaveFloat(hWrite, m_fStartY);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vBattleStart);
	g_pServerDE->WriteToMessageDWord(hWrite, m_bStarted);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hCharacter);
}


void CBossControllerBlackwell::LoadObject(HMESSAGEREAD hRead, DDWORD dwParam)
{
	CBossController::LoadObject(hRead, dwParam);

	m_fStartY = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vBattleStart);
	m_bStarted = g_pServerDE->ReadFromMessageDWord(hRead);

	HOBJECT hObject = 0;
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hObject);
	m_hCharacter.Set(hObject);
}


BEGIN_CLASS(blackwellNode_t)
	PropDef_t("Double Spawn Node", PT_BOOL, DVector(0.0f, 0.0f, 0.0f), 0.0f, "", 0),
END_CLASS_DEFAULT_FLAGS(blackwellNode_t, CBossNode, NULL, NULL, CF_ALWAYSLOAD)


blackwellNode_t::blackwellNode_t(DBYTE nType) : CBossNode(nType)
{
}


blackwellNode_t::~blackwellNode_t()
{
}


void blackwellNode_t::PreCreate(ObjectCreate *pCreate, int nType)
{
	CBossNode::PreCreate(pCreate, nType);

	if(nType == 1)
	{
		PropReader props;
		props.GetBool(&m_bDoubleSpawn, "Double Spawn Node");
	}
}
