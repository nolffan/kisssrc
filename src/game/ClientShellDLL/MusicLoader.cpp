// MusicLoader.cpp -- a loader for DirectMusic that reads the files with the streams of the engine.
//
// cshell.dll 0x200d1970 to 0x200d22b0. The names are ours.

#include <windows.h>
#include <string.h>
#include "MusicLoader.h"
#include "ClientUtil.h"
#include "MusicPlayer.h"

MusicLoader::MusicLoader()
{
	InitializeCriticalSection(&m_CriticalSection);
	m_nRefs = 1;
	m_nStreams = 0;
	m_pObjects = 0;
	m_SearchPath[0] = 0;
	Init();
}


// RETAIL BUG: it does not release the objects and the critical section.
#ifdef KISSSRC_MODERN
MusicLoader::~MusicLoader()
{
	while(m_pObjects)
	{
		MusicObjectRef *pRef = m_pObjects;
		m_pObjects = pRef->m_pNext;
		if(pRef->m_pObject)
			pRef->m_pObject->Release();
		delete pRef;
	}
	DeleteCriticalSection(&m_CriticalSection);
}
#else
MusicLoader::~MusicLoader()
{
}
#endif


HRESULT MusicLoader::Init()
{
	return S_OK;
}


STDMETHODIMP MusicLoader::QueryInterface(const IID &iid, void **ppObject)
{
	if(iid == IID_IUnknown || iid == IID_IDirectMusicLoader)
	{
		*ppObject = this;
		AddRef();
		return S_OK;
	}
	*ppObject = 0;
	return E_NOINTERFACE;
}


STDMETHODIMP_(ULONG) MusicLoader::AddRef()
{
	return InterlockedIncrement(&m_nRefs);
}


ULONG MusicLoader::AddRefStream()
{
	return InterlockedIncrement(&m_nStreams);
}


STDMETHODIMP_(ULONG) MusicLoader::Release()
{
	if(!InterlockedDecrement(&m_nRefs))
	{
		InterlockedIncrement(&m_nRefs);
		ClearCache(GUID_DirectMusicAllTypes);
		if(!InterlockedDecrement(&m_nRefs))
		{
			if(!m_nStreams)
			{
				delete this;
				return 0;
			}
		}
	}
	return m_nRefs;
}


ULONG MusicLoader::ReleaseStream()
{
	if(!InterlockedDecrement(&m_nStreams))
	{
		if(!m_nRefs)
		{
			delete this;
			return 0;
		}
	}
	return m_nStreams;
}


STDMETHODIMP MusicLoader::GetObject(LPDMUS_OBJECTDESC pDesc, REFIID riid, LPVOID FAR *ppObject)
{
	HRESULT hr;
	IDirectMusicObject *pObject = 0;

	ConsolePrintf("GetObject()");
	EnterCriticalSection(&m_CriticalSection);

	if(pDesc->dwValidData & DMUS_OBJ_OBJECT)
	{
		MusicObjectRef *pRef;
		for(pRef = m_pObjects; pRef; pRef = pRef->m_pNext)
		{
			if(pDesc->guidObject == pRef->m_Guid)
				break;
		}

		if(pRef)
		{
			hr = E_FAIL;
			pObject = pRef->m_pObject;
			if(pRef->m_pObject)
				hr = pRef->m_pObject->QueryInterface(riid, ppObject);
			LeaveCriticalSection(&m_CriticalSection);
			return hr;
		}
	}

	if(pDesc->dwValidData & DMUS_OBJ_FILENAME)
		hr = LoadFromFile(pDesc, &pObject);
	else if(pDesc->dwValidData & DMUS_OBJ_MEMORY)
		hr = E_NOTIMPL;
	else
		hr = DMUS_E_LOADER_NOFILENAME;

	if(SUCCEEDED(hr))
	{
		DMUS_OBJECTDESC desc;
		memset(&desc, 0, sizeof(desc));
		desc.dwSize = sizeof(desc);
		pObject->GetDescriptor(&desc);
		if(desc.dwValidData & DMUS_OBJ_OBJECT)
		{
			MusicObjectRef *pRef = new MusicObjectRef;
			if(pRef)
			{
				pRef->m_Guid = desc.guidObject;
				pRef->m_pNext = m_pObjects;
				m_pObjects = pRef;
				pRef->m_pObject = pObject;
				pObject->AddRef();
			}
		}
		hr = pObject->QueryInterface(riid, ppObject);
		pObject->Release();
	}

	LeaveCriticalSection(&m_CriticalSection);
	return hr;
}


