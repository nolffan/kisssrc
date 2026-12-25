// CitySquareFountain.h -- CCitySquareFountain, the fountain of the city square.
//
// object.lto 0x100382b0 to 0x10038a70. The names of the functions and of the members are ours.

#ifndef __CITYSQUAREFOUNTAIN_H__
#define __CITYSQUAREFOUNTAIN_H__

#include "BaseClass.h"
#include "StrCopy.h"

// The size is 0xb4.
class CCitySquareFountain : public CBaseClass
{
	public:

						CCitySquareFountain();					// 0x10038350
		virtual			~CCitySquareFountain();					// 0x100383a0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x100383c0
		virtual void	InitialUpdate(int nType);							// 0x10038510
		virtual void	Update();											// 0x10038610
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x10038960
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x10038890

		// These are for the only fountain of the level.
		static void		Start();								// 0x100387c0
		static void		Stop();									// 0x100387f0
		static void		HideWater();							// 0x10038830
		static void		ShowWater();							// 0x10038840

		void			RunOffScript();							// 0x10038810
		void			RunOnScript();							// 0x10038820
		void			SetWaterHeight(float fHeight);			// 0x10038850

		bool			m_bShowWater;			// +0x54
		FixedString<16>	m_FlamesOffScript;		// +0x55
		FixedString<16>	m_FlamesOnScript;		// +0x65
		float			m_fAngle;				// +0x78
		DVector			m_vWater;				// +0x7c: these four points give a height
		DVector			m_vRailing;				// +0x88
		DVector			m_vGround;				// +0x94
		DVector			m_vPedestal;			// +0xa0
		bool			m_bMoving;				// +0xac
		float			m_fTime;				// +0xb0
};

#endif  // __CITYSQUAREFOUNTAIN_H__
