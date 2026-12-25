// AIScript.cpp -- the scripts of the monsters, and the lines of a script.
//
// object.lto 0x10095d10 to 0x10097090. The names of the commands are in the
// retail binary. The other names are ours.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "AIScript.h"
#include "Rotation.h"
#include "SaveLoad.h"
#include "ScriptMgr.h"

static int	s_nLineTypes[NUM_CMDS] =				// 0x10137bd8
{
	LINE_BOOL,		// AbortOnDamage
	LINE_FLOAT,		// SightRange
	LINE_VECTOR,	// MoveToPos
	LINE_STRING,	// MoveTo
	LINE_FLOAT,		// TimeOut
	LINE_STRING,	// LoadScript
	LINE_STRING,	// RunScript
	LINE_STRING,	// Name
	LINE_VECTOR,	// FacePos
	LINE_STRING,	// Face
	-1,				// //
	-1,				// ;
	-1,				// REM
	LINE_BOOL,		// FaceMoveDir
	LINE_FLOAT,		// ReachedGoalDist
	LINE_FLOAT,		// Wait
	LINE_BOOL,		// AbortOnEnemySighted
	LINE_EMPTY,		// Walk
	LINE_EMPTY,		// Run
	LINE_VECTOR,	// TurnToPos
	LINE_FLOAT,		// TurnToAngle
	LINE_BOOL,		// LoopAnim
	LINE_STRING,	// StartAnim
	LINE_FLOAT,		// YawRate
	LINE_FLOAT,		// WalkSpeed
	LINE_FLOAT,		// RunSpeed
	LINE_STRING,	// Goto
	LINE_STRING,	// 
	LINE_BOOL,		// Gravity
	LINE_FLOAT,		// Jump
	LINE_EMPTY,		// End
	LINE_STRING,	// TurnTo
	LINE_FLOAT,		// FieldOfView
	LINE_BOOL,		// AlertGroup
	LINE_FLOAT,		// GroupAlertRange
	LINE_BOOL,		// AlertNear
	LINE_FLOAT,		// NearAlertRange
	LINE_STRING,	// PlaySound
	LINE_BOOL,		// AmbientSounds
	LINE_BOOL,		// IgnoreAlertNear
	LINE_BOOL,		// IgnoreAlertGroup
	LINE_BOOL,		// StopWhenGoalReached
	LINE_STRING,	// TargetObject
	LINE_EMPTY,		// TargetPlayer
	LINE_STRING,	// TargetGroup
	LINE_EMPTY,		// RangedAttackTarget
	LINE_EMPTY,		// MeleeAttackTarget
	LINE_EMPTY,		// AttackTarget
	LINE_STRING,	// If_TargetVisible_Goto
	LINE_STRING,	// If_TargetNOTVisible_Goto
	LINE_STRING,	// OnEnemySighted_Goto
	LINE_FLOAT,		// CheckForEnemyInterval
	LINE_FLOAT,		// TurnToTarget
	LINE_STRING,	// OnEnemyOutOfRange_Goto
	LINE_STRING,	// If_RandomLessThan25_Goto
	LINE_STRING,	// If_RandomLessThan50_Goto
	LINE_STRING,	// If_RandomLessThan75_Goto
	LINE_EMPTY,		// Break
	LINE_STRING,	// GoSub
	LINE_EMPTY,		// Return
	LINE_FLOAT,		// StartTimer
	LINE_FLOAT,		// StartRandomTimer
	LINE_STRING,	// OnTimerExpired_Goto
	LINE_STRING,	// OnDamage_Goto
	LINE_STRING,	// If_DamageFromPlayer_Goto
	LINE_STRING,	// If_DamageFromMonster_Goto
	LINE_STRING,	// If_TargettingPlayer_Goto
	LINE_STRING,	// If_TargettingGroup_Goto
	LINE_STRING,	// If_TargettingObject_Goto
	LINE_STRING,	// If_HealthLessThanHalf_Goto
	LINE_STRING,	// If_HealthLessThanQuarter_Goto
	LINE_BOOL,		// CanBeMoved
	LINE_FLOAT,		// InnerZone
	LINE_FLOAT,		// MiddleZone
	LINE_FLOAT,		// OuterZone
};

