// AIScript.h -- the scripts of the monsters, and the lines of a script.
//
// object.lto 0x10095d10 to 0x10097090. The names of the commands are in the
// retail binary. The other names are ours.

#ifndef __AISCRIPT_H__
#define __AISCRIPT_H__

#include "ObjectGroup.h"
#include "Print.h"

#define SCRIPTARG_LEN		64
#define MAX_SCRIPTARGS		16
#define MAX_SCRIPTLINES		256

// The commands. The number is the index in the table of the names.
enum ScriptCommand
{
	CMD_NONE = -1,
	CMD_ABORT_ON_DAMAGE,	// 0x00
	CMD_SIGHT_RANGE,
	CMD_MOVE_TO_POS,
	CMD_MOVE_TO,
	CMD_TIME_OUT,
	CMD_LOAD_SCRIPT,
	CMD_RUN_SCRIPT,
	CMD_NAME,
	CMD_FACE_POS,	// 0x08
	CMD_FACE,
	CMD_COMMENT1,
	CMD_COMMENT2,
	CMD_REM,
	CMD_FACE_MOVE_DIR,
	CMD_REACHED_GOAL_DIST,
	CMD_WAIT,
	CMD_ABORT_ON_ENEMY_SIGHTED,	// 0x10
	CMD_WALK,
	CMD_RUN,
	CMD_TURN_TO_POS,
	CMD_TURN_TO_ANGLE,
	CMD_LOOP_ANIM,
	CMD_START_ANIM,
	CMD_YAW_RATE,
	CMD_WALK_SPEED,	// 0x18
	CMD_RUN_SPEED,
	CMD_GOTO,
	CMD_LABEL,
	CMD_GRAVITY,
	CMD_JUMP,
	CMD_END,
	CMD_TURN_TO,
	CMD_FIELD_OF_VIEW,	// 0x20
	CMD_ALERT_GROUP,
	CMD_GROUP_ALERT_RANGE,
	CMD_ALERT_NEAR,
	CMD_NEAR_ALERT_RANGE,
	CMD_PLAY_SOUND,
	CMD_AMBIENT_SOUNDS,
	CMD_IGNORE_ALERT_NEAR,
	CMD_IGNORE_ALERT_GROUP,	// 0x28
	CMD_STOP_WHEN_GOAL_REACHED,
	CMD_TARGET_OBJECT,
	CMD_TARGET_PLAYER,
	CMD_TARGET_GROUP,
	CMD_RANGED_ATTACK_TARGET,
	CMD_MELEE_ATTACK_TARGET,
	CMD_ATTACK_TARGET,
	CMD_IF_TARGET_VISIBLE_GOTO,	// 0x30
	CMD_IF_TARGET_NOT_VISIBLE_GOTO,
	CMD_ON_ENEMY_SIGHTED_GOTO,
	CMD_CHECK_FOR_ENEMY_INTERVAL,
	CMD_TURN_TO_TARGET,
	CMD_ON_ENEMY_OUT_OF_RANGE_GOTO,
	CMD_IF_RANDOM_LESS_THAN25_GOTO,
	CMD_IF_RANDOM_LESS_THAN50_GOTO,
	CMD_IF_RANDOM_LESS_THAN75_GOTO,	// 0x38
	CMD_BREAK,
	CMD_GO_SUB,
	CMD_RETURN,
	CMD_START_TIMER,
	CMD_START_RANDOM_TIMER,
	CMD_ON_TIMER_EXPIRED_GOTO,
	CMD_ON_DAMAGE_GOTO,
	CMD_IF_DAMAGE_FROM_PLAYER_GOTO,	// 0x40
	CMD_IF_DAMAGE_FROM_MONSTER_GOTO,
	CMD_IF_TARGETTING_PLAYER_GOTO,
	CMD_IF_TARGETTING_GROUP_GOTO,
	CMD_IF_TARGETTING_OBJECT_GOTO,
	CMD_IF_HEALTH_LESS_THAN_HALF_GOTO,
	CMD_IF_HEALTH_LESS_THAN_QUARTER_GOTO,
	CMD_CAN_BE_MOVED,
	CMD_INNER_ZONE,	// 0x48
	CMD_MIDDLE_ZONE,
	CMD_OUTER_ZONE,
	NUM_CMDS
};

