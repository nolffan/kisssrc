// IndexFile.cpp -- a text file with a list of names.
//
// object.lto 0x100dcba0 to 0x100dd060. The names are ours.

#include "IndexFile.h"

IndexFile	*g_pSpriteIndices;		// 0x10164268
IndexFile	*g_pSkinIndices;		// 0x1016426c
IndexFile	*g_pPamphletIndices;		// 0x10164270
IndexFile	*g_pQuestNames;		// 0x10164274
IndexFile	*g_pModelIndices;		// 0x10164278
IndexFile	*g_pMapMessages;		// 0x1016427c
IndexFile	*g_pGibIndices;		// 0x10164280
IndexFile	*g_pMessageIndices;		// 0x10164284
IndexFile	*g_pTextureIndices;		// 0x10164288
IndexFile	*g_pNodeIndices;		// 0x1016428c
IndexFile	*g_pMusicIndices;		// 0x10164290
IndexFile	*g_pWorldOrder;		// 0x10164294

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


// Copies a field. Each '\', and each pair of them, becomes one '/'.
inline void CopyField(char *pDest, char *pSrc)
{
	int j=0;
	for(int i=0; pSrc[i]; i++, j++)
	{
		if(pSrc[i] == '\\')
		{
			pDest[j] = '/';
			if(pSrc[i+1] == '\\')
				i++;
		}
		else
			pDest[j] = pSrc[i];
	}
	pDest[j] = 0;
}


#define MAX_INDEX_NAMES		256
#define MAX_INDEX_FIELDS	4
#define INDEX_FIELD_LEN		256

// ----------------------------------------------------------------------- //
//	ROUTINE:	IndexFile::Load   [0x100dcc70]
//
//	PURPOSE:	Reads the lines "name : field : field ...". A line that starts
//				with ';' or "//" is a comment. A '\' keeps the next character.
// ----------------------------------------------------------------------- //

DRESULT IndexFile::Load(char *pFilename, DDWORD dwParam)
{
	DStream *pStream;
	DRESULT dResult = g_pServerDE->OpenFile(pFilename, &pStream);
	if(dResult != DE_OK)
	{
		if(pStream)
			pStream->Release();
		return dResult;
	}

	char **ppNames = new char*[MAX_INDEX_NAMES];
	char **ppFields = new char*[MAX_INDEX_NAMES * MAX_INDEX_FIELDS];
	char c = 0;
	m_nFields = 0;

	do
	{
		char fields[MAX_INDEX_FIELDS+1][INDEX_FIELD_LEN];
		int nField = 0;
		int nPos = 0;
		bool bQuote = false;
		bool bEscape = false;
		bool bSlash = false;

		for(;;)
		{
			dResult = pStream->Read(&c, 1);
			if(dResult == DE_ERROR)
			{
				fields[nField][nPos] = 0;
				break;
			}

			if(c == '\\')
				bEscape = true;
			else if(c == '/')
			{
				fields[nField][nPos++] = c;
				if(bSlash == true)
				{
					if(nPos >= 2)
						fields[nField][nPos-2] = 0;
					else
						fields[nField][nPos] = 0;

					while((dResult = pStream->Read(&c, 1)) != DE_ERROR)
					{
						if(c == '\r')
							break;
					}
					break;
				}
				bSlash = true;
			}
			else if(c == '"' && !bEscape)
				bQuote = !bQuote;
			else if(!bQuote && !bEscape && c == ':')
			{
				fields[nField][nPos] = 0;
				nPos = 0;
				nField++;
				if(nField >= MAX_INDEX_FIELDS+1)
					break;
			}
			else if(!bQuote && !bEscape && (c == '\n' || c == ' ' || c == '\t'))
				;
			else if(c == '\r')
			{
				fields[nField][nPos] = 0;
				break;
			}
			else
			{
				fields[nField][nPos++] = c;
				bEscape = false;
				bSlash = false;
			}
		}

		if(m_nFields < nField)
			m_nFields = nField;

		if(dResult == DE_ERROR && c == '\r')
			break;

		if(fields[0][0] == '/')
		{
			if(fields[0][1] == '/')
				continue;
		}
		else if(fields[0][0] == ';' || !fields[0][0])
			continue;

		ppNames[m_nNames] = new char[strlen(fields[0]) + 1];
		CopyField(ppNames[m_nNames], fields[0]);

		for(int i=1; i < MAX_INDEX_FIELDS+1; i++)
		{
			int n = m_nNames*MAX_INDEX_FIELDS + i - 1;
			if(i > nField)
				ppFields[n] = 0;
			else
			{
				ppFields[n] = new char[strlen(fields[i]) + 1];
				CopyField(ppFields[n], fields[i]);
			}
		}

		m_nNames++;
	}
	while(dResult != DE_ERROR);

	pStream->Release();

	m_ppNames = new char*[m_nNames];
	for(int i=0; i < m_nNames; i++)
		m_ppNames[i] = ppNames[i];
	delete[] ppNames;

	if(m_nFields > 0)
	{
		m_ppFields = new char*[m_nNames * MAX_INDEX_FIELDS];
		for(i=0; i < m_nNames; i++)
		{
			for(int j=0; j < m_nFields && j < MAX_INDEX_FIELDS; j++)
				m_ppFields[i*m_nFields + j] = ppFields[i*MAX_INDEX_FIELDS + j];
		}
	}
	else
		m_ppFields = 0;
	delete[] ppFields;

	return DE_OK;
}
