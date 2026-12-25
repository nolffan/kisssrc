// Print.h -- the text that the server sends to the clients and to the console.
//
// object.lto 0x100f8890 to 0x100f91a0. The names are ours.

#ifndef __PRINT_H__
#define __PRINT_H__

#include "cpp_server_de.h"
#include "lmessage.h"

// The ID of the message with text. The first byte or word gives the type.
#define MSG_TEXT	0x45

void		DebugPrintf(char *pFormat, ...);				// 0x10001140: does nothing
void		ConsolePrintf(char *pFormat, ...);			// 0x100f8890
LMessage*	CreateMessage();							// 0x100f88c0
DBYTE		TimeToByte(float fTime);					// 0x100f8bf0
void		PrintText(HCLIENT hClient, DBYTE nFlags, DBYTE nColor, float fTime, char *pFormat, ...);	// 0x100f8c40
void		PrintColor(HCLIENT hClient, DBYTE nColor, float fTime, char *pFormat, ...);		// 0x100f8cf0
void		PrintColor2(HCLIENT hClient, DBYTE nColor, float fTime, char *pFormat, ...);	// 0x100f8d90
void		PrintColor3(HCLIENT hClient, DBYTE nColor, float fTime, char *pFormat, ...);	// 0x100f8e10
void		PrintCenter(HCLIENT hClient, float fTime, char *pFormat, ...);					// 0x100f8e90
void		PrintClient(HCLIENT hClient, char *pFormat, ...);	// 0x100f8f10
void		PrintAll(char *pFormat, ...);				// 0x100f8f70
DBOOL		IsPrintAllOn();								// 0x100f8fe0

// Tells if an object is in the game: the flags are the property MiscFlags.
bool		CheckMiscFlags(int nDifficulty, DDWORD dwFlags);	// 0x100f9000

// These send the messages of the shell.
void		SendCanRender(HCLIENT hClient);				// 0x100f9070
int			GetGameFolder(char *pBuf, int nLen);		// 0x100f90e0: a file in the folder of the game
int			EndWorld(int nExit);						// 0x100f9150

#endif  // __PRINT_H__