// The type of the parameters of a command.
enum ScriptLineType
{
	LINE_FLOAT,
	LINE_INT,
	LINE_STRING,
	LINE_VECTOR,
	LINE_BOOL,
	LINE_EMPTY
};

// What the parser and the monster do with a command.
enum ScriptCommandKind
{
	KIND_WAIT,				// the script waits until the command is complete
	KIND_NOW,				// the next command follows immediately
	KIND_LOAD,				// only for the parser
	KIND_OBJECT,			// the name of an object: becomes a position
	KIND_GOTO				// the name of a label: becomes a line number
};

// The results of ScriptLine::Parse.
enum ScriptError
{
	SCRIPTERR_NONE,
	SCRIPTERR_EXTRA,
	SCRIPTERR_MISSING,
	SCRIPTERR_PARAM1,
	SCRIPTERR_PARAM2,
	SCRIPTERR_PARAM3,
	SCRIPTERR_TOOLONG,
	SCRIPTERR_QUOTES,
	SCRIPTERR_NOOBJECT,
	NUM_SCRIPTERRS
};

// The line numbers of a script that are not a line.
#define LINE_BAD		-1
#define LINE_DISABLE	-99

typedef char ScriptArg[SCRIPTARG_LEN];

// One command. (There is no virtual destructor.)
class ScriptLine
{
	public:

						ScriptLine()	{m_nCommand = CMD_NONE;}

		// The first argument is the command. Gives a ScriptError.
		virtual int		Parse(ScriptArg *pArgs, int nArgs) = 0;
		virtual void	Save(HMESSAGEWRITE hWrite) = 0;
		virtual void	Load(HMESSAGEREAD hRead) = 0;

		int				m_nCommand;			// +0x04
};

class ScriptLineFloat : public ScriptLine
{
	public:

						ScriptLineFloat()	{m_fVal[0] = 0.0f; m_fVal[1] = 0.0f;}

		virtual int		Parse(ScriptArg *pArgs, int nArgs);		// 0x10095d70
		virtual void	Save(HMESSAGEWRITE hWrite);				// 0x10095dc0
		virtual void	Load(HMESSAGEREAD hRead);				// 0x10095e10

		float			m_fVal[2];
};

class ScriptLineInt : public ScriptLine
{
	public:

						ScriptLineInt()		{m_nVal[0] = 0;}

		virtual int		Parse(ScriptArg *pArgs, int nArgs);		// 0x10095e50
		virtual void	Save(HMESSAGEWRITE hWrite);				// 0x10095ea0
		virtual void	Load(HMESSAGEREAD hRead);				// 0x10095ee0

		int				m_nVal[1];
};

class ScriptLineString : public ScriptLine
{
	public:

						ScriptLineString()	{m_Val[0] = 0;}

		virtual int		Parse(ScriptArg *pArgs, int nArgs);		// 0x10095f10
		virtual void	Save(HMESSAGEWRITE hWrite);				// 0x10096000
		virtual void	Load(HMESSAGEREAD hRead);				// 0x10096040

		char			m_Val[SCRIPTARG_LEN];
};

class ScriptLineVector : public ScriptLine
{
	public:

						ScriptLineVector()	{VEC_INIT(m_vVal);}

		virtual int		Parse(ScriptArg *pArgs, int nArgs);		// 0x10096080
		virtual void	Save(HMESSAGEWRITE hWrite);				// 0x100960e0
		virtual void	Load(HMESSAGEREAD hRead);				// 0x10096120

		DVector			m_vVal;
};

class ScriptLineBool : public ScriptLine
{
	public:

						ScriptLineBool()	{m_bVal[0] = 0;}

		virtual int		Parse(ScriptArg *pArgs, int nArgs);		// 0x10096160
		virtual void	Save(HMESSAGEWRITE hWrite);				// 0x10096200
		virtual void	Load(HMESSAGEREAD hRead);				// 0x10096240

		DBYTE			m_bVal[1];
};

class ScriptLineEmpty : public ScriptLine
{
	public:

		virtual int		Parse(ScriptArg *pArgs, int nArgs);		// 0x10095d10
		virtual void	Save(HMESSAGEWRITE hWrite);				// 0x10095d20
		virtual void	Load(HMESSAGEREAD hRead);				// 0x10095d50
};