int	g_nCommandKinds[NUM_CMDS] =						// 0x10137d04
{
	KIND_NOW,		// AbortOnDamage
	KIND_NOW,		// SightRange
	KIND_WAIT,		// MoveToPos
	KIND_OBJECT,	// MoveTo
	KIND_NOW,		// TimeOut
	KIND_LOAD,		// LoadScript
	KIND_WAIT,		// RunScript
	KIND_LOAD,		// Name
	KIND_NOW,		// FacePos
	KIND_NOW,		// Face
	KIND_LOAD,		// //
	KIND_LOAD,		// ;
	KIND_LOAD,		// REM
	KIND_NOW,		// FaceMoveDir
	KIND_NOW,		// ReachedGoalDist
	KIND_WAIT,		// Wait
	KIND_NOW,		// AbortOnEnemySighted
	KIND_NOW,		// Walk
	KIND_NOW,		// Run
	KIND_WAIT,		// TurnToPos
	KIND_WAIT,		// TurnToAngle
	KIND_NOW,		// LoopAnim
	KIND_NOW,		// StartAnim
	KIND_NOW,		// YawRate
	KIND_NOW,		// WalkSpeed
	KIND_NOW,		// RunSpeed
	KIND_GOTO,		// Goto
	KIND_LOAD,		// 
	KIND_NOW,		// Gravity
	KIND_NOW,		// Jump
	KIND_WAIT,		// End
	KIND_OBJECT,	// TurnTo
	KIND_NOW,		// FieldOfView
	KIND_NOW,		// AlertGroup
	KIND_NOW,		// GroupAlertRange
	KIND_NOW,		// AlertNear
	KIND_NOW,		// NearAlertRange
	KIND_NOW,		// PlaySound
	KIND_NOW,		// AmbientSounds
	KIND_NOW,		// IgnoreAlertNear
	KIND_NOW,		// IgnoreAlertGroup
	KIND_NOW,		// StopWhenGoalReached
	KIND_NOW,		// TargetObject
	KIND_NOW,		// TargetPlayer
	KIND_NOW,		// TargetGroup
	KIND_WAIT,		// RangedAttackTarget
	KIND_WAIT,		// MeleeAttackTarget
	KIND_WAIT,		// AttackTarget
	KIND_GOTO,		// If_TargetVisible_Goto
	KIND_GOTO,		// If_TargetNOTVisible_Goto
	KIND_GOTO,		// OnEnemySighted_Goto
	KIND_NOW,		// CheckForEnemyInterval
	KIND_WAIT,		// TurnToTarget
	KIND_GOTO,		// OnEnemyOutOfRange_Goto
	KIND_GOTO,		// If_RandomLessThan25_Goto
	KIND_GOTO,		// If_RandomLessThan50_Goto
	KIND_GOTO,		// If_RandomLessThan75_Goto
	KIND_NOW,		// Break
	KIND_GOTO,		// GoSub
	KIND_NOW,		// Return
	KIND_NOW,		// StartTimer
	KIND_NOW,		// StartRandomTimer
	KIND_GOTO,		// OnTimerExpired_Goto
	KIND_GOTO,		// OnDamage_Goto
	KIND_GOTO,		// If_DamageFromPlayer_Goto
	KIND_GOTO,		// If_DamageFromMonster_Goto
	KIND_GOTO,		// If_TargettingPlayer_Goto
	KIND_GOTO,		// If_TargettingGroup_Goto
	KIND_GOTO,		// If_TargettingObject_Goto
	KIND_GOTO,		// If_HealthLessThanHalf_Goto
	KIND_GOTO,		// If_HealthLessThanQuarter_Goto
	KIND_NOW,		// CanBeMoved
	KIND_NOW,		// InnerZone
	KIND_NOW,		// MiddleZone
	KIND_NOW,		// OuterZone
};