HRESULT MusicLoader::LoadFromFile(LPDMUS_OBJECTDESC pDesc, IDirectMusicObject **ppObject)
{
	HRESULT hr = CoCreateInstance(pDesc->guidClass, 0, CLSCTX_INPROC_SERVER, IID_IDirectMusicObject, (void**)ppObject);
	if(SUCCEEDED(hr))
	{
		WCHAR path[DMUS_MAX_FILENAME];
		memset(path, 0, sizeof(path));

		MusicFileStream *pStream = new MusicFileStream(this);
		if(pStream)
		{
			if(pDesc->dwValidData & DMUS_OBJ_FULLPATH)
				wcscpy(path, pDesc->wszFileName);
			else
			{
				ToWide(g_MusicPlayer.m_Path);
				wcscpy(path, m_WideText);
				wcscat(path, pDesc->wszFileName);
			}
			ToChar(path);

			ConsolePrintf("     LoadFromFile() %s", m_Text);
			if(pStream->Open(m_Text) == S_OK)
			{
				IPersistStream *pPersist;
				hr = (*ppObject)->QueryInterface(IID_IPersistStream, (void**)&pPersist);
				if(SUCCEEDED(hr))
				{
					hr = pPersist->Load(pStream);
					pPersist->Release();
				}
			}
			pStream->Release();
		}
		else
			hr = E_OUTOFMEMORY;

		if(FAILED(hr))
			(*ppObject)->Release();
	}
	return hr;
}


STDMETHODIMP MusicLoader::SetObject(LPDMUS_OBJECTDESC pDesc)
{
	EnterCriticalSection(&m_CriticalSection);
	LeaveCriticalSection(&m_CriticalSection);
	return E_NOTIMPL;
}


STDMETHODIMP MusicLoader::SetSearchDirectory(REFGUID rguidClass, WCHAR *pPath, BOOL bClear)
{
	wcscpy(m_SearchPath, pPath);
	return S_OK;
}


STDMETHODIMP MusicLoader::ScanDirectory(REFGUID rguidClass, WCHAR *pExtension, WCHAR *pScanName)
{
	return E_NOTIMPL;
}


STDMETHODIMP MusicLoader::CacheObject(IDirectMusicObject *pObject)
{
	return E_NOTIMPL;
}


STDMETHODIMP MusicLoader::ReleaseObject(IDirectMusicObject *pObject)
{
	return E_NOTIMPL;
}


STDMETHODIMP MusicLoader::ClearCache(REFGUID rguidClass)
{
	return E_NOTIMPL;
}


STDMETHODIMP MusicLoader::EnableCache(REFGUID rguidClass, BOOL bEnable)
{
	return E_NOTIMPL;
}


STDMETHODIMP MusicLoader::EnumObject(REFGUID rguidClass, DWORD nIndex, LPDMUS_OBJECTDESC pDesc)
{
	return E_NOTIMPL;
}


void MusicLoader::ToChar(WCHAR *pText)
{
	WideCharToMultiByte(CP_ACP, 0, pText, MAX_LOADER_PATH, m_Text, MAX_LOADER_PATH, 0, 0);
}


void MusicLoader::ToWide(char *pText)
{
	MultiByteToWideChar(CP_ACP, 0, pText, MAX_LOADER_PATH, m_WideText, 0x100);
}


// ----------------------------------------------------------------------- //
//	MusicFileStream
// ----------------------------------------------------------------------- //

MusicFileStream::MusicFileStream(MusicLoader *pLoader)
{
	m_nRefs = 1;
	m_pStream = 0;
	m_pLoader = pLoader;
	if(pLoader)
		pLoader->AddRefStream();
}


MusicFileStream::~MusicFileStream()
{
	if(m_pLoader)
		m_pLoader->ReleaseStream();
	Close();
}


HRESULT MusicFileStream::Open(char *pName)
{
	return g_pClientDE->OpenFile(pName, &m_pStream);
}


