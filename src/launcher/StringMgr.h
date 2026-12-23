// ----------------------------------------------------------------------- //
//
// MODULE  : STRINGMGR.H
//
// PURPOSE : The strings of the resources
//
// ----------------------------------------------------------------------- //

#ifndef __STRINGMGR_H__
#define __STRINGMGR_H__

#define STRINGMGR_NUM_BUFFERS	32
#define STRINGMGR_BUFFER_SIZE	512

// Loads strings into a ring of buffers, so that a caller can use several of
// them at once.
class CStringMgr
{
public:
	CStringMgr();
	~CStringMgr();

	BOOL	Init(HINSTANCE hInstance);

	char* GetString(UINT nID)
	{
		LoadString(m_hInstance, nID, m_szBuffers[m_nBuffer], STRINGMGR_BUFFER_SIZE);
		char *pBuffer = m_szBuffers[m_nBuffer];
		m_nBuffer++;
		if (m_nBuffer >= STRINGMGR_NUM_BUFFERS)
			m_nBuffer = 0;
		return pBuffer;
	}

protected:
	HINSTANCE	m_hInstance;									// +0x0000
	char		m_szBuffers[STRINGMGR_NUM_BUFFERS][STRINGMGR_BUFFER_SIZE];	// +0x0004
	int			m_nBuffer;										// +0x4004: the next one
	BOOL		m_bOwnModule;									// +0x4008: free m_hInstance at the end (never TRUE)
};

BOOL	InitResStrings(HINSTANCE hInstance);
char*	GetResString(UINT nID);

#endif  // __STRINGMGR_H__
