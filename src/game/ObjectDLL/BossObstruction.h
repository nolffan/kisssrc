// BossObstruction.h -- CBossObstruction and CBossObstructionCircle, what a boss must walk around.
//
// object.lto 0x10022ea0 to 0x10023860. The names are ours, but for the names
// of the classes and of the properties.

#ifndef __BOSSOBSTRUCTION_H__
#define __BOSSOBSTRUCTION_H__

#include "BaseClass.h"

// The size is 0x54.
class CBossObstruction : public CBaseClass
{
	public:

						CBossObstruction();
		virtual			~CBossObstruction();

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);
		virtual void	InitialUpdate(int nType);
		virtual bool	IsBlocking(DVector *pFrom, DVector *pTo);	// 0x100231e0: slot 28
		virtual void	GetSides(DVector *pPos, DVector *pUnused, DVector *pSide1, DVector *pSide2);	// 0x100231f0: slot 29
};

// The size is 0x68.
class CBossObstructionCircle : public CBossObstruction
{
	public:

						CBossObstructionCircle();
		virtual			~CBossObstructionCircle();

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);
		virtual void	InitialUpdate(int nType);
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);
		virtual bool	IsBlocking(DVector *pFrom, DVector *pTo);
		virtual void	GetSides(DVector *pPos, DVector *pUnused, DVector *pSide1, DVector *pSide2);

		DVector			m_vPos;					// +0x54
		float			m_fRadius;				// +0x60
		float			m_fRadiusSqr;			// +0x64
};

// The obstructions of the level.
class BossObstructionList
{
	public:

						BossObstructionList()
		{
			m_nItems = 0;
			m_nMax = 8;
			m_pItems = new CBossObstruction*[8];
		}

						~BossObstructionList()		{Free();}

		void			Free()
		{
			if(m_pItems)
			{
				delete[] m_pItems;
				m_pItems = 0;
			}
		}

		void			Reset()
		{
			Free();
			m_nMax = 8;
			m_pItems = new CBossObstruction*[8];
			m_nItems = 0;
		}

		void			Add(CBossObstruction *pItem)
		{
			if(!pItem)
				return;

			if(m_nItems >= m_nMax)
			{
				m_nMax *= 2;
				CBossObstruction **pNew = new CBossObstruction*[m_nMax*2];		// retail makes two times the necessary size
				for(int i=0; i < m_nItems; i++)
					pNew[i] = m_pItems[i];
				if(m_pItems)
					delete[] m_pItems;
				m_pItems = pNew;
			}
			m_pItems[m_nItems] = pItem;
			m_nItems++;
		}

		int				Find(CBossObstruction *pItem)
		{
			for(int i=0; i < m_nItems; i++)
			{
				if(m_pItems[i] == pItem)
					return i;
			}
			return -1;
		}

		void			Remove(CBossObstruction *pItem)
		{
			if(!pItem)
				return;

			int i = Find(pItem);
			if(i != -1)
			{
				m_pItems[i] = m_pItems[m_nItems-1];
				m_nItems--;
			}
		}

		int					m_nItems;			// 0x10150768
		int					m_nMax;				// 0x1015076c
		CBossObstruction	**m_pItems;			// 0x10150770
};

extern BossObstructionList	g_BossObstructions;	// 0x10150768

#endif  // __BOSSOBSTRUCTION_H__
