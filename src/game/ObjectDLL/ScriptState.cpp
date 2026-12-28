// ScriptState.cpp -- the script that a monster runs. (The names are ours.)
//
// object.lto 0x10097a60 to 0x1009a300.

#include <math.h>
#include <string.h>
#include "BaseMonster.h"
#include "CharMgr.h"
#include "ObjectFlags.h"
#include "ObjectGroup.h"
#include "Random.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "ScriptMgr.h"
#include "ScriptState.h"
#include "Sound.h"

// The constant is 0x3c8efa36.
#define SCRIPT_RAD(a)	((a) * 0.0174532942f)


ScriptState::ScriptState()
{
	m_pMonster = 0;
	m_pScript = 0;
	m_pScriptLine = 0;
	m_hSavedEnemy = 0;
	m_hAttacker.Clear();
	m_hTarget.Clear();
	m_nSightedLine = LINE_DISABLE;
	m_nOutOfRangeLine = LINE_DISABLE;
	m_nTimerLine = LINE_DISABLE;
	m_nDamageLine = LINE_DISABLE;
	m_fTimeOut = 999.0f;
	m_bFacePos = false;
	m_bFaceMoveDir = true;
	VEC_INIT(m_vFacePos);
	VEC_INIT(m_vMovePos);
	m_bStopOnEnemySighted = false;
	m_bStopOnDamage = true;
	m_bWalk = true;
	m_bLoopAnim = true;
	m_bAmbientSounds = false;
	m_bIgnoreAlertNear = true;
	m_bIgnoreAlertGroup = true;
	m_bStopWhenGoalReached = true;
	m_bCanBeMoved = false;
	m_fReachedGoalDist = 32.0f;
	m_nTargetType = TARGET_PLAYER;
	m_TargetName[0] = 0;
	m_fCheckInterval = 0.5f;
	m_fNextCheck = 0.0f;
	m_bDamaged = false;
	m_fTimerEnd = 0.0f;
	m_LoadName[0] = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptState::IsInRange   [0x10097b70]
//
//	PURPOSE:	Gives the distance to an object, and if the monster can see so far.
// ----------------------------------------------------------------------- //

bool ScriptState::IsInRange(HOBJECT hObject, float *pDist)
{
	if(hObject)
	{
		DVector vPos;
		g_pServerDE->GetObjectPos(hObject, &vPos);
		*pDist = (vPos - m_pMonster->m_vPos).Mag();
		if(*pDist <= m_pMonster->m_fSightRange)
			return true;
	}
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptState::IsAlive   [0x10097bf0]
//
//	PURPOSE:	An object that is not a player and not a monster is always alive.
// ----------------------------------------------------------------------- //

bool ScriptState::IsAlive(HOBJECT hObject)
{
	if(!hObject)
		return false;

	CPlayerObj *pPlayer = CPlayerObj::Get(hObject);
	if(pPlayer)
		return pPlayer->m_nState == 1;

	CBaseMonster *pMonster = CBaseMonster::Get(hObject);
	if(pMonster)
		return !pMonster->Unknown24();
	return true;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptState::FindPlayer   [0x10097c60]
//
//	PURPOSE:	Gives the nearest player.
// ----------------------------------------------------------------------- //

HOBJECT ScriptState::FindPlayer()
{
	float fDist;
	HOBJECT hBest = 0;
	float fBest = m_pMonster->m_fMaxRange;

	for(HOBJECT hObject=g_pCharMgr->GetFirst(0); hObject; hObject=g_pCharMgr->GetNext(0))
	{
		if(IsAlive(hObject) && IsInRange(hObject, &fDist) == true && fDist < fBest)
		{
			CPlayerObj *pPlayer = CPlayerObj::Get(hObject);
			if(!pPlayer->m_Unknown140 && pPlayer->m_nState == 1)
			{
				hBest = hObject;
				fBest = fDist;
			}
		}
	}
	if(hBest)
		return hBest;
	return 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptState::FindInGroup   [0x10097d10]
//
//	PURPOSE:	Gives the nearest object of a group that the monster can see.
// ----------------------------------------------------------------------- //

HOBJECT ScriptState::FindInGroup()
{
	ObjectGroup *pGroup = g_pObjectGroupMgr->FindGroup(m_TargetName);
	if(!pGroup)
		return 0;

	float fDist;
	HOBJECT hBest = 0;
	float fBest = m_pMonster->m_fMaxRange;
	for(HOBJECT hObject=pGroup->GetFirst(); hObject; hObject=pGroup->GetNext())
	{
		if(IsAlive(hObject) && IsInRange(hObject, &fDist) == true && fDist < fBest)
		{
			if(m_pMonster->CanSeeObject(hObject, true) != -1.0f)
			{
				fBest = fDist;
				hBest = hObject;
			}
		}
	}
	if(hBest)
		return hBest;
	return 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptState::FindTarget   [0x10097e00]
// ----------------------------------------------------------------------- //

HOBJECT ScriptState::FindTarget()
{
	if(m_nTargetType == TARGET_PLAYER)
		return FindPlayer();
	if(m_nTargetType == TARGET_GROUP)
		return FindInGroup();
	if(m_nTargetType == TARGET_OBJECT)
	{
		ObjectList *pList = g_pServerDE->FindNamedObjects(m_TargetName);
		if(pList)
		{
			if(pList->m_nInList && pList->m_pFirstLink)
			{
				HOBJECT hObject = pList->m_pFirstLink->m_hObject;
				g_pServerDE->RelinquishList(pList);
				return hObject;
			}
			g_pServerDE->RelinquishList(pList);
		}
	}
	return 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptState::MoveToGoal   [0x10097e70]
//
//	PURPOSE:	Moves to m_vMovePos. Gives true if the monster is there.
// ----------------------------------------------------------------------- //

bool ScriptState::MoveToGoal()
{
	bool bFly;
	if((m_pMonster->m_dwFlags & AIF_FLY) || !(GetFlags(m_pMonster->m_hObject) & FLAG_GRAVITY))
		bFly = true;
	else
		bFly = false;

	if(m_pMonster->m_fTime >= m_pMonster->m_fNextGround)
	{
		m_pMonster->CheckGround();
		m_pMonster->m_fNextGround = m_pMonster->m_fGroundInterval + m_pMonster->m_fTime;
	}

	DVector vDir, vVel, vOldVel;
	if(m_bFaceMoveDir == true)
	{
		g_pServerDE->GetVelocity(m_pMonster->m_hObject, &vDir);
		float fMag = VEC_MAG(vDir);
		if(fMag > 0.1f)
		{
			fMag = 1.0f / fMag;
			VEC_MULSCALAR(vDir, vDir, fMag);
			m_pMonster->TurnToDir(vDir);
		}
	}
	else if(m_bFacePos == true)
		m_pMonster->TurnToPoint(m_vFacePos);

	float fSpeed = m_pMonster->m_fWalkSpeed;
	if(!m_bWalk)
		fSpeed = m_pMonster->m_fRunSpeed;

	if(m_pMonster->m_bOnGround != true && bFly != true)
	{
		StopMoving();
		return false;
	}

	VEC_SUB(vDir, m_vMovePos, m_pMonster->m_vPos);
	if(!bFly)
		vDir.y = 0.0f;
	float fDist = VEC_MAG(vDir);
	float fInv = 1.0f / fDist;
	VEC_MULSCALAR(vDir, vDir, fInv);
	if(fDist < m_fReachedGoalDist)
	{
		if(m_bStopWhenGoalReached == true)
			StopMoving();
		return true;
	}

	g_pPhysicsLT->GetVelocity(m_pMonster->m_hObject, &vOldVel);
	VEC_MULSCALAR(vVel, vDir, fSpeed);
	if(!bFly)
		vVel.y = vOldVel.y;
	g_pPhysicsLT->SetVelocity(m_pMonster->m_hObject, &vVel);
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptState::StopMoving   [0x100980c0]
// ----------------------------------------------------------------------- //

void ScriptState::StopMoving()
{
	DVector vVel;
	g_pPhysicsLT->GetVelocity(m_pMonster->m_hObject, &vVel);
	vVel.x = 0.0f;
	vVel.z = 0.0f;
	DDWORD dwFlags = GetFlags(m_pMonster->m_hObject);
	if((m_pMonster->m_dwFlags & AIF_FLY) || !(dwFlags & FLAG_GRAVITY))
		vVel.y = 0.0f;
	g_pPhysicsLT->SetVelocity(m_pMonster->m_hObject, &vVel);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptState::IsTargetVisible   [0x10098140]
// ----------------------------------------------------------------------- //

bool ScriptState::IsTargetVisible()
{
	if(!m_hTarget)
		return false;

	float fDist;
	DVector vPos;
	bool bAlive = IsAlive(m_hTarget);
	bool bInRange = IsInRange(m_hTarget, &fDist);
	g_pServerDE->GetObjectPos(m_hTarget, &vPos);
	bool bVisible = m_pMonster->CanSeePoint(m_hTarget, vPos) != -1.0f;
	return bAlive && bInRange && bVisible;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptState::CheckTarget   [0x100981f0]
//
//	PURPOSE:	Forgets the target if it is dead, too far, or not visible for 2 seconds.
// ----------------------------------------------------------------------- //

void ScriptState::CheckTarget()
{
	float fDist;
	DVector vPos;
	bool bAlive = IsAlive(m_hTarget);
	bool bInRange = IsInRange(m_hTarget, &fDist);
	bool bLost = false;
	bool bVisible;

	g_pServerDE->GetObjectPos(m_hTarget, &vPos);
	if(m_pMonster->CanSeePoint(m_hTarget, vPos) != -1.0f)
	{
		bVisible = true;
		m_fLastSeen = m_pMonster->m_fTime;
	}
	else
	{
		bVisible = false;
		if(m_pMonster->m_fTime - m_fLastSeen > 2.0f)
			bLost = true;
	}

	if(m_nTargetType == TARGET_PLAYER)
	{
		if(!bAlive)
			m_hTarget.Clear();
		if(!bInRange && !bVisible)
			m_hTarget.Clear();
		if(bLost == true)
			m_hTarget.Clear();
	}
	else if(m_nTargetType == TARGET_GROUP)
	{
		if(!bAlive)
			m_hTarget.Clear();
		if(bInRange == true)
		{
			if(bVisible)
				return;
			m_hTarget.Clear();
			if(bLost == true)
				m_hTarget.Clear();
		}
		else if(bInRange)
		{
			if(bVisible)
				return;
			if(bLost == true)
				m_hTarget.Clear();
		}
		else
			m_hTarget.Clear();
	}
	else if(!bInRange)
		m_hTarget.Clear();
}


void ScriptState::UpdateTarget()
{
	m_hTarget.Set(FindTarget());
	if(m_hTarget)
		m_fLastSeen = m_pMonster->m_fTime;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptState::CheckEnemies   [0x100983a0]
//
//	PURPOSE:	Looks for a target, or checks the target. Can go to a different line.
// ----------------------------------------------------------------------- //

void ScriptState::CheckEnemies(bool bNow)
{
	if(m_pMonster->m_fTime > m_fNextCheck || bNow == true)
	{
		if(m_hTarget)
		{
			CheckTarget();
			if(!m_hTarget && m_nOutOfRangeLine != LINE_BAD && m_nOutOfRangeLine != LINE_DISABLE)
			{
				m_nLine = m_nOutOfRangeLine;
				m_nOutOfRangeLine = LINE_DISABLE;
				DebugPrintf("===>>> Jumped OnEnemyOutOfRange to line %i <<<===", m_nLine);
				RunLines();
			}
		}
		else
		{
			UpdateTarget();
			if(m_hTarget && m_nSightedLine != LINE_BAD && m_nSightedLine != LINE_DISABLE)
			{
				m_nLine = m_nSightedLine;
				m_nSightedLine = LINE_DISABLE;
				DebugPrintf("===>>> Jumped OnEnemySighted to line %i <<<===", m_nLine);
				RunLines();
			}
		}
		m_fNextCheck = m_fCheckInterval + m_pMonster->m_fTime;
	}
}


void ScriptState::CheckTimer()
{
	if(m_nTimerLine != LINE_BAD && m_nTimerLine != LINE_DISABLE && m_pMonster->m_fTime > m_fTimerEnd)
	{
		m_nLine = m_nTimerLine;
		m_nTimerLine = LINE_DISABLE;
		DebugPrintf("===>>> Jumped OnTimerExpired to line %i <<<===", m_nLine);
		RunLines();
	}
}


void ScriptState::CheckDamage()
{
	if(m_bDamaged == true && m_nDamageLine != LINE_BAD && m_nDamageLine != LINE_DISABLE)
	{
		m_nLine = m_nDamageLine;
		m_nDamageLine = LINE_DISABLE;
		DebugPrintf("===>>> Jumped OnDamage to line %i <<<===", m_nLine);
		RunLines();
	}
	m_bDamaged = false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptState::Think   [0x100984e0]
//
//	PURPOSE:	Looks if the command is complete. Then runs the next lines.
// ----------------------------------------------------------------------- //

void ScriptState::Think()
{
	if(!m_pScriptLine || !m_pScript)
		return;

	CheckEnemies(false);
	CheckTimer();
	CheckDamage();
	if(m_bAmbientSounds == true)
		m_pMonster->UpdateAmbientSound();

	if(m_pMonster->m_fTime >= m_fEndTime)
	{
		RunLines();
		return;
	}

	switch(m_nCommand)
	{
		case CMD_TURN_TO_POS:
		case CMD_TURN_TO_TARGET:
			if(m_nCommand == CMD_TURN_TO_TARGET)
			{
				if(!m_hTarget)
				{
					RunLines();
					return;
				}
				g_pServerDE->GetObjectPos(m_hTarget, &m_vFacePos);
			}
			if(m_pMonster->TurnToPoint(m_vFacePos) == true)
				RunLines();
			break;

		case CMD_TURN_TO_ANGLE:
			{
				DVector vDir;
				vDir.x = (float)sin(m_fTurnAngle) * 32.0f;
				vDir.z = (float)cos(m_fTurnAngle) * 32.0f;
				m_vFacePos.x = vDir.x + m_pMonster->m_vPos.x;
				m_vFacePos.y = m_pMonster->m_vPos.y;
				m_vFacePos.z = vDir.z + m_pMonster->m_vPos.z;
				if(m_pMonster->TurnToPoint(m_vFacePos) == true)
					RunLines();
			}
			break;

		case CMD_MOVE_TO_POS:
			if(MoveToGoal() == true)
				RunLines();
			break;

		case CMD_RANGED_ATTACK_TARGET:
		case CMD_MELEE_ATTACK_TARGET:
			if(m_pMonster->CanAttack())
			{
				m_pMonster->m_bRestartAnim = true;
				RunLines();
			}
			break;
	}
}


void ScriptState::Update()
{
	if(m_pMonster->m_fTime >= m_pMonster->m_fNextThink)
		Think();
	if(m_pMonster->m_fTime >= m_pMonster->m_fNextMove)
		Move();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptState::GetGotoLine   [0x100986e0]
// ----------------------------------------------------------------------- //

bool ScriptState::GetGotoLine(ScriptLine *pLine, int *pnLine)
{
	int nLine = ((ScriptLineInt*)pLine)->m_nVal[0];

	if(nLine == LINE_BAD)
	{
		PrintAll("Bad label name, couldn't GOTO!");
		*pnLine = LINE_BAD;
		return false;
	}
	if(nLine < m_pScript->m_Lines.m_nItems)
	{
		*pnLine = nLine;
		return true;
	}
	PrintAll("Bad line number, couldn't GOTO!");
	*pnLine = LINE_BAD;
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptState::RunLine   [0x10098740]
//
//	PURPOSE:	Starts a command.
// ----------------------------------------------------------------------- //

int ScriptState::RunLine(ScriptLine *pLine)
{
	int nLine;

	if(!pLine)
		return 0;

	m_nCommand = pLine->m_nCommand;
	m_fStartTime = g_pServerDE->GetTime();
	m_fEndTime = m_fStartTime + m_fTimeOut;

	switch(pLine->m_nCommand)
	{
		case CMD_ABORT_ON_DAMAGE:
			m_bStopOnDamage = ((ScriptLineBool*)pLine)->m_bVal[0];
			DebugPrintf("AbortOnDamage %s", (m_bStopOnDamage == 1) ? "TRUE" : "FALSE");
			break;

		case CMD_SIGHT_RANGE:
			m_pMonster->m_fSightRange = ((ScriptLineFloat*)pLine)->m_fVal[0];
			DebugPrintf("SightRange %.2f", ((ScriptLineFloat*)pLine)->m_fVal[0]);
			break;

		case CMD_TIME_OUT:
			m_fTimeOut = ((ScriptLineFloat*)pLine)->m_fVal[0];
			DebugPrintf("TimeOut %.2f", m_fTimeOut);
			break;

		case CMD_FACE_POS:
			m_pMonster->m_fTurnTime = m_pMonster->m_fTime;
			m_bFacePos = true;
			m_bFaceMoveDir = false;
			VEC_COPY(m_vFacePos, ((ScriptLineVector*)pLine)->m_vVal);
			DebugPrintf("FacePos (%.2f %.2f %.2f)", m_vFacePos.x, m_vFacePos.y, m_vFacePos.z);
			break;

		case CMD_FACE_MOVE_DIR:
			m_pMonster->m_fTurnTime = m_pMonster->m_fTime;
			m_bFacePos = false;
			m_bFaceMoveDir = true;
			DebugPrintf("FaceMoveDir %s", "TRUE");
			break;

		case CMD_REACHED_GOAL_DIST:
			m_fReachedGoalDist = ((ScriptLineFloat*)pLine)->m_fVal[0];
			DebugPrintf("ReachedGoalDist %.2f", m_fReachedGoalDist);
			break;

		case CMD_WAIT:
			m_fEndTime = ((ScriptLineFloat*)pLine)->m_fVal[0] + m_fStartTime;
			DebugPrintf("Wait %.2f", ((ScriptLineFloat*)pLine)->m_fVal[0]);
			break;

		case CMD_ABORT_ON_ENEMY_SIGHTED:
			m_bStopOnEnemySighted = ((ScriptLineBool*)pLine)->m_bVal[0];
			DebugPrintf("AbortOnEnemySighted %s", (m_bStopOnEnemySighted == 1) ? "TRUE" : "FALSE");
			break;

		case CMD_WALK:
			m_bWalk = true;
			DebugPrintf("Walk");
			break;

		case CMD_RUN:
			m_bWalk = false;
			DebugPrintf("Run");
			break;

		case CMD_TURN_TO_POS:
			m_pMonster->m_fTurnTime = m_pMonster->m_fTime;
			VEC_COPY(m_vFacePos, ((ScriptLineVector*)pLine)->m_vVal);
			DebugPrintf("TurnToPos (%.2f %.2f %.2f)", m_vFacePos.x, m_vFacePos.y, m_vFacePos.z);
			break;

		case CMD_TURN_TO_ANGLE:
			m_pMonster->m_fTurnTime = m_pMonster->m_fTime;
			m_fTurnAngle = SCRIPT_RAD(((ScriptLineFloat*)pLine)->m_fVal[0]);
			DebugPrintf("TurnToAngle %.2f degrees, %.2f radians", ((ScriptLineFloat*)pLine)->m_fVal[0], m_fTurnAngle);
			break;

		case CMD_MOVE_TO_POS:
			VEC_COPY(m_vMovePos, ((ScriptLineVector*)pLine)->m_vVal);
			DebugPrintf("MoveToPos (%.2f %.2f %.2f)", m_vMovePos.x, m_vMovePos.y, m_vMovePos.z);
			break;

		case CMD_LOOP_ANIM:
			*(DBYTE*)&m_bLoopAnim = ((ScriptLineBool*)pLine)->m_bVal[0];
			DebugPrintf("LoopAnim %s", (m_bLoopAnim == 1) ? "TRUE" : "FALSE");
			break;

		case CMD_START_ANIM:
			m_pMonster->SetAnim(((ScriptLineString*)pLine)->m_Val, m_bLoopAnim);
			DebugPrintf("StartAnim %s", ((ScriptLineString*)pLine)->m_Val);
			break;

		case CMD_YAW_RATE:
			m_pMonster->m_vTurnRate.y = SCRIPT_RAD(((ScriptLineFloat*)pLine)->m_fVal[0]);
			DebugPrintf("YawRate %.2f", m_pMonster->m_vTurnRate.y);
			break;

		case CMD_WALK_SPEED:
			m_pMonster->m_fWalkSpeed = ((ScriptLineFloat*)pLine)->m_fVal[0];
			DebugPrintf("WalkSpeed %.2f", m_pMonster->m_fWalkSpeed);
			break;

		case CMD_RUN_SPEED:
			m_pMonster->m_fRunSpeed = ((ScriptLineFloat*)pLine)->m_fVal[0];
			DebugPrintf("RunSpeed %.2f", m_pMonster->m_fRunSpeed);
			break;

		case CMD_GOTO:
			if(GetGotoLine(pLine, &nLine) == true)
			{
				m_nLine = nLine - 1;
				DebugPrintf("===>>> Goto line %i <<<===", nLine);
			}
			break;

		case CMD_GRAVITY:
			{
				DBYTE bGravity = ((ScriptLineBool*)pLine)->m_bVal[0];
				DDWORD dwFlags = g_pServerDE->GetObjectFlags(m_pMonster->m_hObject);
				if(bGravity == 1)
					dwFlags |= FLAG_GRAVITY;
				else
					dwFlags &= ~FLAG_GRAVITY;
				g_pServerDE->SetObjectFlags(m_pMonster->m_hObject, dwFlags);
				DebugPrintf("Gravity %s", (bGravity == 1) ? "TRUE" : "FALSE");
			}
			break;

		case CMD_JUMP:
		{
			DVector vVel;
			g_pServerDE->GetVelocity(m_pMonster->m_hObject, &vVel);
			vVel.y += ((ScriptLineFloat*)pLine)->m_fVal[0];
			g_pServerDE->SetVelocity(m_pMonster->m_hObject, &vVel);
			DebugPrintf("Jump %.2f", ((ScriptLineFloat*)pLine)->m_fVal[0]);
		}
			break;

		case CMD_FIELD_OF_VIEW:
			m_pMonster->m_fSightCos = (float)cos(MATH_DEGREES_TO_RADIANS(((ScriptLineFloat*)pLine)->m_fVal[0]) * 0.5f);
			DebugPrintf("FieldOfView %.2f", ((ScriptLineFloat*)pLine)->m_fVal[0]);
			break;

		case CMD_ALERT_GROUP:
			m_pMonster->m_bAlertGroup = ((ScriptLineBool*)pLine)->m_bVal[0];
			DebugPrintf("AlertGroup %s", (((ScriptLineBool*)pLine)->m_bVal[0] == 1) ? "TRUE" : "FALSE");
			break;

		case CMD_GROUP_ALERT_RANGE:
			m_pMonster->m_fGroupAlertRange = ((ScriptLineFloat*)pLine)->m_fVal[0];
			DebugPrintf("GroupAlertRange %.2f", ((ScriptLineFloat*)pLine)->m_fVal[0]);
			break;

		case CMD_ALERT_NEAR:
			m_pMonster->m_bAlertNear = ((ScriptLineBool*)pLine)->m_bVal[0];
			DebugPrintf("AlertNear %s", (((ScriptLineBool*)pLine)->m_bVal[0] == 1) ? "TRUE" : "FALSE");
			break;

		case CMD_NEAR_ALERT_RANGE:
			m_pMonster->m_fNearAlertRange = ((ScriptLineFloat*)pLine)->m_fVal[0];
			DebugPrintf("NearAlertRange %.2f", ((ScriptLineFloat*)pLine)->m_fVal[0]);
			break;

		case CMD_AMBIENT_SOUNDS:
			m_bAmbientSounds = ((ScriptLineBool*)pLine)->m_bVal[0];
			DebugPrintf("AmbientSounds %s", (((ScriptLineBool*)pLine)->m_bVal[0] == 1) ? "TRUE" : "FALSE");
			break;

		case CMD_PLAY_SOUND:
		{
			SoundInfo sound;
			sound.Play3D(((ScriptLineString*)pLine)->m_Val, &m_pMonster->m_vPos, 0, 1, 0);
			DebugPrintf("PlaySound %s", ((ScriptLineString*)pLine)->m_Val);
		}
			break;

		case CMD_IGNORE_ALERT_NEAR:
			m_bIgnoreAlertNear = ((ScriptLineBool*)pLine)->m_bVal[0];
			DebugPrintf("IgnoreAlertNear %s", (((ScriptLineBool*)pLine)->m_bVal[0] == 1) ? "TRUE" : "FALSE");
			break;

		case CMD_IGNORE_ALERT_GROUP:
			m_bIgnoreAlertGroup = ((ScriptLineBool*)pLine)->m_bVal[0];
			DebugPrintf("IgnoreAlertGroup %s", (((ScriptLineBool*)pLine)->m_bVal[0] == 1) ? "TRUE" : "FALSE");
			break;

		case CMD_STOP_WHEN_GOAL_REACHED:
			m_bStopWhenGoalReached = ((ScriptLineBool*)pLine)->m_bVal[0];
			DebugPrintf("StopWhenGoalReached %s", (((ScriptLineBool*)pLine)->m_bVal[0] == 1) ? "TRUE" : "FALSE");
			break;

		case CMD_TARGET_OBJECT:
			strncpy(m_TargetName, ((ScriptLineString*)pLine)->m_Val, SCRIPTNAME_LEN-1);
			m_TargetName[SCRIPTNAME_LEN-1] = 0;
			m_nTargetType = TARGET_OBJECT;
			m_hTarget.Clear();
			CheckEnemies(true);
			DebugPrintf("TargetObject %s", ((ScriptLineString*)pLine)->m_Val);
			break;

		case CMD_TARGET_PLAYER:
			m_TargetName[0] = 0;
			m_nTargetType = TARGET_PLAYER;
			m_hTarget.Clear();
			CheckEnemies(true);
			DebugPrintf("TargetPlayer");
			break;

		case CMD_TARGET_GROUP:
			strncpy(m_TargetName, ((ScriptLineString*)pLine)->m_Val, SCRIPTNAME_LEN-1);
			m_TargetName[SCRIPTNAME_LEN-1] = 0;
			m_nTargetType = TARGET_GROUP;
			m_hTarget.Clear();
			CheckEnemies(true);
			DebugPrintf("TargetGroup %s", ((ScriptLineString*)pLine)->m_Val);
			break;

		case CMD_IF_TARGET_VISIBLE_GOTO:
			if(GetGotoLine(pLine, &nLine) == true && IsTargetVisible() == true)
			{
				m_nLine = nLine - 1;
				DebugPrintf("If_TargetVisible_Goto line %i", nLine);
			}
			break;

		case CMD_IF_TARGET_NOT_VISIBLE_GOTO:
			if(GetGotoLine(pLine, &nLine) == true && IsTargetVisible() == false)
			{
				m_nLine = nLine - 1;
				DebugPrintf("If_TargetNOTVisible_Goto line %i", nLine);
			}
			break;

		case CMD_RANGED_ATTACK_TARGET:
			if(m_pMonster->CanShoot(m_hTarget))
			{
				m_pMonster->m_hEnemy.Set(m_hTarget);
				m_pMonster->Unknown53();
			}
			break;

		case CMD_MELEE_ATTACK_TARGET:
			if(m_pMonster->CanHit(m_hTarget))
			{
				m_pMonster->m_hEnemy.Set(m_hTarget);
				m_pMonster->Unknown54();
			}
			break;

		case CMD_ON_ENEMY_SIGHTED_GOTO:
			if(GetGotoLine(pLine, &m_nSightedLine) == true)
				DebugPrintf("OnEnemySighted_Goto line %i", m_nSightedLine);
			break;

		case CMD_ON_ENEMY_OUT_OF_RANGE_GOTO:
			if(GetGotoLine(pLine, &m_nOutOfRangeLine) == true)
				DebugPrintf("OnEnemyOutOfRange_Goto line %i", m_nOutOfRangeLine);
			break;

		case CMD_CHECK_FOR_ENEMY_INTERVAL:
			m_fCheckInterval = ((ScriptLineFloat*)pLine)->m_fVal[0];
			DebugPrintf("CheckForTargetInterval %.2f", ((ScriptLineFloat*)pLine)->m_fVal[0]);
			break;

		case CMD_TURN_TO_TARGET:
			m_pMonster->m_fTurnTime = m_pMonster->m_fTime;
			m_fEndTime = m_pMonster->m_fTime + ((ScriptLineFloat*)pLine)->m_fVal[0];
			DebugPrintf("TurnToTarget %.2f", ((ScriptLineFloat*)pLine)->m_fVal[0]);
			break;

		case CMD_IF_RANDOM_LESS_THAN25_GOTO:
			if(RandomInt(0, 99) < 25 && GetGotoLine(pLine, &nLine) == true)
			{
				m_nLine = nLine - 1;
				DebugPrintf("===>>> If_RandomLessThan25_Goto line %i <<<===", nLine);
			}
			break;

		case CMD_IF_RANDOM_LESS_THAN50_GOTO:
			if(RandomInt(0, 99) < 50 && GetGotoLine(pLine, &nLine) == true)
			{
				m_nLine = nLine - 1;
				DebugPrintf("===>>> If_RandomLessThan50_Goto line %i <<<===", nLine);
			}
			break;

		case CMD_IF_RANDOM_LESS_THAN75_GOTO:
			if(RandomInt(0, 99) < 75 && GetGotoLine(pLine, &nLine) == true)
			{
				m_nLine = nLine - 1;
				DebugPrintf("===>>> If_RandomLessThan50_Goto line %i <<<===", nLine);
			}
			break;

		case CMD_START_TIMER:
			m_fTimerEnd = m_pMonster->m_fTime + ((ScriptLineFloat*)pLine)->m_fVal[0];
			DebugPrintf("StartTimer %.2f", ((ScriptLineFloat*)pLine)->m_fVal[0]);
			break;

		case CMD_START_RANDOM_TIMER:
			m_fTimerEnd = Random(((ScriptLineFloat*)pLine)->m_fVal[0], ((ScriptLineFloat*)pLine)->m_fVal[1]) + m_pMonster->m_fTime;
			DebugPrintf("StartRandomTimer %.2f", ((ScriptLineFloat*)pLine)->m_fVal[0]);
			break;

		case CMD_ON_TIMER_EXPIRED_GOTO:
			if(GetGotoLine(pLine, &m_nTimerLine) == true)
				DebugPrintf("OnTimerExpired_Goto line %i", m_nTimerLine);
			break;

		case CMD_ON_DAMAGE_GOTO:
			if(GetGotoLine(pLine, &m_nDamageLine) == true)
				DebugPrintf("OnTimerExpired_Goto line %i", m_nDamageLine);
			break;

		case CMD_IF_DAMAGE_FROM_PLAYER_GOTO:
			if(CPlayerObj::FromHandle(m_hAttacker.m_hObject) && GetGotoLine(pLine, &nLine) == true)
			{
				m_nLine = nLine - 1;
				DebugPrintf("===>>> If_DamageFromPlayer_Goto line %i <<<===", nLine);
			}
			break;

		case CMD_IF_DAMAGE_FROM_MONSTER_GOTO:
			if(CBaseMonster::FromHandle(m_hAttacker.m_hObject) && GetGotoLine(pLine, &nLine) == true)
			{
				m_nLine = nLine - 1;
				DebugPrintf("===>>> If_DamageFromMonster_Goto line %i <<<===", nLine);
			}
			break;

		case CMD_ATTACK_TARGET:
			if(m_pMonster->CanSeeObject(m_hTarget, true) != -1.0f)
			{
				m_pMonster->m_hEnemy.Set(m_hTarget);
				if(m_pMonster->CanHit(m_hTarget) == true)
					m_pMonster->Unknown54();
				else if(m_pMonster->CanShoot(m_hTarget) == true)
					m_pMonster->Unknown53();
			}
			break;

		case CMD_IF_TARGETTING_PLAYER_GOTO:
			if(m_nTargetType == TARGET_PLAYER && GetGotoLine(pLine, &nLine) == true)
			{
				m_nLine = nLine - 1;
				DebugPrintf("===>>> If_TargettingPlayer_Goto line %i <<<===", nLine);
			}
			break;

		case CMD_IF_TARGETTING_GROUP_GOTO:
			if(m_nTargetType == TARGET_GROUP && GetGotoLine(pLine, &nLine) == true)
			{
				m_nLine = nLine - 1;
				DebugPrintf("===>>> If_TargettingGroup_Goto line %i <<<===", nLine);
			}
			break;

		case CMD_IF_TARGETTING_OBJECT_GOTO:
			if(m_nTargetType == TARGET_OBJECT && GetGotoLine(pLine, &nLine) == true)
			{
				m_nLine = nLine - 1;
				DebugPrintf("===>>> If_TargettingObject_Goto line %i <<<===", nLine);
			}
			break;

		case CMD_IF_HEALTH_LESS_THAN_HALF_GOTO:
			if(m_pMonster->m_fHealth <= m_pMonster->m_fMaxHealth * 0.5f && GetGotoLine(pLine, &nLine) == true)
			{
				m_nLine = nLine - 1;
				DebugPrintf("===>>> If_HealthLessThanHalf_Goto line %i <<<===", nLine);
			}
			break;

		case CMD_IF_HEALTH_LESS_THAN_QUARTER_GOTO:
			if(m_pMonster->m_fHealth <= m_pMonster->m_fMaxHealth * 0.25f && GetGotoLine(pLine, &nLine) == true)
			{
				m_nLine = nLine - 1;
				DebugPrintf("===>>> If_HealthLessThanQuarter_Goto line %i <<<===", nLine);
			}
			break;

		case CMD_CAN_BE_MOVED:
			m_bCanBeMoved = ((ScriptLineBool*)pLine)->m_bVal[0];
			DebugPrintf("CanBemoved %s", (m_bCanBeMoved == 1) ? "TRUE" : "FALSE");
			break;

		case CMD_INNER_ZONE:
			m_pMonster->m_fMeleeRange = ((ScriptLineFloat*)pLine)->m_fVal[0];
			DebugPrintf("InnerZone %.2f", ((ScriptLineFloat*)pLine)->m_fVal[0]);
			break;

		case CMD_MIDDLE_ZONE:
			m_pMonster->m_Unknown1e8 = ((ScriptLineFloat*)pLine)->m_fVal[0];
			DebugPrintf("MiddleZone %.2f", ((ScriptLineFloat*)pLine)->m_fVal[0]);
			break;

		case CMD_OUTER_ZONE:
			m_pMonster->m_fMaxRange = ((ScriptLineFloat*)pLine)->m_fVal[0];
			DebugPrintf("OuterZone %.2f", ((ScriptLineFloat*)pLine)->m_fVal[0]);
			break;

		case CMD_BREAK:
			break;

		default:
			DebugPrintf("Unhandled command %s.", g_CommandNames[pLine->m_nCommand]);
			break;
	}
	return g_nCommandKinds[m_nCommand];
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptState::RunLines   [0x10099650]
//
//	PURPOSE:	Runs the lines until a command must wait.
// ----------------------------------------------------------------------- //

void ScriptState::RunLines()
{
	int nKind = KIND_NOW;

	do
	{
		if(m_nLine >= m_pScript->m_Lines.m_nItems)
			break;
		m_pScriptLine = m_pScript->m_Lines.m_pItems[m_nLine];
		if(m_pScriptLine->m_nCommand == CMD_END)
		{
			Stop();
			DebugPrintf("End");
			break;
		}
		nKind = RunLine(m_pScriptLine);
		m_nLine++;
	}
	while(nKind);
	if(m_nLine >= m_pScript->m_Lines.m_nItems && nKind)
		Stop();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptState::Start   [0x100996c0]
// ----------------------------------------------------------------------- //

int ScriptState::Start(char *pName, CBaseMonster *pMonster)
{
	if(pMonster->Unknown24() == true)
		return SCRIPT_STARTED;

	if(!g_pScriptMgr)
	{
		PrintAll("Tried to start AI Script '%s' for '%s' with no CScriptMgr in the level!", pName, g_pServerDE->GetObjectName(pMonster->m_hObject));
		return SCRIPT_FAILED;
	}
	if(!g_pScriptMgr->m_bLoaded)
		return SCRIPT_NOTREADY;

	m_pScript = g_pScriptMgr->FindScript(pName);
	if(m_pScript)
	{
		m_pMonster = pMonster;
		if(pMonster->m_nState != MSTATE_SCRIPT)
		{
			SaveMonster();
			m_pMonster->m_nState = MSTATE_SCRIPT;
		}
		m_nLine = 0;
		m_pScriptLine = m_pScript->m_Lines.m_pItems[0];
		RunLines();
		return SCRIPT_STARTED;
	}
	PrintAll("ERROR: could not start script %s.", pName);
	return SCRIPT_FAILED;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptState::Start   [0x100997d0]
// ----------------------------------------------------------------------- //

int ScriptState::Start(AIScript *pScript, CBaseMonster *pMonster)
{
	if(!g_pScriptMgr->m_bLoaded)
		return SCRIPT_NOTREADY;

	m_pScript = pScript;
	if(pScript)
	{
		m_pMonster = pMonster;
		if(pMonster->m_nState != MSTATE_SCRIPT)
		{
			SaveMonster();
			m_pMonster->m_nState = MSTATE_SCRIPT;
		}
		m_nLine = 0;
		m_pScriptLine = m_pScript->m_Lines.m_pItems[0];
		RunLines();
		return SCRIPT_STARTED;
	}
	PrintAll("ERROR: got a NULL script.");
	return SCRIPT_FAILED;
}


void ScriptState::Stop()
{
	if(m_pMonster->m_dwType & 0x20)
		DebugPrintf("!!!!!! ASS !!!!!! FAT LADY ABORTED SCRIPT!!!!!");
	RestoreMonster();
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptState::SaveMonster   [0x10099880]
//
//	PURPOSE:	Remembers the values of the monster that the script can change.
// ----------------------------------------------------------------------- //

void ScriptState::SaveMonster()
{
	m_dwSavedFlags = GetFlags(m_pMonster->m_hObject);
	m_fSavedSightRange = m_pMonster->m_fSightRange;
	m_fSavedWalkSpeed = m_pMonster->m_fWalkSpeed;
	m_fSavedRunSpeed = m_pMonster->m_fRunSpeed;
	m_nSavedState = m_pMonster->m_nState;
	m_fSavedSightCos = m_pMonster->m_fSightCos;
	m_bSavedAlertGroup = m_pMonster->m_bAlertGroup;
	m_fSavedGroupAlertRange = m_pMonster->m_fGroupAlertRange;
	m_bSavedAlertNear = m_pMonster->m_bAlertNear;
	m_fSavedNearAlertRange = m_pMonster->m_fNearAlertRange;
	m_fSavedMeleeRange = m_pMonster->m_fMeleeRange;
	m_fSaved1e8 = m_pMonster->m_Unknown1e8;
	m_fSavedMaxRange = m_pMonster->m_fMaxRange;
	m_hSavedEnemy = m_pMonster->m_hEnemy;
	VEC_COPY(m_vSavedTurnRate, m_pMonster->m_vTurnRate);
}


void ScriptState::RestoreMonster()
{
	SetFlags(m_pMonster->m_hObject, m_dwSavedFlags);
	m_pMonster->m_fSightRange = m_fSavedSightRange;
	m_pMonster->m_fWalkSpeed = m_fSavedWalkSpeed;
	m_pMonster->m_fRunSpeed = m_fSavedRunSpeed;
	m_pMonster->m_nState = m_nSavedState;
	m_pMonster->m_fSightCos = m_fSavedSightCos;
	m_pMonster->m_bAlertGroup = m_bSavedAlertGroup;
	m_pMonster->m_fGroupAlertRange = m_fSavedGroupAlertRange;
	m_pMonster->m_bAlertNear = m_bSavedAlertNear;
	m_pMonster->m_fNearAlertRange = m_fSavedNearAlertRange;
	m_pMonster->m_fMeleeRange = m_fSavedMeleeRange;
	m_pMonster->m_Unknown1e8 = m_fSaved1e8;
	m_pMonster->m_fMaxRange = m_fSavedMaxRange;
	m_pMonster->m_hEnemy.Set(m_hSavedEnemy);
	VEC_COPY(m_pMonster->m_vTurnRate, m_vSavedTurnRate);
}


void ScriptState::Save(HMESSAGEWRITE hWrite)
{
	if(m_pScript)
	{
		g_pServerDE->WriteToMessageByte(hWrite, 1);
		g_pServerDE->WriteToMessageString(hWrite, m_pScript->m_Name);
	}
	else
		g_pServerDE->WriteToMessageByte(hWrite, 0);

	g_pServerDE->WriteToMessageDWord(hWrite, m_nLine);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nCommand);
	SaveFloat(hWrite, m_fStartTime);
	SaveFloat(hWrite, m_fEndTime);
	SaveFloat(hWrite, m_fTimeOut);
	g_pServerDE->WriteToMessageByte(hWrite, m_bFaceMoveDir);
	g_pServerDE->WriteToMessageByte(hWrite, m_bFacePos);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vFacePos);
	SaveFloat(hWrite, m_fTurnAngle);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vMovePos);
	g_pServerDE->WriteToMessageByte(hWrite, m_bStopOnDamage);
	g_pServerDE->WriteToMessageByte(hWrite, m_bStopOnEnemySighted);
	g_pServerDE->WriteToMessageByte(hWrite, m_bWalk);
	g_pServerDE->WriteToMessageByte(hWrite, m_bLoopAnim);
	g_pServerDE->WriteToMessageByte(hWrite, m_bAmbientSounds);
	g_pServerDE->WriteToMessageByte(hWrite, m_bIgnoreAlertNear);
	g_pServerDE->WriteToMessageByte(hWrite, m_bIgnoreAlertGroup);
	g_pServerDE->WriteToMessageByte(hWrite, m_bStopWhenGoalReached);
	g_pServerDE->WriteToMessageByte(hWrite, m_bCanBeMoved);
	SaveFloat(hWrite, m_fReachedGoalDist);
	SaveFloat(hWrite, m_fTimerEnd);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nTimerLine);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nDamageLine);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hAttacker);
	g_pServerDE->WriteToMessageByte(hWrite, m_bDamaged);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hTarget);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nTargetType);
	SaveFloat(hWrite, m_fNextCheck);
	SaveFloat(hWrite, m_fCheckInterval);
	SaveFloat(hWrite, m_fLastSeen);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nSightedLine);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nOutOfRangeLine);
	g_pServerDE->WriteToMessageString(hWrite, m_TargetName);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nSavedState);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vSavedTurnRate);
	SaveFloat(hWrite, m_fSavedWalkSpeed);
	SaveFloat(hWrite, m_fSavedRunSpeed);
	SaveFloat(hWrite, m_fSavedSightRange);
	g_pServerDE->WriteToMessageDWord(hWrite, m_dwSavedFlags);
	SaveFloat(hWrite, m_fSavedSightCos);
	g_pServerDE->WriteToMessageByte(hWrite, m_bSavedAlertGroup);
	SaveFloat(hWrite, m_fSavedGroupAlertRange);
	g_pServerDE->WriteToMessageByte(hWrite, m_bSavedAlertNear);
	SaveFloat(hWrite, m_fSavedNearAlertRange);
	SaveFloat(hWrite, m_fSavedMeleeRange);
	SaveFloat(hWrite, m_fSaved1e8);
	SaveFloat(hWrite, m_fSavedMaxRange);
	g_pServerDE->WriteToLoadSaveMessageObject(hWrite, m_hSavedEnemy);
}


void ScriptState::Load(HMESSAGEREAD hRead, HOBJECT hObject)
{
	m_pMonster = CBaseMonster::Get(hObject);
	m_pScript = 0;
	m_pScriptLine = 0;
	if(g_pServerDE->ReadFromMessageByte(hRead) == 1)
	{
		strncpy(m_LoadName, g_pServerDE->ReadFromMessageString(hRead), SCRIPTNAME_LEN-1);
		m_LoadName[SCRIPTNAME_LEN-1] = 0;
	}
	else
		m_LoadName[0] = 0;

	m_nLine = g_pServerDE->ReadFromMessageDWord(hRead);
	m_nCommand = g_pServerDE->ReadFromMessageByte(hRead);
	m_fStartTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fEndTime = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fTimeOut = g_pServerDE->ReadFromMessageFloat(hRead);
	LoadBool(hRead, &m_bFaceMoveDir);
	LoadBool(hRead, &m_bFacePos);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vFacePos);
	m_fTurnAngle = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vMovePos);
	m_bStopOnDamage = g_pServerDE->ReadFromMessageByte(hRead);
	m_bStopOnEnemySighted = g_pServerDE->ReadFromMessageByte(hRead);
	LoadBool(hRead, &m_bWalk);
	LoadBool(hRead, &m_bLoopAnim);
	m_bAmbientSounds = g_pServerDE->ReadFromMessageByte(hRead);
	m_bIgnoreAlertNear = g_pServerDE->ReadFromMessageByte(hRead);
	m_bIgnoreAlertGroup = g_pServerDE->ReadFromMessageByte(hRead);
	m_bStopWhenGoalReached = g_pServerDE->ReadFromMessageByte(hRead);
	m_bCanBeMoved = g_pServerDE->ReadFromMessageByte(hRead);
	m_fReachedGoalDist = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fTimerEnd = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nTimerLine = g_pServerDE->ReadFromMessageDWord(hRead);
	m_nDamageLine = g_pServerDE->ReadFromMessageDWord(hRead);
	LoadRef(hRead, &m_hAttacker);
	LoadBool(hRead, &m_bDamaged);
	LoadRef(hRead, &m_hTarget);
	m_nTargetType = g_pServerDE->ReadFromMessageByte(hRead);
	m_fNextCheck = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fCheckInterval = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fLastSeen = g_pServerDE->ReadFromMessageFloat(hRead);
	m_nSightedLine = g_pServerDE->ReadFromMessageDWord(hRead);
	m_nOutOfRangeLine = g_pServerDE->ReadFromMessageDWord(hRead);
	strncpy(m_TargetName, g_pServerDE->ReadFromMessageString(hRead), SCRIPTNAME_LEN-1);
	m_TargetName[SCRIPTNAME_LEN-1] = 0;
	m_nSavedState = g_pServerDE->ReadFromMessageByte(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vSavedTurnRate);
	m_fSavedWalkSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSavedRunSpeed = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSavedSightRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_dwSavedFlags = g_pServerDE->ReadFromMessageDWord(hRead);
	m_fSavedSightCos = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bSavedAlertGroup = g_pServerDE->ReadFromMessageByte(hRead);
	m_fSavedGroupAlertRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_bSavedAlertNear = g_pServerDE->ReadFromMessageByte(hRead);
	m_fSavedNearAlertRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSavedMeleeRange = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSaved1e8 = g_pServerDE->ReadFromMessageFloat(hRead);
	m_fSavedMaxRange = g_pServerDE->ReadFromMessageFloat(hRead);
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &m_hSavedEnemy);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptState::OnLoaded   [0x1009a250]
//
//	PURPOSE:	Finds the script again, after all objects are loaded.
// ----------------------------------------------------------------------- //

void ScriptState::OnLoaded()
{
	if(!m_LoadName[0])
		return;

	if(!g_pScriptMgr)
	{
		PrintAll("Tried to restore script from save with no CScriptMgr!!");
		return;
	}
	if(m_pScript)
		PrintAll("Restoring script from save but m_pScript already exists!!");
	if(m_pScriptLine)
		PrintAll("Restoring script from save but m_pScriptLine already exists!!");
	m_pScript = g_pScriptMgr->FindScript(m_LoadName);
#ifdef KISSSRC_MODERN
	if(!m_pScript)
	{
		PrintAll("Could not find the script %s of the save.", (char*)m_LoadName);
		m_pScriptLine = 0;
		return;
	}
#endif
	m_pScriptLine = m_pScript->m_Lines.m_pItems[m_nLine];
}
