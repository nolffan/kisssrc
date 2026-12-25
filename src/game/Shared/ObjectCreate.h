// ObjectCreate.h -- the data of a new object. (The names are ours.)
//
// object.lto 0x100525d0 to 0x10052840.

#ifndef __OBJECTCREATE_H__
#define __OBJECTCREATE_H__

#include <string.h>
#include "GameEngine.h"
#include "Rotation.h"

// An ObjectCreateStruct, and pointers to its fields. The pointers can be
// to the struct of another owner. The size is 0x280.
class ObjectCreate : public ObjectCreateStruct
{
	public:

							ObjectCreate();									// 0x100523f0, 0x200816b0
							ObjectCreate(DBYTE nType);						// 0x100525d0, 0x20081890
							ObjectCreate(ObjectCreateStruct *pStruct);		// 0x10052780, 0x20081a40

		void				Attach(ObjectCreateStruct *pStruct)
		{
			m_pStruct = pStruct;
			m_pFlags = &pStruct->m_Flags;
			m_pFlags2 = &pStruct->m_Flags2;
			m_pUnknown04 = &pStruct->m_Unknown_0x04;
			m_pPos = &pStruct->m_Pos;
			m_pScale = &pStruct->m_Scale;
			m_pRotation = &pStruct->m_Rotation;
			m_pContainerCode = &pStruct->m_ContainerCode;
			m_pUserData = &pStruct->m_UserData;
			m_pNextUpdate = &pStruct->m_NextUpdate;
			m_pDeactivationTime = &pStruct->m_fDeactivationTime;
			m_pFilename = pStruct->m_Filename;
			m_pFilename[MAX_CS_FILENAME_LEN] = 0;
			m_pSkinName = pStruct->m_SkinName;
			m_pSkinName[MAX_CS_FILENAME_LEN] = 0;
			m_pEnvMapName = pStruct->m_EnvMapName;
			m_pEnvMapName[MAX_CS_FILENAME_LEN] = 0;
			m_pName = pStruct->m_Name;
			m_pName[MAX_CS_FILENAME_LEN] = 0;
		}

		// The file of a brush has the name of the object.
		void				CopyFilename()
		{
			strncpy(m_pFilename, m_pName, MAX_CS_FILENAME_LEN);
			m_pFilename[MAX_CS_FILENAME_LEN] = 0;
		}

		void				SetPos(DVector &vPos)			{((VectorCopy*)m_pPos)->Set(vPos);}
		void				SetScale(DVector &vScale)		{((VectorCopy*)m_pScale)->Set(vScale);}

		void				SetFilename(char *pName)
		{
			if(pName && pName[0])
			{
				strncpy(m_pFilename, pName, MAX_CS_FILENAME_LEN);
				m_pFilename[MAX_CS_FILENAME_LEN] = 0;
			}
			else
				m_pFilename[0] = 0;
		}

		void				SetSkinName(char *pName)
		{
			if(pName && pName[0])
			{
				strncpy(m_pSkinName, pName, MAX_CS_FILENAME_LEN);
				m_pSkinName[MAX_CS_FILENAME_LEN] = 0;
			}
			else
				m_pSkinName[0] = 0;
		}

		void				SetEnvMapName(char *pName)
		{
			if(pName && pName[0])
			{
				strncpy(m_pEnvMapName, pName, MAX_CS_FILENAME_LEN);
				m_pEnvMapName[MAX_CS_FILENAME_LEN] = 0;
			}
			else
				m_pEnvMapName[0] = 0;
		}

		void				SetName(char *pName)
		{
			if(pName && pName[0])
			{
				strncpy(m_pName, pName, MAX_CS_FILENAME_LEN);
				m_pName[MAX_CS_FILENAME_LEN] = 0;
			}
			else
				m_pName[0] = 0;
		}

		char*				GetName()
		{
			static char noName[MAX_CS_FILENAME_LEN+1];		// 0x1014f3ec

			if(m_pName)
				return m_pName;

			noName[MAX_CS_FILENAME_LEN] = 0;
			return noName;
		}

		ObjectCreateStruct	*m_pStruct;				// +0x244
		DDWORD				*m_pFlags;				// +0x248
		DDWORD				*m_pFlags2;				// +0x24c
		DDWORD				*m_pUnknown04;			// +0x250
		DVector				*m_pPos;				// +0x254
		DVector				*m_pScale;				// +0x258
		DRotation			*m_pRotation;			// +0x25c
		D_WORD				*m_pContainerCode;		// +0x260
		DDWORD				*m_pUserData;			// +0x264
		float				*m_pNextUpdate;			// +0x268
		float				*m_pDeactivationTime;	// +0x26c
		char				*m_pFilename;			// +0x270
		char				*m_pSkinName;			// +0x274
		char				*m_pEnvMapName;			// +0x278
		char				*m_pName;				// +0x27c
};

extern ObjectCreate	g_ObjectCreate;		// 0x101558f0, 0x201bfe68: for the objects that one function makes many times

#endif  // __OBJECTCREATE_H__
