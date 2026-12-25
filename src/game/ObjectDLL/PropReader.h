// PropReader.h -- reads the properties of the object that the engine makes.
//
// object.lto 0x10053340 to 0x10053760. The names are ours.

#ifndef __PROPREADER_H__
#define __PROPREADER_H__

#include "cpp_server_de.h"

class PropReader
{
	public:

						PropReader();

		// These give false if the object does not have the property.
		bool			GetVector(DVector *pVal, char *pName);
		bool			GetFloat(float *pVal, char *pName);
		bool			GetBool(bool *pVal, char *pName);
		bool			GetString256(char *pVal, char *pName);
		bool			GetString128(char *pVal, char *pName);
		bool			GetString32(char *pVal, char *pName);
		bool			GetString16(char *pVal, char *pName);
		bool			GetRotation(DRotation *pVal, char *pName);
		bool			GetLong(long *pVal, char *pName);
		bool			GetString(char **pVal, char *pName);
		bool			GetByte(DBYTE *pVal, char *pName);

		GenericProp		m_Prop;
};

#endif  // __PROPREADER_H__
