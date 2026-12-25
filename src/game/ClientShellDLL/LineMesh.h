// LineMesh.h -- lines between points that the server sends. It is for tests of the level.
//
// cshell.dll 0x20061650 to 0x200620e0. The names are ours.

#ifndef __LINEMESH_H__
#define __LINEMESH_H__

#include "SfxMgr.h"

#define SFX_LINEMESH		0x3b

#define LINEMESH_STRIP		0x01	// each point goes to the next. Without it, two points are a line
#define LINEMESH_COMPRESSED	0x02
#define LINEMESH_FLAG10		0x04	// the object has the flag 0x10
#define LINEMESH_REMOVE		0x08

#define MAX_LINEPOINTS		16

// The size is 0xd8.
class LineMesh : public ActiveItem
{
	public:

						LineMesh()			{Init();}				// 0x20061aa0
						~LineMesh();								// 0x20061b00

		virtual void	Init()										// 0x20061ac0
		{
			m_hObject = 0;
			m_hLines = 0;
		}
		virtual void	Term();										// 0x20061ad0

		void			Setup(HLOCALOBJ hObject, DVector *pPoints, int nPoints, DBYTE nSprite, DBYTE nFlags);	// 0x20061b30

		HLOCALOBJ		m_hObject;					// +0x10
		HLOCALOBJ		m_hLines;					// +0x14
		DDWORD			m_Unknown18[48];
};

class LineMeshCreator : public PoolCreatorBase<LineMesh>
{
	public:

						LineMeshCreator()	{m_pPool = new ActivePool<LineMesh>(256);}	// 0x200616c0
						~LineMeshCreator()	{DeletePool();}			// 0x200617f0

		virtual void	Create(ObjectRef &object, DBYTE nId, HMESSAGEREAD hMessage);	// 0x20061820
		virtual void	OnObjectRemove(ObjectRef &object);			// 0x200619d0
		// Clear: 0x20061970

		void			AddMesh(HLOCALOBJ hObject, DVector *pPoints, int nPoints, DBYTE nSprite, DBYTE nFlags);	// 0x20061900
};

#endif  // __LINEMESH_H__
