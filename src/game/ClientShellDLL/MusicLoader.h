// MusicLoader.h -- a loader for DirectMusic that reads the files with the streams of the engine.
//
// cshell.dll 0x200d1970 to 0x200d22b0. The names are ours. It has the form of
// the loader sample of the DirectX SDK. Nothing makes a MusicLoader:
// MusicPlayer uses the loader of DirectMusic.

#ifndef __MUSICLOADER_H__
#define __MUSICLOADER_H__

#include <windows.h>
#include <objbase.h>
#include <dmusici.h>
#include "ClientGlobals.h"

#define MAX_LOADER_PATH		0x80

// An object that is already loaded. The size is 0x18.
struct MusicObjectRef
{
						MusicObjectRef()	{m_pNext = 0; m_pObject = 0;}

	MusicObjectRef		*m_pNext;			// +0x00
	GUID				m_Guid;				// +0x04
	IDirectMusicObject	*m_pObject;			// +0x14
};

class MusicLoader : public IDirectMusicLoader
{
	public:

						MusicLoader();								// 0x200d1970
						~MusicLoader();								// 0x200d19b0
		HRESULT			Init();										// 0x200d19c0

		virtual STDMETHODIMP			QueryInterface(const IID &iid, void **ppObject);	// slot 0: 0x200d19d0
		virtual STDMETHODIMP_(ULONG)	AddRef();										// slot 1: 0x200d1a30
		ULONG							AddRefStream();									// 0x200d1a50
		virtual STDMETHODIMP_(ULONG)	Release();										// slot 2: 0x200d1a60
		ULONG							ReleaseStream();								// 0x200d1ac0

		virtual STDMETHODIMP	GetObject(LPDMUS_OBJECTDESC pDesc, REFIID riid, LPVOID FAR *ppObject);	// slot 3: 0x200d1b00
		HRESULT					LoadFromFile(LPDMUS_OBJECTDESC pDesc, IDirectMusicObject **ppObject);	// 0x200d1ca0
		virtual STDMETHODIMP	SetObject(LPDMUS_OBJECTDESC pDesc);							// slot 4: 0x200d1e20
		virtual STDMETHODIMP	SetSearchDirectory(REFGUID rguidClass, WCHAR *pPath, BOOL bClear);	// slot 5: 0x200d1e40
		virtual STDMETHODIMP	ScanDirectory(REFGUID rguidClass, WCHAR *pExtension, WCHAR *pScanName);	// slot 6: 0x200d1e60
		virtual STDMETHODIMP	CacheObject(IDirectMusicObject *pObject);					// slot 7: 0x200d1e70
		virtual STDMETHODIMP	ReleaseObject(IDirectMusicObject *pObject);					// slot 8: 0x200d1e80
		virtual STDMETHODIMP	ClearCache(REFGUID rguidClass);								// slot 9: 0x200d1e90
		virtual STDMETHODIMP	EnableCache(REFGUID rguidClass, BOOL bEnable);				// slot 10: 0x200d1ea0
		virtual STDMETHODIMP	EnumObject(REFGUID rguidClass, DWORD nIndex, LPDMUS_OBJECTDESC pDesc);	// slot 11: 0x200d1eb0

		void			ToChar(WCHAR *pText);						// 0x200d1ec0: into m_Text
		void			ToWide(char *pText);						// 0x200d1ef0: into m_WideText

	private:

		long				m_nRefs;				// +0x004
		long				m_nStreams;				// +0x008: the streams that use the loader
		CRITICAL_SECTION	m_CriticalSection;		// +0x00c
		MusicObjectRef		*m_pObjects;			// +0x024
		WCHAR				m_SearchPath[MAX_PATH];	// +0x028: not used
		char				m_Text[MAX_LOADER_PATH];	// +0x230
		WCHAR				m_WideText[0x100];		// +0x2b0
};

// The IStream of a file. The size is 0x14.
class MusicFileStream : public IStream, public IDirectMusicGetLoader
{
	public:

						MusicFileStream(MusicLoader *pLoader);		// 0x200d1f20
						~MusicFileStream();							// 0x200d1f60
		HRESULT			Open(char *pName);							// 0x200d1f90
		HRESULT			Close();									// 0x200d1fb0

		virtual STDMETHODIMP			QueryInterface(const IID &iid, void **ppObject);	// slot 0: 0x200d1fd0
		virtual STDMETHODIMP			GetLoader(IDirectMusicLoader **ppLoader);		// 0x200d2070
		virtual STDMETHODIMP_(ULONG)	AddRef();										// slot 1: 0x200d20a0
		virtual STDMETHODIMP_(ULONG)	Release();										// slot 2: 0x200d20c0

		virtual STDMETHODIMP	Read(void *pData, ULONG nSize, ULONG *pRead);				// slot 3: 0x200d2100
		virtual STDMETHODIMP	Write(const void *pData, ULONG nSize, ULONG *pWritten);		// slot 4: 0x200d2140
		virtual STDMETHODIMP	Seek(LARGE_INTEGER nMove, DWORD nOrigin, ULARGE_INTEGER *pNewPos);	// slot 5: 0x200d2150
		virtual STDMETHODIMP	SetSize(ULARGE_INTEGER nSize);								// slot 6: 0x200d2200
		virtual STDMETHODIMP	CopyTo(IStream *pStream, ULARGE_INTEGER nSize, ULARGE_INTEGER *pRead, ULARGE_INTEGER *pWritten);	// slot 7: 0x200d2210
		virtual STDMETHODIMP	Commit(DWORD dwFlags);										// slot 8: 0x200d2220
		virtual STDMETHODIMP	Revert();													// slot 9: 0x200d2230
		virtual STDMETHODIMP	LockRegion(ULARGE_INTEGER nOffset, ULARGE_INTEGER nSize, DWORD dwType);		// slot 10: 0x200d2240
		virtual STDMETHODIMP	UnlockRegion(ULARGE_INTEGER nOffset, ULARGE_INTEGER nSize, DWORD dwType);	// slot 11: 0x200d2250
		virtual STDMETHODIMP	Stat(STATSTG *pStat, DWORD dwFlags);						// slot 12: 0x200d2260
		virtual STDMETHODIMP	Clone(IStream **ppStream);									// slot 13: 0x200d2270

	private:

		long			m_nRefs;					// +0x08
		MusicLoader		*m_pLoader;					// +0x0c
		DStream			*m_pStream;					// +0x10
};

#endif  // __MUSICLOADER_H__