HRESULT MusicFileStream::Close()
{
	if(m_pStream)
	{
		m_pStream->Release();
		m_pStream = 0;
	}
	return S_OK;
}


STDMETHODIMP MusicFileStream::QueryInterface(const IID &iid, void **ppObject)
{
	if(iid == IID_IUnknown || iid == IID_IStream)
	{
		*ppObject = static_cast<IStream*>(this);
		AddRef();
		return S_OK;
	}
	else if(iid == IID_IDirectMusicGetLoader)
	{
		*ppObject = static_cast<IDirectMusicGetLoader*>(this);
		AddRef();
		return S_OK;
	}
	*ppObject = 0;
	return E_NOINTERFACE;
}


STDMETHODIMP MusicFileStream::GetLoader(IDirectMusicLoader **ppLoader)
{
	if(m_pLoader)
		return m_pLoader->QueryInterface(IID_IDirectMusicLoader, (void**)ppLoader);
	*ppLoader = 0;
	return E_NOINTERFACE;
}


STDMETHODIMP_(ULONG) MusicFileStream::AddRef()
{
	return InterlockedIncrement(&m_nRefs);
}


STDMETHODIMP_(ULONG) MusicFileStream::Release()
{
	if(!InterlockedDecrement(&m_nRefs))
	{
		delete this;
		return 0;
	}
	return m_nRefs;
}


STDMETHODIMP MusicFileStream::Read(void *pData, ULONG nSize, ULONG *pRead)
{
	if(m_pStream->Read(pData, nSize) == DE_OK)
	{
		if(pRead)
			*pRead = nSize;
		return S_OK;
	}
	return E_FAIL;
}


STDMETHODIMP MusicFileStream::Write(const void *pData, ULONG nSize, ULONG *pWritten)
{
	return STG_E_MEDIUMFULL;
}


// RETAIL BUG: an error of SeekTo gives S_OK too.
STDMETHODIMP MusicFileStream::Seek(LARGE_INTEGER nMove, DWORD nOrigin, ULARGE_INTEGER *pNewPos)
{
	unsigned long nPos = 0;

	m_pStream->GetPos(&nPos);
	switch(nOrigin)
	{
		case STREAM_SEEK_SET:
			nPos = nMove.LowPart;
			break;
		case STREAM_SEEK_CUR:
			m_pStream->GetPos(&nPos);
			nPos += nMove.LowPart;
			break;
		case STREAM_SEEK_END:
			m_pStream->GetLen(&nPos);
			nPos += nMove.LowPart;
			break;
	}

	if(m_pStream->SeekTo(nPos) == DE_OK)
	{
		if(pNewPos)
		{
			m_pStream->GetPos(&nPos);
			pNewPos->HighPart = 0;
#ifdef KISSSRC_MODERN
			pNewPos->LowPart = nPos;
		}
		return S_OK;
	}
	return E_FAIL;
#else
			pNewPos->LowPart = nPos;
		}
		return S_OK;
	}
	return S_OK;
#endif
}


STDMETHODIMP MusicFileStream::SetSize(ULARGE_INTEGER nSize)
{
	return E_NOTIMPL;
}


STDMETHODIMP MusicFileStream::CopyTo(IStream *pStream, ULARGE_INTEGER nSize, ULARGE_INTEGER *pRead, ULARGE_INTEGER *pWritten)
{
	return E_NOTIMPL;
}


STDMETHODIMP MusicFileStream::Commit(DWORD dwFlags)
{
	return E_NOTIMPL;
}


STDMETHODIMP MusicFileStream::Revert()
{
	return E_NOTIMPL;
}


STDMETHODIMP MusicFileStream::LockRegion(ULARGE_INTEGER nOffset, ULARGE_INTEGER nSize, DWORD dwType)
{
	return E_NOTIMPL;
}


STDMETHODIMP MusicFileStream::UnlockRegion(ULARGE_INTEGER nOffset, ULARGE_INTEGER nSize, DWORD dwType)
{
	return E_NOTIMPL;
}


STDMETHODIMP MusicFileStream::Stat(STATSTG *pStat, DWORD dwFlags)
{
	return E_NOTIMPL;
}


STDMETHODIMP MusicFileStream::Clone(IStream **ppStream)
{
	return E_NOTIMPL;
}
