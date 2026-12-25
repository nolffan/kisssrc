//------------------------------------------------------------------
//
//	FILE	  : ltdirectmusicloader.h
//
//	PURPOSE	  : A loader for DirectMusic that reads the files with the
//              DStreams of the engine (thus also from the .rez files).
//
//	NOTE	  : KISS client 0x1ca1320..0x1ca2880. The names are from the
//              LithTech Jupiter engine. Its start is Microsoft's loader
//              sample of the DirectX SDK.
//
//------------------------------------------------------------------

#ifndef __LTDIRECTMUSICLOADER_H__
#define __LTDIRECTMUSICLOADER_H__


	#include <objbase.h>
	#include <dmusici.h>

	#include "dstreamopenqueuemgr.h"


	class CLoadDirByClassList;
	class CFileStreamList;


	// An object that is already loaded.
	class CLTDMObjectRef
	{
	public:

					CLTDMObjectRef() { m_pNext = NULL; m_pObject = NULL; }

		CLTDMObjectRef		*m_pNext;
		GUID				m_guidObject;
		IDirectMusicObject	*m_pObject;
	};


	class CLTDMLoader : public IDirectMusicLoader
	{
	public:

		// IUnknown.
		virtual STDMETHODIMP			QueryInterface(const IID &iid, void **ppv);
		virtual STDMETHODIMP_(ULONG)	AddRef();
		virtual STDMETHODIMP_(ULONG)	Release();

		// IDirectMusicLoader.
		virtual STDMETHODIMP	GetObject(LPDMUS_OBJECTDESC pDesc, REFIID riid, LPVOID FAR *ppv);
		virtual STDMETHODIMP	SetObject(LPDMUS_OBJECTDESC pDesc);
		virtual STDMETHODIMP	SetSearchDirectory(REFGUID rguidClass, WCHAR *pwzPath, BOOL fClear);
		virtual STDMETHODIMP	ScanDirectory(REFGUID rguidClass, WCHAR *pwzFileExtension, WCHAR *pwzScanFileName);
		virtual STDMETHODIMP	CacheObject(IDirectMusicObject *pObject);
		virtual STDMETHODIMP	ReleaseObject(IDirectMusicObject *pObject);
		virtual STDMETHODIMP	ClearCache(REFGUID rguidClass);
		virtual STDMETHODIMP	EnableCache(REFGUID rguidClass, BOOL fEnable);
		virtual STDMETHODIMP	EnumObject(REFGUID rguidClass, DWORD dwIndex, LPDMUS_OBJECTDESC pDesc);

							CLTDMLoader();
							~CLTDMLoader();

		// The reference count of the streams.
		ULONG				AddRefP();
		ULONG				ReleaseP();
		HRESULT				Init();

		// The same as the DirectMusic function, with a char string.
		STDMETHODIMP		SetSearchDirectory(REFGUID rguidClass, char *sPath, BOOL fClear);

		CFileStreamList*	GetFileStreamList() { return m_pFileStreamList; }

	private:

		HRESULT				LoadFromFile(LPDMUS_OBJECTDESC pDesc, IDirectMusicObject **ppIObject);
		HRESULT				LoadFromMemory(LPDMUS_OBJECTDESC pDesc, IDirectMusicObject **ppIObject);

		long				m_cRef;					// +0x04
		long				m_cPRef;				// +0x08
		CRITICAL_SECTION	m_CriticalSection;		// +0x0c for the object list
		CLTDMObjectRef		*m_pObjectList;			// +0x24
		CLoadDirByClassList	*m_pLoadDirByClassList;	// +0x28
		CFileStreamList		*m_pFileStreamList;		// +0x2c
		WCHAR				m_wszForwardSlash[2];	// +0x30
		WCHAR				m_wszBackSlash[2];		// +0x34
	};

	typedef char __check_CLTDMLoader[(sizeof(CLTDMLoader) == 0x38) ? 1 : -1];


	// The IStream of a file.
	class CLTDMFileStream : public IStream, public IDirectMusicGetLoader
	{
	public:

		virtual STDMETHODIMP			QueryInterface(const IID &iid, void **ppv);
		virtual STDMETHODIMP_(ULONG)	AddRef();
		virtual STDMETHODIMP_(ULONG)	Release();

		virtual STDMETHODIMP	Read(void *pv, ULONG cb, ULONG *pcbRead);
		virtual STDMETHODIMP	Write(const void *pv, ULONG cb, ULONG *pcbWritten);
		virtual STDMETHODIMP	Seek(LARGE_INTEGER dlibMove, DWORD dwOrigin, ULARGE_INTEGER *plibNewPosition);
		virtual STDMETHODIMP	SetSize(ULARGE_INTEGER libNewSize);
		virtual STDMETHODIMP	CopyTo(IStream *pstm, ULARGE_INTEGER cb, ULARGE_INTEGER *pcbRead, ULARGE_INTEGER *pcbWritten);
		virtual STDMETHODIMP	Commit(DWORD grfCommitFlags);
		virtual STDMETHODIMP	Revert();
		virtual STDMETHODIMP	LockRegion(ULARGE_INTEGER libOffset, ULARGE_INTEGER cb, DWORD dwLockType);
		virtual STDMETHODIMP	UnlockRegion(ULARGE_INTEGER libOffset, ULARGE_INTEGER cb, DWORD dwLockType);
		virtual STDMETHODIMP	Stat(STATSTG *pstatstg, DWORD grfStatFlag);
		virtual STDMETHODIMP	Clone(IStream **ppstm);

		// IDirectMusicGetLoader.
		virtual STDMETHODIMP	GetLoader(IDirectMusicLoader **ppLoader);

							CLTDMFileStream(CLTDMLoader *pLoader);
							~CLTDMFileStream();
		HRESULT				Open(WCHAR *lpFileName, DWORD dwDesiredAccess);
		HRESULT				Close();

	private:

		LONG				m_cRef;				// +0x08
		CDStreamOpenQueueItem	*m_pOpenQueueItem;	// +0x0c
		CLTDMLoader			*m_pLoader;			// +0x10
	};


	// The IStream of a block of memory.
	class CLTDMMemStream : public IStream, public IDirectMusicGetLoader
	{
	public:

		virtual STDMETHODIMP			QueryInterface(const IID &iid, void **ppv);
		virtual STDMETHODIMP_(ULONG)	AddRef();
		virtual STDMETHODIMP_(ULONG)	Release();

		virtual STDMETHODIMP	Read(void *pv, ULONG cb, ULONG *pcbRead);
		virtual STDMETHODIMP	Write(const void *pv, ULONG cb, ULONG *pcbWritten);
		virtual STDMETHODIMP	Seek(LARGE_INTEGER dlibMove, DWORD dwOrigin, ULARGE_INTEGER *plibNewPosition);
		virtual STDMETHODIMP	SetSize(ULARGE_INTEGER libNewSize);
		virtual STDMETHODIMP	CopyTo(IStream *pstm, ULARGE_INTEGER cb, ULARGE_INTEGER *pcbRead, ULARGE_INTEGER *pcbWritten);
		virtual STDMETHODIMP	Commit(DWORD grfCommitFlags);
		virtual STDMETHODIMP	Revert();
		virtual STDMETHODIMP	LockRegion(ULARGE_INTEGER libOffset, ULARGE_INTEGER cb, DWORD dwLockType);
		virtual STDMETHODIMP	UnlockRegion(ULARGE_INTEGER libOffset, ULARGE_INTEGER cb, DWORD dwLockType);
		virtual STDMETHODIMP	Stat(STATSTG *pstatstg, DWORD grfStatFlag);
		virtual STDMETHODIMP	Clone(IStream **ppstm);

		virtual STDMETHODIMP	GetLoader(IDirectMusicLoader **ppLoader);

							CLTDMMemStream(CLTDMLoader *pLoader);
							~CLTDMMemStream();
		HRESULT				Open(BYTE *pbData, LONGLONG llLength);
		HRESULT				Close();

	private:

		LONG				m_cRef;			// +0x08
		BYTE				*m_pbData;		// +0x0c
		LONGLONG			m_llLength;		// +0x10
		LONGLONG			m_llPosition;	// +0x18
		CLTDMLoader			*m_pLoader;		// +0x20
	};

	typedef char __check_CLTDMMemStream[(sizeof(CLTDMMemStream) == 0x28) ? 1 : -1];


	// ClientDE +0xb0 and +0xb4 (names ours): make and delete the loader.
	// KISS client 0x1ca2780, 0x1ca27f0.
	void ldm_CreateLoader();
	void ldm_DeleteLoader();


#endif  // __LTDIRECTMUSICLOADER_H__
