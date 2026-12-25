//------------------------------------------------------------------
//
//	FILE	  : ltdirectmusicloader.cpp
//
//	PURPOSE	  : A loader for DirectMusic that reads the files with the
//              DStreams of the engine (thus also from the .rez files).
//
//	NOTE	  : KISS client 0x1ca1270..0x1ca2880. The form follows the
//              LithTech Jupiter engine and Microsoft's loader sample;
//              the code is from the binary.
//
//------------------------------------------------------------------

// Includes....
#include "bdefs.h"
#include "ltdirectmusicloader.h"


#define MULTI_TO_WIDE(x, y)		MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, y, -1, x, _MAX_PATH)


// The text functions of the loader. They are empty in this engine.
void LTDMConOutError(char *pMsg, ...);
void LTDMConOutWarning(char *pMsg, ...);
void LTDMConOutMsg(int nLevel, char *pMsg, ...);


// The files that the loader has open. KISS client 0x1d49a38.
CDStreamOpenQueueMgr g_LTDMDStreamOpenQueueMgr;


// ------------------------------------------------------------------ //
// The directory of each class of objects.
// ------------------------------------------------------------------ //

class CLoadDirByClassItem : public CBaseListItem
{
public:

				CLoadDirByClassItem() { m_guidClass = GUID_NULL; }

	REFCLSID	GetClass() { return m_guidClass; }
	void		SetClass(REFCLSID rguidClass) { memcpy((void*)&m_guidClass, (void*)&rguidClass, sizeof(CLSID)); }

	WCHAR*		GetPath() { return m_pwzPath; }
	void		SetPath(WCHAR *pwzPath)
	{
		memset(m_pwzPath, 0, MAX_PATH*sizeof(WCHAR));
		wcsncpy(m_pwzPath, pwzPath, MAX_PATH-1);
	}

	CLoadDirByClassItem*	Next() { return (CLoadDirByClassItem*)CBaseListItem::Next(); }

private:

	CLSID		m_guidClass;			// +0x08
	WCHAR		m_pwzPath[MAX_PATH];	// +0x18
};


class CLoadDirByClassList : public CBaseList
{
public:

				CLoadDirByClassList() { InitializeCriticalSection(&m_CriticalSection); }
				~CLoadDirByClassList() { RemoveAllItems(); DeleteCriticalSection(&m_CriticalSection); }

	CLoadDirByClassItem*	GetFirst() { return (CLoadDirByClassItem*)CBaseList::GetFirst(); }

	// Gives the item of the class, or the item for all classes.
	CLoadDirByClassItem*	Find(REFCLSID rguidClass, BOOL bCheckAll=TRUE);
	void		AddItem(REFCLSID rguidClass, WCHAR *pwzPath);
	void		RemoveItem(CLoadDirByClassItem *pItem);
	void		RemoveAllItems();

	void		EnterCriticalSection() { ::EnterCriticalSection(&m_CriticalSection); }
	void		LeaveCriticalSection() { ::LeaveCriticalSection(&m_CriticalSection); }

private:

	CRITICAL_SECTION	m_CriticalSection;	// +0x08
};


// KISS client 0x1ca1320.
CLoadDirByClassItem* CLoadDirByClassList::Find(REFCLSID rguidClass, BOOL bCheckAll)
{
	CLoadDirByClassItem *pCur;

	EnterCriticalSection();

	pCur = GetFirst();
	while (pCur != NULL)
	{
		if (pCur->GetClass() == rguidClass)
		{
			LeaveCriticalSection();
			return pCur;
		}
		pCur = pCur->Next();
	}

	if (rguidClass == GUID_DirectMusicAllTypes)
	{
		LeaveCriticalSection();
		return NULL;
	}

	if (bCheckAll)
	{
		pCur = Find(GUID_DirectMusicAllTypes);
		LeaveCriticalSection();
		return pCur;
	}
	else
	{
		LeaveCriticalSection();
		return NULL;
	}
}


