// Canvas.h -- an object that draws many sprites itself.
//
// cshell.dll 0x2006d680 to 0x2006fbe0. The names are ours. A particle with a
// sprite of a canvas does not need an object of the engine.

#ifndef __CANVAS_H__
#define __CANVAS_H__

#include "EffectPool.h"
#include "Particle.h"
#include "canvas_de.h"


// A sprite of a canvas, and the particle that moves it. The size is 0x58.
class CanvasParticle : public Particle
{
	public:

						CanvasParticle()		{Reset();}
		virtual			~CanvasParticle()		{Release();}			// 0x2006da50
		virtual void	Update(float fTime);							// 0x2006d680
		virtual void	Reset();										// 0x2006d720
		virtual void	Release();										// 0x2006d770

		void			SetColor(float r, float g, float b, float a)
		{
			m_vColor.x = r;
			m_vColor.y = g;
			m_vColor.z = b;
			m_fAlpha = a;
		}

		DVector			m_vPos;						// +0x10
		Rotation		m_Rot;						// +0x1c
		float			m_fAngle;					// +0x2c
		DVector			m_vScale;					// +0x30
		DVector			m_vColor;					// +0x3c
		float			m_fAlpha;					// +0x48
		DDWORD			m_dwFlags;					// +0x4c
		HCANVASSPRITE	m_hSprite;					// +0x50
		Canvas			*m_pCanvas;					// +0x54
};

// An item of a pool that is also in a list with two directions. The size is 0x14.
class LinkedItem : public EffectItem
{
	public:

						LinkedItem()			{m_bUsed = false; m_pNextFree = 0; m_pNext = 0;}

		virtual void	Init()					{}						// 0x2006da10
		virtual void	Term()					{m_pNext = 0; m_pPrev = 0;}			// 0x2006da20

		LinkedItem		*m_pNext;					// +0x0c
		LinkedItem		*m_pPrev;					// +0x10
};

// The size is 0x6c.
class CanvasSprite : public CanvasParticle, public LinkedItem
{
	public:

						CanvasSprite()			{Reset();}				// 0x2006d9d0
		virtual			~CanvasSprite()			{Release();}			// 0x2006daa0

		virtual void	Init()					{CanvasParticle::Reset();}		// 0x2006db10
		virtual void	Term()					{CanvasParticle::Release();}	// 0x2006db20
};

// A pool with a list of the items in use. The size is 0x18.
template<class T>
class LinkedPool : public Pool<T>
{
	public:

						LinkedPool(int nMax)
		{
			m_pHead = 0;
			m_pTail = 0;
			Create(nMax);
			m_nItems = 0;
		}

						~LinkedPool()			{FreeAll();}

		bool			Add(T *pItem)
		{
			if(pItem < m_pItems || pItem - m_pItems >= m_nMax)
				return false;

			if(m_pHead && m_pTail)
			{
				m_pHead->m_pPrev = pItem;
				pItem->m_pNext = m_pHead;
				pItem->m_pPrev = 0;
				m_pHead = pItem;
				m_nItems++;
			}
			else
			{
				m_pHead = pItem;
				pItem->m_pPrev = 0;
				m_pHead->m_pNext = 0;
				m_pTail = pItem;
				pItem->m_pPrev = 0;
				m_pTail->m_pNext = 0;
				m_nItems = 1;
			}
			return true;
		}

		void			RemoveTail()
		{
			T *pOld = m_pTail;
			if(!pOld)
				return;
			m_pTail = (T*)pOld->m_pPrev;
			Free(pOld);
			if(m_pTail)
				m_pTail->m_pNext = 0;
			else
				m_pHead = 0;
			m_nItems--;
		}

