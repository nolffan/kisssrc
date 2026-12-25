// GameTables.h -- the names of the types of game, the teams and the characters, and the
// values of the volumes. GameTables.cpp has the tables. (The names are ours.)

#ifndef __GAMETABLES_H__
#define __GAMETABLES_H__

#define NUM_CHARACTERS	4

extern char		*g_GameTypeNames[5];
extern char		*g_TeamNames[8];
extern char		*g_CharacterNames[NUM_CHARACTERS];
extern char		*g_CharacterLastNames[NUM_CHARACTERS];
extern char		*g_CharacterTitles[NUM_CHARACTERS];
extern int		g_CharacterRealms[NUM_CHARACTERS];
extern int		g_RealmCharacters[NUM_CHARACTERS];
extern float	g_VolumeGravity[8];
extern float	g_VolumeFriction[8];

#endif  // __GAMETABLES_H__
