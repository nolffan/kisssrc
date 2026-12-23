// DE_Msg.dll has no code of its own. Its .text is only the C runtime
// (libcmt.lib: _DllMainCRTStartup, which calls the DllMain of libcmt.lib).
// But its Rich header counts one C++ object of 8447 more than the runtime
// and the resources give. That object has no code, and it brings libcmt.lib
// to the link as its default library (/MT). This file is that object.

#include <windows.h>
