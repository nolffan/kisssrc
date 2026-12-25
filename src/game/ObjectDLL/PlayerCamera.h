// PlayerCamera.h -- the debug camera of a player.
//
// object.lto 0x100fc690 to 0x100fcbd0. The names are ours.

#ifndef __PLAYERCAMERA_H__
#define __PLAYERCAMERA_H__

#include "cpp_server_de.h"

#define CAMERA_FIRSTPERSON	5		// 0 to 3: views of the target

// The size is 0x20.
class PlayerCamera
{
	public:

					PlayerCamera();
		void		NextMonster(HCLIENT hClient);		// 0x100fc6c0
		void		PrevMonster(HCLIENT hClient)	{}	// 0x100d3d40
		void		Toggle(HCLIENT hClient);			// 0x100fc750
		void		NextView(HCLIENT hClient);			// 0x100fc830
		void		FindTarget(HCLIENT hClient);		// 0x100fc8e0
		void		UpdateViewPos(HCLIENT hClient, HOBJECT hPlayer);	// 0x100fc920
		void		Save(HMESSAGEWRITE hWrite, DDWORD dwParam);			// 0x100fc9c0
		void		Load(HMESSAGEREAD hRead, DDWORD dwParam);			// 0x100fca50
		void		SetTarget(HCLIENT hClient, HOBJECT hTarget, int nView);	// 0x100fcb10

		void		SetFixed(bool bFixed)	{m_bFixedPos = bFixed;}
		void		SetPos(DVector *pPos)	{VEC_COPY(m_vPos, *pPos);}

		DDWORD		m_Unknown00;
		HOBJECT		m_hTarget;			// +0x04
		bool		m_bOn;				// +0x08
		int			m_nView;			// +0x0c
		bool		m_bFixedPos;		// +0x10
		DVector		m_vPos;				// +0x14
};

#endif  // __PLAYERCAMERA_H__
