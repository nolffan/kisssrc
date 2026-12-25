// WaterMesh.h -- CWaterMeshSaveGameObject, the state of the flowing water, and the object that saves it.
//
// object.lto 0x10039520 to 0x10039f60, and 0x1003a2d0. The names of the functions and of the members are ours.

#ifndef __WATERMESH_H__
#define __WATERMESH_H__

#include "ObjectGroup.h"
#include "SaveGameObject.h"
#include "StrCopy.h"

// The state of a mesh with flowing water. The size is 0x98.
class WaterMesh
{
	public:

						WaterMesh()
						{
							m_bVisible = true;
							m_nKeyframe = 0;
						}

		FixedString<16>	m_Name;					// +0x00
		FixedString<128>	m_Unknown10;		// +0x10: a text for the clients
		DDWORD			m_nKeyframe;			// +0x90
		bool			m_bVisible;				// +0x94
};

class WaterMeshList : public OwnerPtrList<WaterMesh>
{
	public:

						WaterMeshList() : OwnerPtrList<WaterMesh>(32)	{}	// 0x10039830

		WaterMesh*		Add(char *pName);						// 0x10039930: or the mesh with this name
		void			Clear();								// 0x100399e0

		// These also tell the clients.
		void			Show(char *pName);						// 0x10039a20
		void			Hide(char *pName);						// 0x10039ab0
		void			SetKeyframe(char *pName, DDWORD nKeyframe, float fTime);	// 0x10039b40
		void			SetText(char *pName, char *pText);		// 0x10039bf0

		// Makes an object for each mesh, to save it.
		void			AddSaveObjects(ObjectList *pList);		// 0x10039cc0

		WaterMesh* Find(char *pName)
		{
			for(int i=0; i < m_nItems; i++)
			{
				WaterMesh *pMesh = Get(i);
				if(stricmp(pMesh->m_Name, pName) == 0)
					return pMesh;
			}
			return 0;
		}
};

extern WaterMeshList	g_WaterMeshes;		// 0x10152868

// The code of the special effect: the flowing water.
#define SFX_WATERMESH			0x49		// name ours

// The commands of MID_EFFECT_UPDATE for the water. (The names are ours.)
enum WaterMeshCommand
{
	WATERMESH_SHOW = 1,
	WATERMESH_HIDE,
	WATERMESH_KEYFRAME,
	WATERMESH_TEXT
};


// The size is 0x58.
class CWaterMeshSaveGameObject : public CSaveGameObject
{
	public:

						CWaterMeshSaveGameObject();				// 0x10039d30

		static CWaterMeshSaveGameObject*	Create(ObjectCreateStruct *pStruct);	// 0x100397a0

		virtual void	InitialUpdate(int nType)	{}
		virtual void	Update();											// 0x10039ef0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x10039db0
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10039d50

		class WaterMesh	*m_pMesh;				// +0x54
};

#endif  // __WATERMESH_H__