char	g_CommandNames[NUM_CMDS][32] =			// 0x10137e30
{
	"AbortOnDamage",
	"SightRange",
	"MoveToPos",
	"MoveTo",
	"TimeOut",
	"LoadScript",
	"RunScript",
	"Name",
	"FacePos",
	"Face",
	"//",
	";",
	"REM",
	"FaceMoveDir",
	"ReachedGoalDist",
	"Wait",
	"AbortOnEnemySighted",
	"Walk",
	"Run",
	"TurnToPos",
	"TurnToAngle",
	"LoopAnim",
	"StartAnim",
	"YawRate",
	"WalkSpeed",
	"RunSpeed",
	"Goto",
	"",
	"Gravity",
	"Jump",
	"End",
	"TurnTo",
	"FieldOfView",
	"AlertGroup",
	"GroupAlertRange",
	"AlertNear",
	"NearAlertRange",
	"PlaySound",
	"AmbientSounds",
	"IgnoreAlertNear",
	"IgnoreAlertGroup",
	"StopWhenGoalReached",
	"TargetObject",
	"TargetPlayer",
	"TargetGroup",
	"RangedAttackTarget",
	"MeleeAttackTarget",
	"AttackTarget",
	"If_TargetVisible_Goto",
	"If_TargetNOTVisible_Goto",
	"OnEnemySighted_Goto",
	"CheckForEnemyInterval",
	"TurnToTarget",
	"OnEnemyOutOfRange_Goto",
	"If_RandomLessThan25_Goto",
	"If_RandomLessThan50_Goto",
	"If_RandomLessThan75_Goto",
	"Break",
	"GoSub",
	"Return",
	"StartTimer",
	"StartRandomTimer",
	"OnTimerExpired_Goto",
	"OnDamage_Goto",
	"If_DamageFromPlayer_Goto",
	"If_DamageFromMonster_Goto",
	"If_TargettingPlayer_Goto",
	"If_TargettingGroup_Goto",
	"If_TargettingObject_Goto",
	"If_HealthLessThanHalf_Goto",
	"If_HealthLessThanQuarter_Goto",
	"CanBeMoved",
	"InnerZone",
	"MiddleZone",
	"OuterZone",
};

static char	s_ErrorTexts[NUM_SCRIPTERRS][128] =		// 0x101387b0
{
	"",
	"Extra characters on line.",
	"Missing parameters for command %s.",
	"Error parsing parameter 1.",
	"Error parsing parameter 2.",
	"Error parsing parameter 3.",
	"String buffer overflow. Names must be < %i chars.",
	"Names containing spaces must be enclosed in quotes.",
	"Could not find object with matching name.",
};


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptLineEmpty::Parse   [0x10095d10]
// ----------------------------------------------------------------------- //

int ScriptLineEmpty::Parse(ScriptArg *pArgs, int nArgs)
{
	return SCRIPTERR_NONE;
}


void ScriptLineEmpty::Save(HMESSAGEWRITE hWrite)
{
	g_pServerDE->WriteToMessageByte(hWrite, LINE_EMPTY);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nCommand);
}


void ScriptLineEmpty::Load(HMESSAGEREAD hRead)
{
	m_nCommand = g_pServerDE->ReadFromMessageByte(hRead);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptLineFloat::Parse   [0x10095d70]
// ----------------------------------------------------------------------- //

int ScriptLineFloat::Parse(ScriptArg *pArgs, int nArgs)
{
	if(nArgs < 2)
		return SCRIPTERR_MISSING;
	if(nArgs > 3)
		return SCRIPTERR_EXTRA;

	for(int i=1; i < nArgs; i++)
		m_fVal[i-1] = (float)atof(pArgs[i]);
	return SCRIPTERR_NONE;
}


void ScriptLineFloat::Save(HMESSAGEWRITE hWrite)
{
	g_pServerDE->WriteToMessageByte(hWrite, LINE_FLOAT);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nCommand);
	for(int i=0; i < 2; i++)
		SaveFloat(hWrite, m_fVal[i]);
}


