// SaveLoad.h -- inline helpers for the save messages. (The names are ours.)

#ifndef __SAVELOAD_H__
#define __SAVELOAD_H__

#include "cpp_server_de.h"
#include "SafeRef.h"

extern ServerDE	*g_pServerDE;

// Use this for each float that goes to a save message. The value is a copy:
// thus the compiler uses fld and fstp for it, as in the retail binary.
inline void SaveFloat(HMESSAGEWRITE hWrite, float fVal)
{
	g_pServerDE->WriteToMessageFloat(hWrite, fVal);
}

// Use this for a bool that retail loads without a test of the value.
inline void LoadBool(HMESSAGEREAD hRead, bool *pVal)
{
	*(DBYTE*)pVal = g_pServerDE->ReadFromMessageByte(hRead);
}

// A macro: retail reads the member before it makes the address of the SafeRef.
#define LoadRef(hRead, pRef) \
	{ \
		HOBJECT hLoaded = 0; \
		g_pServerDE->ReadFromLoadSaveMessageObject((hRead), &hLoaded); \
		(pRef)->Set(hLoaded); \
	}

inline HOBJECT LoadHandle(HMESSAGEREAD hRead)
{
	HOBJECT hObject = 0;
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hObject);
	return hObject;
}

// Reads the handle of an object from a saved game. NULL if the engine does not give one.
inline HOBJECT ReadHandle(HMESSAGEREAD hRead)
{
	HOBJECT hObject = 0;
	g_pServerDE->ReadFromLoadSaveMessageObject(hRead, &hObject);
	return hObject;
}

#endif  // __SAVELOAD_H__
