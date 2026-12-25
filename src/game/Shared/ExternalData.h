// ExternalData.h -- the numbers of the file external_data.txt.
//
// object.lto 0x100dacb0 to 0x100db150. The names are ours.

#ifndef __EXTERNALDATA_H__
#define __EXTERNALDATA_H__

#include "GameEngine.h"

#define MAX_DATA_HEADERS	128
#define MAX_DATA_ITEMS		32

struct DataItem
{
	char		*m_pName;
	float		m_fValue;
};

struct DataHeader
{
	char		*m_pName;
	int			m_nItems;
	DataItem	m_Items[MAX_DATA_ITEMS];
};

// The file has headers, "[name]", and items, "name = number". A ';' starts a
// comment. The size is 0x8418.
class ExternalData
{
	public:

					ExternalData();
#ifdef CLIENTSHELL
					ExternalData(char *pName);	// 0x200d2300
#endif
					~ExternalData();

		bool		Load(char *pFilename);
		void		Parse();
		char*		ParseHeader(char *pPos);
		char*		ParseItem(char *pPos);
		char*		SkipLine(char *pPos);
		void		Free();

		// These give false if there is no such item.
		bool		GetFloat(char *pHeader, char *pItem, float *pVal);
		bool		GetInt(char *pHeader, char *pItem, int *pVal);

		DataHeader*	FindHeader(char *pName);
		DataItem*	FindItem(DataHeader *pHeader, char *pName);

		DStream		*m_pStream;
		char		*m_pData;
		char		*m_pEnd;
		DDWORD		m_nSize;
		int			m_nHeaders;						// +0x10
		DataHeader	m_Headers[MAX_DATA_HEADERS];	// +0x14
		DataHeader	*m_pLast;						// +0x8414
};

extern ExternalData	g_ExternalData;		// 0x1015bce0

// One number of the file. The size is 0x08.
class ExternalFloat
{
	public:

					ExternalFloat()			{m_fValue = 0.0f; m_bFound = false;}

		// If there is no such item, the value is fDefault.
		void		Load(char *pHeader, char *pItem, float fDefault);	// 0x1007d970

					operator float()		{return m_fValue;}

		float		m_fValue;				// +0x00
		bool		m_bFound;				// +0x04
};

#endif  // __EXTERNALDATA_H__