// KISS client 0x1ca13e0.
void CLoadDirByClassList::AddItem(REFCLSID rguidClass, WCHAR *pwzPath)
{
	CLoadDirByClassItem *pNew;

	EnterCriticalSection();

	pNew = new CLoadDirByClassItem;
	if (pNew == NULL)
	{
		LeaveCriticalSection();
		return;
	}

	pNew->SetClass(rguidClass);
	pNew->SetPath(pwzPath);
	Insert(pNew);

	LeaveCriticalSection();
}


// KISS client 0x1ca1490.
void CLoadDirByClassList::RemoveItem(CLoadDirByClassItem *pItem)
{
	EnterCriticalSection();
	Delete(pItem);
	delete pItem;
	LeaveCriticalSection();
}


// KISS client 0x1ca14d0.
void CLoadDirByClassList::RemoveAllItems()
{
	CLoadDirByClassItem *pCur;

	EnterCriticalSection();

	pCur = GetFirst();
	while (pCur != NULL)
	{
		RemoveItem(pCur);
		pCur = GetFirst();
	}

	LeaveCriticalSection();
}


// ------------------------------------------------------------------ //
// The streams that are open.
// ------------------------------------------------------------------ //

class CFileStreamItem : public CBaseListItem
{
public:

	void				SetFileStream(CLTDMFileStream *pFileStream) { m_pFileStream = pFileStream; }
	CLTDMFileStream*	GetFileStream() { return m_pFileStream; }

	CFileStreamItem*	Next() { return (CFileStreamItem*)CBaseListItem::Next(); }

private:

	CLTDMFileStream		*m_pFileStream;		// +0x08
};


class CFileStreamList : public CBaseList
{
public:

				CFileStreamList() { InitializeCriticalSection(&m_CriticalSection); }
				~CFileStreamList() { RemoveAllItems(); DeleteCriticalSection(&m_CriticalSection); }

	CFileStreamItem*	GetFirst() { return (CFileStreamItem*)CBaseList::GetFirst(); }

	void		AddItem(CLTDMFileStream *pFileStream);
	void		DeleteItem(CLTDMFileStream *pFileStream);
	void		RemoveAllItems();

	void		EnterCriticalSection() { ::EnterCriticalSection(&m_CriticalSection); }
	void		LeaveCriticalSection() { ::LeaveCriticalSection(&m_CriticalSection); }

private:

	CRITICAL_SECTION	m_CriticalSection;	// +0x08
};


// KISS client 0x1ca1500.
void CFileStreamList::AddItem(CLTDMFileStream *pFileStream)
{
	CFileStreamItem *pNewItem;

	EnterCriticalSection();

	pNewItem = new CFileStreamItem;
	if (pNewItem != NULL)
	{
		pNewItem->SetFileStream(pFileStream);
		Insert(pNewItem);
	}

	LeaveCriticalSection();
}


// KISS client 0x1ca1540.
void CFileStreamList::DeleteItem(CLTDMFileStream *pFileStream)
{
	CFileStreamItem *pFind;

	EnterCriticalSection();

	pFind = GetFirst();
	while (pFind != NULL)
	{
		if (pFind->GetFileStream() == pFileStream)
			break;
		else
			pFind = pFind->Next();
	}

	if (pFind != NULL)
	{
		Delete(pFind);
		delete pFind;
	}

	LeaveCriticalSection();
}


// KISS client 0x1ca15a0. The destructor of the stream removes the item.
void CFileStreamList::RemoveAllItems()
{
	CFileStreamItem *pCur;

	EnterCriticalSection();

	pCur = GetFirst();
	while (pCur != NULL)
	{
		delete pCur->GetFileStream();
		pCur = GetFirst();
	}

	LeaveCriticalSection();
}


// ------------------------------------------------------------------ //
// CLTDMFileStream.
// ------------------------------------------------------------------ //

// TRUE on Windows NT. KISS client 0x1d49a30.
static BOOL g_fIsUnicode;


// KISS client 0x1ca15e0.
void LTDMsetUnicodeMode()
{
	OSVERSIONINFO osvi;

	osvi.dwOSVersionInfoSize = sizeof(osvi);
	GetVersionEx(&osvi);
	g_fIsUnicode = (osvi.dwPlatformId != VER_PLATFORM_WIN32_WINDOWS);
}