#define MAX_GOTOS	128
#define MAX_LABELS	64

// The labels of a script. Only for the parser. The size is 0x3308.
struct ScriptLabels
{
				ScriptLabels()	{m_nLabels = 0; m_nGotos = 0;}

	void		AddGoto(char *pName, int nLine)
	{
		strncpy(m_GotoNames[m_nGotos], pName, SCRIPTARG_LEN-1);
		m_GotoNames[m_nGotos][SCRIPTARG_LEN-1] = 0;
		m_nGotoLines[m_nGotos] = nLine;
		m_nGotos++;
	}

	void		AddLabel(char *pName, int nLine)
	{
		for(int i=0; i < m_nLabels; i++)
		{
			if(!stricmp(pName, m_LabelNames[i]))
			{
				ConsolePrintf("More than one label named %s.", pName);
				return;
			}
		}
		strncpy(m_LabelNames[m_nLabels], pName, SCRIPTARG_LEN-1);
		m_LabelNames[m_nLabels][SCRIPTARG_LEN-1] = 0;
		m_nLabelLines[m_nLabels] = nLine;
		m_nLabels++;
	}

	ScriptArg	m_GotoNames[MAX_GOTOS];		// +0x0000
	int			m_nGotoLines[MAX_GOTOS];	// +0x2000
	int			m_nGotos;					// +0x2200
	ScriptArg	m_LabelNames[MAX_LABELS];	// +0x2204
	int			m_nLabelLines[MAX_LABELS];	// +0x3204
	int			m_nLabels;					// +0x3304
};

// It owns its lines.
class ScriptLineList : public PtrListBase<ScriptLine>
{
	public:

						~ScriptLineList()	{DeleteAll();}

		void			SetMax(int nMax)
		{
			m_nMax = nMax;
			if(m_pItems)
			{
				delete[] m_pItems;
				m_pItems = 0;
			}
			m_pItems = new ScriptLine*[m_nMax];
			memset(m_pItems, 0, m_nMax * sizeof(ScriptLine*));
			m_nItems = 0;
		}

		bool			AddItem(ScriptLine *pLine)
		{
			if(m_nItems >= m_nMax)
				return false;

			m_pItems[m_nItems] = pLine;
			m_nItems++;
			return true;
		}

		void			DeleteAll()
		{
			for(int i=0; i < m_nItems; i++)
			{
				if(m_pItems[i])
				{
					delete m_pItems[i];
					m_pItems[i] = 0;
				}
			}
			m_nItems = 0;
		}
};

// A script. The size is 0x50.
class AIScript
{
	public:

						AIScript();												// 0x10096270
						~AIScript();											// 0x10096300

		bool			Load(char *pFilename);									// 0x10096e30

		bool			IsComment(char *pText);									// 0x100963b0
		int				FindCommand(char *pName);								// 0x10096440
		void			PrintError(int nCommand, int nError, int nLine, char *pFilename);	// 0x100964d0
		ScriptLine*		AllocLine(int nCommand);								// 0x100965a0
		int				ParseLine(char *pText, ScriptLine **ppLine, int nLine, char *pFilename);	// 0x10096700
		void			DoLoadCommand(int nCommand, ScriptLine *pLine, int nLine, char *pFilename);	// 0x10096870
		void			DoObjectCommand(int nCommand, ScriptLine *pLine, int nLine, char *pFilename);	// 0x100969e0
		void			AddGoto(int nCommand, ScriptLine *pLine, int nLine, char *pFilename);		// 0x10096c10
		void			DoGotoCommand(int nCommand, ScriptLine *pLine, int nLine, char *pFilename);	// 0x10096cc0
		void			SetLabels();											// 0x10096d40

		char			m_Name[SCRIPTARG_LEN];		// +0x00
		ScriptLineList	m_Lines;					// +0x40
		ScriptLabels	*m_pLabels;					// +0x4c
};

extern int	g_nCommandKinds[NUM_CMDS];				// 0x10137d04
extern char	g_CommandNames[NUM_CMDS][32];			// 0x10137e30

#endif  // __AISCRIPT_H__
