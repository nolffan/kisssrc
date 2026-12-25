// PlayerSounds.h -- the sounds of the players. The names are ours.

#ifndef __PLAYERSOUNDS_H__
#define __PLAYERSOUNDS_H__

#define NUM_SURFACES		16
#define NUM_WATERSOUNDS		2

// The first is for water, the second for the thicker liquids.
struct WaterSounds
{
	char	*m_Step[2];
	char	*m_Wade[2];
	char	*m_UnderWater[2];
	char	*m_In[1];
	char	*m_Out[1];
	char	*m_Swim[2];
};

struct StepSounds
{
	char	*m_Walk[4];
	char	*m_Run[4];
	char	*m_Other[4];
};

struct LandSounds
{
	char	*m_Land[2];
};

struct CharacterSounds
{
	char	*m_Death[3];
	char	*m_Fall[2];
	char	*m_Jump[3];
	char	*m_Pain[3];
	char	*m_PainWater[1];
	char	*m_pLockedDoor;
};

extern WaterSounds		g_WaterSounds[NUM_WATERSOUNDS];		// 0x10148e60, 0x2011dfb8
extern StepSounds		g_StepSounds[NUM_SURFACES];			// 0x10148eb0, 0x2011e008
extern LandSounds		g_LandSounds[NUM_SURFACES];			// 0x101491b0, 0x2011e308
extern CharacterSounds	g_CharacterSounds[4];				// 0x10149230, 0x2011e388

#ifdef CLIENTSHELL
int		GetWaterSounds(int nCode);							// 0x200daac0: the index in g_WaterSounds for a CC_
#else
// Adds the sounds of one character to the cache list.
void	CacheCharacterSounds(int nCharacter);				// 0x100f7070
#endif

#endif  // __PLAYERSOUNDS_H__