// KISS client 0x1ca1620.
CLTDMFileStream::CLTDMFileStream(CLTDMLoader *pLoader)
{
	m_cRef = 1;
	m_pOpenQueueItem = NULL;
	m_pLoader = pLoader;
	if (pLoader)
	{
		pLoader->AddRefP();
		pLoader->GetFileStreamList()->AddItem(this);
	}
}


// KISS client 0x1ca1670.
CLTDMFileStream::~CLTDMFileStream()
{
	if (m_pLoader)
	{
		m_pLoader->GetFileStreamList()->DeleteItem(this);
		m_pLoader->ReleaseP();
	}
	Close();
}


// KISS client 0x1ca16b0.
HRESULT CLTDMFileStream::Open(WCHAR *lpFileName, DWORD dwDesiredAccess)
{
	char sFileName[MAX_PATH];

	Close();

	if (lpFileName == NULL)
		return E_FAIL;

	wcstombs(sFileName, lpFileName, MAX_PATH);
	m_pOpenQueueItem = g_LTDMDStreamOpenQueueMgr.Create(sFileName);
	if (m_pOpenQueueItem == NULL)
		return E_FAIL;

	if (m_pOpenQueueItem->Open() != DE_OK)
	{
		LTDMConOutWarning("LTDirectMusic loader failed to open file %s\n", sFileName);
		g_LTDMDStreamOpenQueueMgr.Destroy(m_pOpenQueueItem);
		m_pOpenQueueItem = NULL;
		return E_FAIL;
	}

	LTDMConOutMsg(5, "CLTDMFileStream::Open FileName=%s\n", sFileName);
	return S_OK;
}


// KISS client 0x1ca1780.
HRESULT CLTDMFileStream::Close()
{
	if (m_pOpenQueueItem != NULL)
	{
		m_pOpenQueueItem->Close();
		g_LTDMDStreamOpenQueueMgr.Destroy(m_pOpenQueueItem);
		m_pOpenQueueItem = NULL;
	}

	return S_OK;
}


STDMETHODIMP CLTDMFileStream::QueryInterface(const IID &riid, void **ppvObj)
{
	if (riid == IID_IUnknown || riid == IID_IStream)
	{
		*ppvObj = static_cast<IStream*>(this);
		AddRef();
		return S_OK;
	}
	else if (riid == IID_IDirectMusicGetLoader)
	{
		*ppvObj = static_cast<IDirectMusicGetLoader*>(this);
		AddRef();
		return S_OK;
	}

	*ppvObj = NULL;
	return E_NOINTERFACE;
}


// KISS client 0x1ca1850.
STDMETHODIMP CLTDMFileStream::GetLoader(IDirectMusicLoader **ppLoader)
{
	if (m_pLoader)
		return m_pLoader->QueryInterface(IID_IDirectMusicLoader, (void**)ppLoader);

	*ppLoader = NULL;
	return E_NOINTERFACE;
}


STDMETHODIMP_(ULONG) CLTDMFileStream::AddRef()
{
	return InterlockedIncrement(&m_cRef);
}


STDMETHODIMP_(ULONG) CLTDMFileStream::Release()
{
	if (!InterlockedDecrement(&m_cRef))
	{
		delete this;
		return 0;
	}

	return m_cRef;
}


// KISS client 0x1ca18e0.
STDMETHODIMP CLTDMFileStream::Read(void *pv, ULONG cb, ULONG *pcbRead)
{
	DStream *pDStream;

	if (m_pOpenQueueItem == NULL)
		return E_FAIL;

	pDStream = m_pOpenQueueItem->LockDStream();
	if (pDStream == DNULL)
		return E_FAIL;

	if (pDStream->Read(pv, cb) != DE_OK)
	{
		m_pOpenQueueItem->UnLockDStream();
		return E_FAIL;
	}

	if (pcbRead != NULL)
		*pcbRead = cb;

	m_pOpenQueueItem->UnLockDStream();
	return S_OK;
}


STDMETHODIMP CLTDMFileStream::Write(const void *pv, ULONG cb, ULONG *pcbWritten)
{
	return E_FAIL;
}


