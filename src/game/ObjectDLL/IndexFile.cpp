// IndexFile.cpp -- a text file with a list of names.
//
// object.lto 0x100dcba0 to 0x100dd060. Load (0x100dcc70) is not
// written yet. The names are ours.

#include "IndexFile.h"

extern ServerDE	*g_pServerDE;


IndexFile::IndexFile(char *pFilename)
{
	m_nNames = 0;
	m_ppNames = 0;
	m_ppFields = 0;
	m_nFields = 0;
	Load(pFilename, 0);
}


IndexFile::~IndexFile()
{
	for(int i=0; i < m_nNames; i++)
	{
		if(m_ppNames[i])
		{
			delete m_ppNames[i];
			m_ppNames[i] = 0;
		}

		for(int j=0; j < m_nFields; j++)
		{
			int n = i * m_nFields + j;
			if(m_ppFields[n])
			{
				delete m_ppFields[n];
				m_ppFields[n] = 0;
			}
		}
	}

	if(m_ppNames)
	{
		delete m_ppNames;
		m_ppNames = 0;
	}

	if(m_ppFields)
	{
		delete m_ppFields;
		m_ppFields = 0;
	}
}
