// SaveMsg.h -- a part of the save code. (The name is ours.)

#ifndef __SAVEMSG_H__
#define __SAVEMSG_H__

#include "cpp_server_de.h"

extern ServerDE	*g_pServerDE;

// The retail code loads the value into the FPU, and does not push the DWORD.
inline void SaveFloat(HMESSAGEWRITE hWrite, float fVal)
{
	g_pServerDE->WriteToMessageFloat(hWrite, fVal);
}

#endif  // __SAVEMSG_H__