// KISS client 0x1ca1960.
STDMETHODIMP CLTDMFileStream::Seek(LARGE_INTEGER dlibMove, DWORD dwOrigin, ULARGE_INTEGER *plibNewPosition)
{
	DStream *pDStream;
	DWORD nSeekPos;

	if (m_pOpenQueueItem == NULL)
		return E_FAIL;

	pDStream = m_pOpenQueueItem->LockDStream();
	if (pDStream == DNULL)
		return E_FAIL;

	if (dwOrigin == SEEK_SET)
	{
		nSeekPos = dlibMove.LowPart;
	}
	else
	{
		if (dwOrigin == SEEK_CUR)
		{
			LARGE_INTEGER nCurPos;
			LARGE_INTEGER nNewPos;

			if (pDStream->GetPos(&nCurPos.LowPart) != DE_OK)
			{
				m_pOpenQueueItem->UnLockDStream();
				return E_FAIL;
			}
			nCurPos.HighPart = 0;

			nNewPos.QuadPart = nCurPos.QuadPart + dlibMove.QuadPart;
			nSeekPos = nNewPos.LowPart;

			if (dlibMove.QuadPart == 0)
			{
				if (plibNewPosition != NULL)
					plibNewPosition->QuadPart = nCurPos.QuadPart;

				m_pOpenQueueItem->UnLockDStream();
				return S_OK;
			}
		}
		else
		{
			if (dwOrigin == SEEK_END)
			{
				LARGE_INTEGER nSize;
				LARGE_INTEGER nNewPos;

				pDStream->GetLen(&nSize.LowPart);
				nSize.HighPart = 0;

				nNewPos.QuadPart = nSize.QuadPart + dlibMove.QuadPart;
				nSeekPos = nNewPos.LowPart;
			}
			else
			{
				m_pOpenQueueItem->UnLockDStream();
				return E_FAIL;
			}
		}
	}

	if (pDStream->SeekTo(nSeekPos) != DE_OK)
	{
		m_pOpenQueueItem->UnLockDStream();
		return E_FAIL;
	}

	if (plibNewPosition != NULL)
	{
		pDStream->GetPos(&plibNewPosition->LowPart);

		// LowPart is unsigned: this is always 0.
		if (dlibMove.LowPart < 0)
			plibNewPosition->HighPart = -1;
		else
			plibNewPosition->HighPart = 0;
	}

	m_pOpenQueueItem->UnLockDStream();
	return S_OK;
}


STDMETHODIMP CLTDMFileStream::SetSize(ULARGE_INTEGER libNewSize)
{
	return E_NOTIMPL;
}


STDMETHODIMP CLTDMFileStream::CopyTo(IStream *pstm, ULARGE_INTEGER cb, ULARGE_INTEGER *pcbRead, ULARGE_INTEGER *pcbWritten)
{
	return E_NOTIMPL;
}


STDMETHODIMP CLTDMFileStream::Commit(DWORD grfCommitFlags)
{
	return E_NOTIMPL;
}


STDMETHODIMP CLTDMFileStream::Revert()
{
	return E_NOTIMPL;
}


STDMETHODIMP CLTDMFileStream::LockRegion(ULARGE_INTEGER libOffset, ULARGE_INTEGER cb, DWORD dwLockType)
{
	return E_NOTIMPL;
}


STDMETHODIMP CLTDMFileStream::UnlockRegion(ULARGE_INTEGER libOffset, ULARGE_INTEGER cb, DWORD dwLockType)
{
	return E_NOTIMPL;
}


STDMETHODIMP CLTDMFileStream::Stat(STATSTG *pstatstg, DWORD grfStatFlag)
{
	return E_NOTIMPL;
}


STDMETHODIMP CLTDMFileStream::Clone(IStream **ppstm)
{
	return E_NOTIMPL;
}


// ------------------------------------------------------------------ //
// CLTDMMemStream.
// ------------------------------------------------------------------ //

// KISS client 0x1ca1ad0.
CLTDMMemStream::CLTDMMemStream(CLTDMLoader *pLoader)
{
	m_cRef = 1;
	m_pbData = NULL;
	m_llLength = 0;
	m_llPosition = 0;
	m_pLoader = pLoader;
	if (pLoader)
		pLoader->AddRefP();
}


// KISS client 0x1ca1b20.
CLTDMMemStream::~CLTDMMemStream()
{
	if (m_pLoader)
		m_pLoader->ReleaseP();
	Close();
}