		bool			Remove(T *pItem)
		{
			if(!m_pHead || !m_pTail)
				return false;
			if(pItem < m_pItems || pItem - m_pItems >= m_nMax)
				return false;

			if(pItem == m_pHead)
			{
				T *pOld = m_pHead;
				m_pHead = (T*)pOld->m_pNext;
				Free(pOld);
				if(m_pHead)
					m_pHead->m_pPrev = 0;
				else
					m_pTail = 0;
				m_nItems--;
				return true;
			}
			if(pItem == m_pTail)
			{
				T *pOld = m_pTail;
				m_pTail = (T*)pOld->m_pPrev;
				Free(pOld);
				if(m_pTail)
					m_pTail->m_pNext = 0;
				else
					m_pHead = 0;
				m_nItems--;
				return true;
			}

			if(pItem->m_pNext && pItem->m_pPrev)
			{
				pItem->m_pPrev->m_pNext = pItem->m_pNext;
				pItem->m_pNext->m_pPrev = pItem->m_pPrev;
				Free(pItem);
				m_nItems--;
				return true;
			}
			return false;
		}

		void			FreeAll()
		{
			if(!m_pTail && !m_pHead)
				return;

			T *pItem = m_pHead;
			while(pItem)
			{
				T *pNext = (T*)pItem->m_pNext;
				Free(pItem);
				m_nItems--;
				pItem = pNext;
			}
			m_pTail = 0;
			m_pHead = 0;
		}

		T				*m_pHead;					// +0x0c
		T				*m_pTail;					// +0x10
		int				m_nItems;					// +0x14
};

// The size is 0xc.
class Canvas
{
	public:

						Canvas(int nMax);								// 0x2006d890
						~Canvas();										// 0x2006dbe0

		virtual CanvasSprite*	Alloc();								// 0x2006deb0
		virtual bool	Remove(CanvasSprite *pSprite);					// 0x2006def0
		virtual bool	Add(CanvasSprite *pSprite);						// 0x2006e050
		virtual void	Update(float fTime);							// 0x2006e2c0
		virtual void	Move(DVector *pPos, DRotation *pRot, float fTime);	// 0x2006e100
		virtual void	DrawAll(ICanvasDraw *pDraw, HLOCALOBJ hObject, void *pUser);	// 0x2006e460
		virtual void	Draw(ICanvasDraw *pDraw, HLOCALOBJ hObject, void *pUser);		// 0x2006e480
		// All the sprites have the kind of the first sprite.
		virtual void	DrawSame(ICanvasDraw *pDraw, HLOCALOBJ hObject, void *pUser);	// 0x2006e520
		virtual int		GetCount();										// 0x2006db30
		virtual CanvasSprite*	GetFirst();								// 0x2006db40
		virtual void	Clear();										// 0x2006db50

		ObjectRef		m_Object;					// +0x04
		LinkedPool<CanvasSprite>	*m_pSprites;	// +0x08
};

extern int		g_nMaxCanvasSprites;		// 0x201bf2c8: the largest number of sprites
extern bool		g_bDrawBiased;				// 0x2010e744

// pUser is the Canvas.
void	DrawCanvas(ICanvasDraw *pDraw, HLOCALOBJ hObject, void *pUser);			// 0x2006f590
void	DrawAllCanvas(ICanvasDraw *pDraw, HLOCALOBJ hObject, void *pUser);		// 0x2006fbc0
// pUser is not used: the canvas is one sprite.
void	DrawSpriteCanvas(ICanvasDraw *pDraw, HLOCALOBJ hObject, void *pUser);	// 0x2006ed80

Canvas*	CreateCanvas(DVector *pPos, DRotation *pRot, char *pSprite, DDWORD dwFlags, CanvasDrawFn pfnDraw, int nMax);	// 0x2006dc50

// Draws a sprite that turns to the camera.
void	DrawCameraSprite(ICanvasDraw *pDraw, CanvasView *pView, DVector *pPos, DVector *pScale, DVector *pColor, DDWORD dwFlags, HCANVASSPRITE hSprite, float fAlpha, float fAngle);	// 0x2006e5e0
// Draws a sprite with a rotation.
void	DrawWorldSprite(ICanvasDraw *pDraw, CanvasView *pView, DVector *pPos, DRotation *pRot, DVector *pScale, DVector *pColor, DDWORD dwFlags, HCANVASSPRITE hSprite, float fAlpha, float fAngle);	// 0x2006f620
void	RotationToMatrix(DRotation *pRot, DMatrix *pMat);						// 0x2006fa90

#endif  // __CANVAS_H__
