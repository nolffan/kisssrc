// CinematicPointCamera.h -- CCinematicPointCamera, a point of the path of a camera.
//
// object.lto 0x100c3c70 to 0x100c3f70. The names of the functions and of the members are ours.

#ifndef __CINEMATICPOINTCAMERA_H__
#define __CINEMATICPOINTCAMERA_H__

#include "CinematicPath.h"

// The size is 0x74.
class CCinematicPointCamera : public CCinematicPoint
{
	public:

						CCinematicPointCamera(DBYTE nType=OT_NORMAL);	// 0x100c3d40
		virtual			~CCinematicPointCamera();						// 0x100c3d90

		DECLARE_GAMECLASS(CCinematicPointCamera)
		DECLARE_FROMOBJECT(CCinematicPointCamera)				// 0x100c3ce0

		virtual void	PreCreate(ObjectCreate *pCreate, int nType);		// 0x100c3da0
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);		// 0x100c3f30
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);	// 0x100c3ef0

		bool			IsSmooth();								// 0x100c3e30
		float			GetTravelTime();						// 0x100c3e40

		float			m_fTravelTime;			// +0x6c: 0 to 100 seconds
		bool			m_bSmooth;				// +0x70
};

// The values of a point of a path. If it is not a point of a camera: true and 1.0.
bool	IsPathSmooth(CCinematicPath *pPath, int i);				// 0x100c3e50
float	GetPathTravelTime(CCinematicPath *pPath, int i);		// 0x100c3ea0

#endif  // __CINEMATICPOINTCAMERA_H__