// KISS client 0x1ca1b50.
HRESULT CLTDMMemStream::Open(BYTE *pbData, LONGLONG llLength)
{
	Close();

	m_pbData = pbData;
	m_llLength = llLength;
	m_llPosition = 0;
	if ((pbData == NULL) || (llLength == 0))
		return DMUS_E_LOADER_FAILEDOPEN;

	if (IsBadReadPtr(pbData, (DWORD)llLength))
	{
		m_pbData = NULL;
		m_llLength = 0;
		return DMUS_E_LOADER_FAILEDOPEN;
	}

	return S_OK;
}


// KISS client 0x1ca1bb0.
HRESULT CLTDMMemStream::Close()
{
	m_pbData = NULL;
	m_llLength = 0;
	return S_OK;
}


STDMETHODIMP CLTDMMemStream::QueryInterface(const IID &riid, void **ppvObj)
{
	if (riid == IID_IUnknown || riid == IID_IStream)
	{
		*ppvObj = static_cast<IStream*>(this);
		AddRef();
		return S_OK;
	}
	else if (riid == IID_IDirectMusicGetLoader)
	{
		*ppvObj = static_cast<IDirectMusicGetLoader*>(this);
		AddRef();
		return S_OK;
	}

	*ppvObj = NULL;
	return E_NOINTERFACE;
}


// KISS client 0x1ca1c60.
STDMETHODIMP CLTDMMemStream::GetLoader(IDirectMusicLoader **ppLoader)
{
	if (m_pLoader)
		return m_pLoader->QueryInterface(IID_IDirectMusicLoader, (void**)ppLoader);

	*ppLoader = NULL;
	return E_NOINTERFACE;
}


STDMETHODIMP_(ULONG) CLTDMMemStream::AddRef()
{
	return InterlockedIncrement(&m_cRef);
}


STDMETHODIMP_(ULONG) CLTDMMemStream::Release()
{
	if (!InterlockedDecrement(&m_cRef))
	{
		delete this;
		return 0;
	}

	return m_cRef;
}


// KISS client 0x1ca1cf0.
STDMETHODIMP CLTDMMemStream::Read(void *pv, ULONG cb, ULONG *pcbRead)
{
	if ((cb + m_llPosition) <= m_llLength)
	{
		memcpy(pv, &m_pbData[m_llPosition], cb);
		m_llPosition += cb;
		if (pcbRead != NULL)
			*pcbRead = cb;
		return S_OK;
	}

	return E_FAIL;
}


STDMETHODIMP CLTDMMemStream::Write(const void *pv, ULONG cb, ULONG *pcbWritten)
{
	return E_NOTIMPL;
}


// KISS client 0x1ca1d80.
STDMETHODIMP CLTDMMemStream::Seek(LARGE_INTEGER dlibMove, DWORD dwOrigin, ULARGE_INTEGER *plibNewPosition)
{
	LONGLONG llOffset;

	llOffset = dlibMove.QuadPart;
	if (dwOrigin == STREAM_SEEK_CUR)
		llOffset += m_llPosition;
	else if (dwOrigin == STREAM_SEEK_END)
		llOffset += m_llLength;

	if ((llOffset >= 0) && (llOffset <= m_llLength))
		m_llPosition = llOffset;
	else
		return E_FAIL;

	if (plibNewPosition != NULL)
		plibNewPosition->QuadPart = m_llPosition;

	return S_OK;
}


STDMETHODIMP CLTDMMemStream::SetSize(ULARGE_INTEGER libNewSize)
{
	return E_NOTIMPL;
}


STDMETHODIMP CLTDMMemStream::CopyTo(IStream *pstm, ULARGE_INTEGER cb, ULARGE_INTEGER *pcbRead, ULARGE_INTEGER *pcbWritten)
{
	return E_NOTIMPL;
}


STDMETHODIMP CLTDMMemStream::Commit(DWORD grfCommitFlags)
{
	return E_NOTIMPL;
}


STDMETHODIMP CLTDMMemStream::Revert()
{
	return E_NOTIMPL;
}


STDMETHODIMP CLTDMMemStream::LockRegion(ULARGE_INTEGER libOffset, ULARGE_INTEGER cb, DWORD dwLockType)
{
	return E_NOTIMPL;
}


