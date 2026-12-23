// PropReader.h -- reads the properties of the object that the engine makes.
// (The name is ours.)
//
// object.lto 0x10053340 to 0x10053850.

#ifndef __PROPREADER_H__
#define __PROPREADER_H__

#include "cpp_server_de.h"

class PropReader
{
	public:

						PropReader();						// 0x10053340

		// These give false if the object does not have the property.
		bool			GetString(char **pVal, char *pName);	// 0x100536e0

		GenericProp		m_Prop;
};

#endif  // __PROPREADER_H__