void ScriptLineFloat::Load(HMESSAGEREAD hRead)
{
	m_nCommand = g_pServerDE->ReadFromMessageByte(hRead);
	for(int i=0; i < 2; i++)
		m_fVal[i] = g_pServerDE->ReadFromMessageFloat(hRead);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptLineInt::Parse   [0x10095e50]
// ----------------------------------------------------------------------- //

int ScriptLineInt::Parse(ScriptArg *pArgs, int nArgs)
{
	if(nArgs < 2)
		return SCRIPTERR_MISSING;
	if(nArgs > 2)
		return SCRIPTERR_EXTRA;

	for(int i=1; i < nArgs; i++)
		m_nVal[i-1] = atoi(pArgs[i]);
	return SCRIPTERR_NONE;
}


void ScriptLineInt::Save(HMESSAGEWRITE hWrite)
{
	g_pServerDE->WriteToMessageByte(hWrite, LINE_INT);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nCommand);
	g_pServerDE->WriteToMessageDWord(hWrite, m_nVal[0]);
}


void ScriptLineInt::Load(HMESSAGEREAD hRead)
{
	m_nCommand = g_pServerDE->ReadFromMessageByte(hRead);
	m_nVal[0] = g_pServerDE->ReadFromMessageDWord(hRead);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptLineString::Parse   [0x10095f10]
// ----------------------------------------------------------------------- //

int ScriptLineString::Parse(ScriptArg *pArgs, int nArgs)
{
	int i = 1;
	if(m_nCommand == CMD_LABEL)
		i = 0;
	else if(nArgs == 1)
		return SCRIPTERR_MISSING;

	if(nArgs < 1)
		return SCRIPTERR_MISSING;
	if(nArgs > 2)
		return SCRIPTERR_QUOTES;

	m_Val[0] = 0;
	for(; i < nArgs; i++)
	{
		if(!pArgs[i])
			return SCRIPTERR_PARAM1;
		if(strlen(pArgs[i]) + strlen(m_Val) > SCRIPTARG_LEN)
			return SCRIPTERR_TOOLONG;
		strcat(m_Val, pArgs[i]);
	}
	return SCRIPTERR_NONE;
}


void ScriptLineString::Save(HMESSAGEWRITE hWrite)
{
	g_pServerDE->WriteToMessageByte(hWrite, LINE_STRING);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nCommand);
	g_pServerDE->WriteToMessageString(hWrite, m_Val);
}


void ScriptLineString::Load(HMESSAGEREAD hRead)
{
	m_nCommand = g_pServerDE->ReadFromMessageByte(hRead);
	strncpy(m_Val, g_pServerDE->ReadFromMessageString(hRead), SCRIPTARG_LEN-1);
	m_Val[SCRIPTARG_LEN-1] = 0;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptLineVector::Parse   [0x10096080]
// ----------------------------------------------------------------------- //

int ScriptLineVector::Parse(ScriptArg *pArgs, int nArgs)
{
	if(nArgs < 4)
		return SCRIPTERR_MISSING;
	if(nArgs > 4)
		return SCRIPTERR_EXTRA;

	m_vVal.x = (float)atof(pArgs[1]);
	m_vVal.y = (float)atof(pArgs[2]);
	m_vVal.z = (float)atof(pArgs[3]);
	return SCRIPTERR_NONE;
}


void ScriptLineVector::Save(HMESSAGEWRITE hWrite)
{
	g_pServerDE->WriteToMessageByte(hWrite, LINE_VECTOR);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nCommand);
	g_pServerDE->WriteToMessageVector(hWrite, &m_vVal);
}