STDMETHODIMP CLTDMMemStream::UnlockRegion(ULARGE_INTEGER libOffset, ULARGE_INTEGER cb, DWORD dwLockType)
{
	return E_NOTIMPL;
}


STDMETHODIMP CLTDMMemStream::Stat(STATSTG *pstatstg, DWORD grfStatFlag)
{
	return E_NOTIMPL;
}


STDMETHODIMP CLTDMMemStream::Clone(IStream **ppstm)
{
	return E_NOTIMPL;
}


// ------------------------------------------------------------------ //
// CLTDMLoader.
// ------------------------------------------------------------------ //

// KISS client 0x1ca1e80.
CLTDMLoader::CLTDMLoader()
{
	InitializeCriticalSection(&m_CriticalSection);
	m_cRef = 1;
	m_cPRef = 0;
	m_pObjectList = NULL;
	MULTI_TO_WIDE(m_wszForwardSlash, "/");
	MULTI_TO_WIDE(m_wszBackSlash, "\\");
	m_pLoadDirByClassList = new CLoadDirByClassList;
	m_pFileStreamList = new CFileStreamList;
	g_LTDMDStreamOpenQueueMgr.Init(5);
}


// KISS client 0x1ca1f30.
CLTDMLoader::~CLTDMLoader()
{
	while (m_pObjectList)
	{
		CLTDMObjectRef *pObject = m_pObjectList;
		m_pObjectList = pObject->m_pNext;
		if (pObject->m_pObject)
			pObject->m_pObject->Release();
		delete pObject;
	}

	if (m_pLoadDirByClassList != NULL)
	{
		delete m_pLoadDirByClassList;
		m_pLoadDirByClassList = NULL;
	}

	if (m_pFileStreamList != NULL)
	{
		delete m_pFileStreamList;
		m_pFileStreamList = NULL;
	}

	g_LTDMDStreamOpenQueueMgr.Term();
	DeleteCriticalSection(&m_CriticalSection);
}


// KISS client 0x1ca2070. The engine does not call it.
HRESULT CLTDMLoader::Init()
{
	HRESULT hr = S_OK;

	LTDMsetUnicodeMode();
	return hr;
}


// KISS client 0x1ca2080.
STDMETHODIMP CLTDMLoader::QueryInterface(const IID &iid, void **ppv)
{
	if (iid == IID_IUnknown || iid == IID_IDirectMusicLoader)
	{
		*ppv = static_cast<IDirectMusicLoader*>(this);
	}
	else
	{
		*ppv = NULL;
		return E_NOINTERFACE;
	}

	reinterpret_cast<IUnknown*>(this)->AddRef();
	return S_OK;
}


// KISS client 0x1ca20e0.
STDMETHODIMP_(ULONG) CLTDMLoader::AddRef()
{
	return InterlockedIncrement(&m_cRef);
}


// KISS client 0x1ca2100.
ULONG CLTDMLoader::AddRefP()
{
	return InterlockedIncrement(&m_cPRef);
}


// KISS client 0x1ca2110.
STDMETHODIMP_(ULONG) CLTDMLoader::Release()
{
	if (!InterlockedDecrement(&m_cRef))
	{
		InterlockedIncrement(&m_cRef);		// Keep the streams from deleting the loader.
		ClearCache(GUID_DirectMusicAllTypes);
		if (!InterlockedDecrement(&m_cRef))
		{
			if (!m_cPRef)
			{
				delete this;
				return 0;
			}
		}
	}

	return m_cRef;
}


// KISS client 0x1ca2170.
ULONG CLTDMLoader::ReleaseP()
{
	if (!InterlockedDecrement(&m_cPRef))
	{
		if (!m_cRef)
		{
			delete this;
			return 0;
		}
	}

	return m_cPRef;
}


