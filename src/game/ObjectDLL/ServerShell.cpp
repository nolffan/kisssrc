// ServerShell.cpp -- the class list and the functions that the DLL exports.
//
// object.lto 0x100fcbd0 to 0x100fdb30. The server shell itself
// (0x100fcc10 to 0x100fda10) is not written yet.

#include <stdlib.h>
#include "cpp_engineobjects_de.h"
#include "cpp_server_de.h"
#include "BaseClass.h"
#include "ServerShell.h"

PhysicsLT	*g_pPhysicsLT;
CommonLT	*g_pCommonLT;
ServerShell	*g_pServerShell;

DEFINE_CLASSES()