void ScriptLineVector::Load(HMESSAGEREAD hRead)
{
	m_nCommand = g_pServerDE->ReadFromMessageByte(hRead);
	g_pServerDE->ReadFromMessageVector(hRead, &m_vVal);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	ScriptLineBool::Parse   [0x10096160]
// ----------------------------------------------------------------------- //

int ScriptLineBool::Parse(ScriptArg *pArgs, int nArgs)
{
	if(nArgs < 2)
		return SCRIPTERR_MISSING;
	if(nArgs > 2)
		return SCRIPTERR_EXTRA;
	if(!pArgs[1])
		return SCRIPTERR_PARAM1;

	for(int i=1; i < nArgs; i++)
	{
		if(!stricmp(pArgs[i], "TRUE"))
			m_bVal[i-1] = 1;
		else if(!stricmp(pArgs[i], "FALSE"))
			m_bVal[i-1] = 0;
		else
			m_bVal[i-1] = (DBYTE)atoi(pArgs[i]);
	}
	return SCRIPTERR_NONE;
}


void ScriptLineBool::Save(HMESSAGEWRITE hWrite)
{
	g_pServerDE->WriteToMessageByte(hWrite, LINE_BOOL);
	g_pServerDE->WriteToMessageByte(hWrite, (DBYTE)m_nCommand);
	g_pServerDE->WriteToMessageByte(hWrite, m_bVal[0]);
}


void ScriptLineBool::Load(HMESSAGEREAD hRead)
{
	m_nCommand = g_pServerDE->ReadFromMessageByte(hRead);
	m_bVal[0] = g_pServerDE->ReadFromMessageByte(hRead);
}


AIScript::AIScript()
{
	m_Lines.SetMax(MAX_SCRIPTLINES);
	m_pLabels = 0;
}


AIScript::~AIScript()
{
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	AIScript::IsComment   [0x100963b0]
// ----------------------------------------------------------------------- //

bool AIScript::IsComment(char *pText)
{
	if(pText[0] == g_CommandNames[CMD_COMMENT2][0])
		return true;

	if(strlen(pText) > 1)
	{
		if(pText[0] == g_CommandNames[CMD_COMMENT1][0] && pText[1] == g_CommandNames[CMD_COMMENT1][1])
			return true;

		if(strlen(pText) == 3)
		{
			if(pText[0] == g_CommandNames[CMD_REM][0] && pText[1] == g_CommandNames[CMD_REM][1] &&
				pText[2] == g_CommandNames[CMD_REM][2])
				return true;
		}
	}
	return false;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	AIScript::FindCommand   [0x10096440]
//
//	PURPOSE:	Gives the number of a command. A name with a ":" at its end is a label.
// ----------------------------------------------------------------------- //

int AIScript::FindCommand(char *pName)
{
	if(!pName)
		return CMD_NONE;

	for(int i=0; i < NUM_CMDS; i++)
	{
		if(!stricmp(pName, g_CommandNames[i]))
			return i;
	}

	if(pName[strlen(pName)-1] == ':')
	{
		pName[strlen(pName)-1] = 0;
		return CMD_LABEL;
	}
	return (IsComment(pName) == true) ? CMD_COMMENT1 : CMD_NONE;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	AIScript::PrintError   [0x100964d0]
// ----------------------------------------------------------------------- //

void AIScript::PrintError(int nCommand, int nError, int nLine, char *pFilename)
{
	char text[256];

	switch(nError)
	{
		case SCRIPTERR_EXTRA:
			sprintf(text, s_ErrorTexts[nError]);
			break;
		case SCRIPTERR_MISSING:
			sprintf(text, s_ErrorTexts[nError], g_CommandNames[nCommand]);
			break;
		case SCRIPTERR_PARAM1:
		case SCRIPTERR_PARAM2:
		case SCRIPTERR_PARAM3:
			sprintf(text, s_ErrorTexts[nError]);
			break;
		case SCRIPTERR_TOOLONG:
			sprintf(text, s_ErrorTexts[nError], SCRIPTARG_LEN);
			break;
		case SCRIPTERR_QUOTES:
			sprintf(text, s_ErrorTexts[nError]);
			break;
		case SCRIPTERR_NOOBJECT:
			sprintf(text, s_ErrorTexts[nError]);
			break;
	}
	PrintAll("ERROR: %s line %i: %s", pFilename, nLine, text);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	AIScript::AllocLine   [0x100965a0]
// ----------------------------------------------------------------------- //

ScriptLine* AIScript::AllocLine(int nCommand)
{
	ScriptLine *pLine = 0;

	if(nCommand < 0 || nCommand == CMD_COMMENT1 || nCommand == CMD_COMMENT2 || nCommand == CMD_REM || nCommand >= NUM_CMDS)
		return 0;

	switch(s_nLineTypes[nCommand])
	{
		case -1:
			return 0;
		case LINE_FLOAT:
			pLine = new ScriptLineFloat;
			break;
		case LINE_INT:
			pLine = new ScriptLineInt;
			break;
		case LINE_STRING:
			pLine = new ScriptLineString;
			break;
		case LINE_VECTOR:
			pLine = new ScriptLineVector;
			break;
		case LINE_BOOL:
			pLine = new ScriptLineBool;
			break;
		case LINE_EMPTY:
			pLine = new ScriptLineEmpty;
			break;
		default:
			PrintAll("AllocateScriptLineForCommand: unknown command %i", nCommand);
			return 0;
	}

	if(pLine)
		pLine->m_nCommand = nCommand;
	return pLine;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	AIScript::ParseLine   [0x10096700]
//
//	PURPOSE:	Gives the command, or CMD_NONE for an error.
// ----------------------------------------------------------------------- //

int AIScript::ParseLine(char *pText, ScriptLine **ppLine, int nLine, char *pFilename)
{
	ScriptArg args[MAX_SCRIPTARGS];
	ConParse parse(pText);
	int nArgs = 0;

	while(g_pCommonLT->Parse(&parse) && nArgs < MAX_SCRIPTARGS)
	{
		for(int i=0; i < parse.m_nArgs; i++)
		{
			if(IsComment(parse.m_Args[i]))
				goto Done;
			strncpy(args[nArgs], parse.m_Args[i], SCRIPTARG_LEN-1);
			args[nArgs][SCRIPTARG_LEN-1] = 0;
			nArgs++;
		}
	}

Done:
	*ppLine = 0;
	if(!nArgs)
		return CMD_COMMENT1;

	int nCommand = FindCommand(args[0]);
	if(nCommand == CMD_NONE)
		return CMD_NONE;
	if(nCommand == CMD_COMMENT1 || nCommand == CMD_COMMENT2 || nCommand == CMD_REM)
		return nCommand;

	ScriptLine *pLine = AllocLine(nCommand);
	*ppLine = pLine;
	if(!pLine)
		return CMD_NONE;

	int nError = pLine->Parse(args, nArgs);
	if(nError)
	{
		delete pLine;
		*ppLine = 0;
		PrintError(nCommand, nError, nLine, pFilename);
		return CMD_NONE;
	}
	return nCommand;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	AIScript::DoLoadCommand   [0x10096870]
//
//	PURPOSE:	Does a command that is only for the parser.
// ----------------------------------------------------------------------- //

void AIScript::DoLoadCommand(int nCommand, ScriptLine *pLine, int nLine, char *pFilename)
{
	switch(nCommand)
	{
		case CMD_LOAD_SCRIPT:
			if(pLine)
			{
				AIScript *pScript = new AIScript;
				if(pScript)
					pScript->Load(((ScriptLineString*)pLine)->m_Val);
				delete pLine;
			}
			break;

		case CMD_NAME:
			if(pLine)
			{
				strncpy(m_Name, ((ScriptLineString*)pLine)->m_Val, SCRIPTARG_LEN-1);
				m_Name[SCRIPTARG_LEN-1] = 0;
				delete pLine;
			}
			break;

		case CMD_LABEL:
			if(pLine)
			{
				m_pLabels->AddLabel(((ScriptLineString*)pLine)->m_Val, m_Lines.m_nItems);
				delete pLine;
			}
			break;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	AIScript::DoObjectCommand   [0x100969e0]
//
//	PURPOSE:	Changes the name of an object to a position.
// ----------------------------------------------------------------------- //

void AIScript::DoObjectCommand(int nCommand, ScriptLine *pLine, int nLine, char *pFilename)
{
	switch(nCommand)
	{
		case CMD_MOVE_TO:
			{
				if(pLine)
				{
					ObjectFinder finder;
					finder.m_hObject = 0;
					finder.Find(((ScriptLineString*)pLine)->m_Val);
					if(finder.m_hObject)
					{
						ScriptLineVector *pNew = new ScriptLineVector;
						pNew->m_nCommand = CMD_MOVE_TO_POS;
						g_pServerDE->GetObjectPos(finder.m_hObject, &pNew->m_vVal);
						m_Lines.AddItem(pNew);
					}
					else
						PrintError(CMD_MOVE_TO, SCRIPTERR_NOOBJECT, nLine, pFilename);
					delete pLine;
				}
			}
			break;

		case CMD_TURN_TO:
			{
				if(pLine)
				{
					ObjectFinder finder;
					finder.m_hObject = 0;
					finder.Find(((ScriptLineString*)pLine)->m_Val);
					if(finder.m_hObject)
					{
						ScriptLineVector *pNew = new ScriptLineVector;
						pNew->m_nCommand = CMD_TURN_TO_POS;
						g_pServerDE->GetObjectPos(finder.m_hObject, &pNew->m_vVal);
						m_Lines.AddItem(pNew);
					}
					else
						PrintError(CMD_TURN_TO, SCRIPTERR_NOOBJECT, nLine, pFilename);
					delete pLine;
				}
			}
			break;

		case CMD_FACE:
			{
				if(pLine)
				{
					ObjectFinder finder;
					finder.m_hObject = 0;
					finder.Find(((ScriptLineString*)pLine)->m_Val);
					if(finder.m_hObject)
					{
						ScriptLineVector *pNew = new ScriptLineVector;
						pNew->m_nCommand = CMD_FACE_POS;
						g_pServerDE->GetObjectPos(finder.m_hObject, &pNew->m_vVal);
						m_Lines.AddItem(pNew);
					}
					else
						PrintError(CMD_FACE, SCRIPTERR_NOOBJECT, nLine, pFilename);
					delete pLine;
				}
			}
			break;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	AIScript::AddGoto   [0x10096c10]
//
//	PURPOSE:	Adds a line that goes to a label. SetLabels gives the number of the line.
// ----------------------------------------------------------------------- //

void AIScript::AddGoto(int nCommand, ScriptLine *pLine)
{
	if(!pLine)
		return;

	m_pLabels->AddGoto(((ScriptLineString*)pLine)->m_Val, m_Lines.m_nItems);
	ScriptLineInt *pNew = new ScriptLineInt;
	pNew->m_nVal[0] = LINE_BAD;
	pNew->m_nCommand = nCommand;
	m_Lines.AddItem(pNew);
	delete pLine;
}


// Retail does not have GoSub here: it does nothing, and its line stays in memory.
void AIScript::DoGotoCommand(int nCommand, ScriptLine *pLine, int nLine, char *pFilename)	// 0x10096cc0
{
	if(nCommand == CMD_GOTO ||
		nCommand == CMD_IF_TARGET_VISIBLE_GOTO ||
		nCommand == CMD_IF_TARGET_NOT_VISIBLE_GOTO ||
		nCommand == CMD_ON_ENEMY_SIGHTED_GOTO ||
		nCommand == CMD_ON_ENEMY_OUT_OF_RANGE_GOTO ||
		nCommand == CMD_IF_RANDOM_LESS_THAN25_GOTO ||
		nCommand == CMD_IF_RANDOM_LESS_THAN50_GOTO ||
		nCommand == CMD_IF_RANDOM_LESS_THAN75_GOTO ||
		nCommand == CMD_ON_TIMER_EXPIRED_GOTO ||
		nCommand == CMD_ON_DAMAGE_GOTO ||
		nCommand == CMD_IF_DAMAGE_FROM_PLAYER_GOTO ||
		nCommand == CMD_IF_DAMAGE_FROM_MONSTER_GOTO ||
		nCommand == CMD_IF_TARGETTING_PLAYER_GOTO ||
		nCommand == CMD_IF_TARGETTING_GROUP_GOTO ||
		nCommand == CMD_IF_TARGETTING_OBJECT_GOTO ||
		nCommand == CMD_IF_HEALTH_LESS_THAN_HALF_GOTO ||
		nCommand == CMD_IF_HEALTH_LESS_THAN_QUARTER_GOTO)
		AddGoto(nCommand, pLine);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	AIScript::SetLabels   [0x10096d40]
// ----------------------------------------------------------------------- //

void AIScript::SetLabels()
{
	for(int i=0; i < m_pLabels->m_nGotos; i++)
	{
		for(int j=0; j < m_pLabels->m_nLabels; j++)
		{
			if(!stricmp(m_pLabels->m_GotoNames[i], "DISABLE"))
				((ScriptLineInt*)m_Lines.m_pItems[m_pLabels->m_nGotoLines[i]])->m_nVal[0] = LINE_DISABLE;
			else if(!stricmp(m_pLabels->m_GotoNames[i], m_pLabels->m_LabelNames[j]))
				((ScriptLineInt*)m_Lines.m_pItems[m_pLabels->m_nGotoLines[i]])->m_nVal[0] = m_pLabels->m_nLabelLines[j];
		}
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	AIScript::Load   [0x10096e30]
//
//	PURPOSE:	Loads a file. The script goes in the list of the CScriptMgr. Gives
//				true if there is no file.
// ----------------------------------------------------------------------- //

bool AIScript::Load(char *pFilename)
{
	DStream *pStream;
	char text[256];
	ScriptLine *pLine;

	if(g_pServerDE->OpenFile(pFilename, &pStream) != LT_OK)
	{
		PrintAll("LoadScript: could not find script %s.", pFilename);
		return true;
	}

	m_pLabels = new ScriptLabels;
	int nLine = 0;
	while(pStream->ReadString(text, sizeof(text)) != 1)
	{
		int nCommand = ParseLine(text, &pLine, nLine, pFilename);
		if(nCommand == CMD_NONE)
		{
			PrintAll("Error parsing script %s on line %i.", pFilename, nLine);
			if(pLine)
				delete pLine;
		}
		else if(g_nCommandKinds[nCommand] == KIND_LOAD)
			DoLoadCommand(nCommand, pLine, nLine, pFilename);
		else if(g_nCommandKinds[nCommand] == KIND_OBJECT)
			DoObjectCommand(nCommand, pLine, nLine, pFilename);
		else if(g_nCommandKinds[nCommand] == KIND_GOTO)
			DoGotoCommand(nCommand, pLine, nLine, pFilename);
		else
			m_Lines.AddItem(pLine);
		nLine++;
	}
	pStream->Release();

	SetLabels();
	if(m_pLabels)
	{
		delete m_pLabels;
		m_pLabels = 0;
	}
	g_pScriptMgr->m_Scripts.Add(this);
	return false;
}