// KISS client 0x1ca21b0.
STDMETHODIMP CLTDMLoader::GetObject(LPDMUS_OBJECTDESC pDESC, REFIID riid, LPVOID FAR *ppv)
{
	HRESULT hr = E_NOTIMPL;
	IDirectMusicObject *pIObject;

	EnterCriticalSection(&m_CriticalSection);

	// Is it already loaded?
	if (pDESC->dwValidData & DMUS_OBJ_OBJECT)
	{
		CLTDMObjectRef *pObject = NULL;

		for (pObject=m_pObjectList; pObject; pObject=pObject->m_pNext)
		{
			if (pDESC->guidObject == pObject->m_guidObject)
				break;
		}

		if (pObject)
		{
			hr = E_FAIL;
			pIObject = pObject->m_pObject;
			if (pObject->m_pObject)
				hr = pObject->m_pObject->QueryInterface(riid, ppv);
			LeaveCriticalSection(&m_CriticalSection);
			return hr;
		}
	}

	if (pDESC->dwValidData & DMUS_OBJ_FILENAME)
		hr = LoadFromFile(pDESC, &pIObject);
	else if (pDESC->dwValidData & DMUS_OBJ_MEMORY)
		hr = LoadFromMemory(pDESC, &pIObject);
	else
		hr = DMUS_E_LOADER_NOFILENAME;

	if (SUCCEEDED(hr))
	{
		DMUS_OBJECTDESC DESC;

		// Keep the object, to find it by its GUID the next time.
		memset((void*)&DESC, 0, sizeof(DESC));
		DESC.dwSize = sizeof(DMUS_OBJECTDESC);
		pIObject->GetDescriptor(&DESC);
		if (DESC.dwValidData & DMUS_OBJ_OBJECT)
		{
			CLTDMObjectRef *pObject = new CLTDMObjectRef;
			if (pObject)
			{
				pObject->m_guidObject = DESC.guidObject;
				pObject->m_pNext = m_pObjectList;
				m_pObjectList = pObject;
				pObject->m_pObject = pIObject;
				pIObject->AddRef();
			}
		}

		hr = pIObject->QueryInterface(riid, ppv);
		pIObject->Release();
	}

	LeaveCriticalSection(&m_CriticalSection);
	return hr;
}


// KISS client 0x1ca2340.
HRESULT CLTDMLoader::LoadFromFile(LPDMUS_OBJECTDESC pDesc, IDirectMusicObject **ppIObject)
{
	HRESULT hr;

	hr = CoCreateInstance(pDesc->guidClass, NULL, CLSCTX_INPROC_SERVER, IID_IDirectMusicObject, (void**)ppIObject);
	if (SUCCEEDED(hr))
	{
		WCHAR wzFullPath[DMUS_MAX_FILENAME];
		ZeroMemory(wzFullPath, sizeof(WCHAR) * DMUS_MAX_FILENAME);

		CLTDMFileStream *pStream = new CLTDMFileStream(this);
		if (pStream)
		{
			if (pDesc->dwValidData & DMUS_OBJ_FULLPATH)
			{
				wcscpy(wzFullPath, pDesc->wszFileName);
			}
			else
			{
				CLoadDirByClassItem *pItem = m_pLoadDirByClassList->Find(pDesc->guidClass);
				if (pItem != NULL)
					wcscpy(wzFullPath, pItem->GetPath());

				if ((wzFullPath[wcslen(wzFullPath)-1] != m_wszBackSlash[0]) &&
					(wzFullPath[wcslen(wzFullPath)-1] != m_wszForwardSlash[0]))
				{
					wcscat(wzFullPath, m_wszBackSlash);
				}
				wcscat(wzFullPath, pDesc->wszFileName);
			}

			hr = pStream->Open(wzFullPath, GENERIC_READ);
			if (SUCCEEDED(hr))
			{
				IPersistStream *pIPS;

				hr = (*ppIObject)->QueryInterface(IID_IPersistStream, (void**)&pIPS);
				if (SUCCEEDED(hr))
				{
					hr = pIPS->Load(pStream);
					pIPS->Release();
				}
			}
			pStream->Release();
		}
		else
		{
			hr = E_OUTOFMEMORY;
		}

		if (FAILED(hr))
			(*ppIObject)->Release();
	}

	return hr;
}


// KISS client 0x1ca24f0.
HRESULT CLTDMLoader::LoadFromMemory(LPDMUS_OBJECTDESC pDesc, IDirectMusicObject **ppIObject)
{
	HRESULT hr;

	hr = CoCreateInstance(pDesc->guidClass, NULL, CLSCTX_INPROC_SERVER, IID_IDirectMusicObject, (void**)ppIObject);
	if (SUCCEEDED(hr))
	{
		CLTDMMemStream *pStream = new CLTDMMemStream(this);
		if (pStream)
		{
			hr = pStream->Open(pDesc->pbMemData, pDesc->llMemLength);
			if (SUCCEEDED(hr))
			{
				IPersistStream *pIPS;

				hr = (*ppIObject)->QueryInterface(IID_IPersistStream, (void**)&pIPS);
				if (SUCCEEDED(hr))
				{
					hr = pIPS->Load(pStream);
					pIPS->Release();
				}
			}
			pStream->Release();
		}
		else
		{
			hr = E_OUTOFMEMORY;
		}

		if (FAILED(hr))
			(*ppIObject)->Release();
	}

	return hr;
}


// KISS client 0x1ca25f0.
STDMETHODIMP CLTDMLoader::SetObject(LPDMUS_OBJECTDESC pDESC)
{
	HRESULT hr = E_NOTIMPL;

	EnterCriticalSection(&m_CriticalSection);
	LeaveCriticalSection(&m_CriticalSection);
	return hr;
}


// KISS client 0x1ca2610.
STDMETHODIMP CLTDMLoader::SetSearchDirectory(REFGUID rguidClass, WCHAR *pwzPath, BOOL fClear)
{
	CLoadDirByClassItem *pItem = m_pLoadDirByClassList->Find(rguidClass, FALSE);
	if (pItem != NULL)
	{
		if (pwzPath == NULL)
			m_pLoadDirByClassList->RemoveItem(pItem);
		else
			pItem->SetPath(pwzPath);
	}
	else
	{
		m_pLoadDirByClassList->AddItem(rguidClass, pwzPath);
	}

	return S_OK;
}


// KISS client 0x1ca2680.
STDMETHODIMP CLTDMLoader::SetSearchDirectory(REFGUID rguidClass, char *sPath, BOOL fClear)
{
	WCHAR wszPath[MAX_PATH];

	if (strlen(sPath) >= MAX_PATH)
		return E_FAIL;

	MULTI_TO_WIDE(wszPath, sPath);
	return SetSearchDirectory(rguidClass, wszPath, fClear);
}


STDMETHODIMP CLTDMLoader::ScanDirectory(REFGUID rguidClass, WCHAR *pwzFileExtension, WCHAR *pwzScanFileName)
{
	return E_NOTIMPL;
}


STDMETHODIMP CLTDMLoader::CacheObject(IDirectMusicObject *pObject)
{
	return E_NOTIMPL;
}


STDMETHODIMP CLTDMLoader::ReleaseObject(IDirectMusicObject *pObject)
{
	return E_NOTIMPL;
}


STDMETHODIMP CLTDMLoader::ClearCache(REFGUID rguidClass)
{
	return E_NOTIMPL;
}


STDMETHODIMP CLTDMLoader::EnableCache(REFGUID rguidClass, BOOL fEnable)
{
	return E_NOTIMPL;
}


STDMETHODIMP CLTDMLoader::EnumObject(REFGUID rguidClass, DWORD dwIndex, LPDMUS_OBJECTDESC pDesc)
{
	return E_NOTIMPL;
}


// KISS client 0x1ca2750, 0x1ca2760, 0x1ca2770.
void LTDMConOutError(char *pMsg, ...)
{
}


void LTDMConOutWarning(char *pMsg, ...)
{
}


void LTDMConOutMsg(int nLevel, char *pMsg, ...)
{
}


// ------------------------------------------------------------------ //
// The loader of the engine.
// ------------------------------------------------------------------ //

// KISS client 0x1d49a70.
static CLTDMLoader *g_pLoader = NULL;


// KISS client 0x1ca2780.
void ldm_CreateLoader()
{
	if (!g_pLoader)
		g_pLoader = new CLTDMLoader;
}


// KISS client 0x1ca27f0. It does not look at the reference counts.
void ldm_DeleteLoader()
{
	if (g_pLoader)
	{
		delete g_pLoader;
		g_pLoader = NULL;
	}
}
