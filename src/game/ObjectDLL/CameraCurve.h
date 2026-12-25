// CameraCurve.h -- the curves of the cinematic camera, and the math of them.
//
// object.lto 0x100c6920 to 0x100c73b0 (the circle and the cubic functions) and
// 0x10101060 to 0x10101f70 (CameraCurve). The names are ours.

#ifndef __CAMERACURVE_H__
#define __CAMERACURVE_H__

#include "cpp_server_de.h"
#include "Rotation.h"
#include "VectorNorm.h"

// a*x + b*y + c*z + d = 0.
class CurvePlane
{
	public:

					CurvePlane()	{}
					CurvePlane(Vector3 *pNormal, DVector *pPoint) : m_vNormal(*pNormal)
					{
						m_fDist = -m_vNormal.DotPtr(pPoint);
					}

		// The point that is in the three planes. The planes must not be parallel.
		void		Intersect(CurvePlane *pPlane2, CurvePlane *pPlane3, DVector *pPoint);	// 0x100c6ec0

		// The parts of the equation: 0 to 2, and 3 for the distance.
		float&		At(int i)		{return ((float*)this)[i];}

		Vector3		m_vNormal;				// +0x00
		float		m_fDist;				// +0x0c
};

// The circle through three points. The size is 0x34.
class CircleArc
{
	public:

		// False if the points are on a line. The angle of the first point is 0. Gives the
		// angles of the two other points.
		bool		Set(DVector *p1, DVector *p2, DVector *p3, float *pAngle2, float *pAngle3);	// 0x100c6920
		void		GetTangent(float fAngle, DVector *pDir);		// 0x100c6e70

		DVector		m_vCenter;				// +0x00
		float		m_fRadius;				// +0x0c
		Vector3		m_vX;					// +0x10: to the first point
		Vector3		m_vY;					// +0x1c
		Vector3		m_vNormal;				// +0x28
};

// a*t^3 + b*t^2 + c*t + d. The size is 0x10.
class Cubic
{
	public:

		void		Set(float fPos1, float fPos2, float fVel1, float fVel2, float fTime);	// 0x100c7080
		void		SetLine(float fPos1, float fPos2, float fTime);	// 0x100c7120
		float		Get(float fTime);								// 0x100c7160
		void		Save(HMESSAGEWRITE hWrite);						// 0x100c7180
		void		Load(HMESSAGEREAD hRead);						// 0x100c71e0

		float		m_a;					// +0x00
		float		m_b;					// +0x04
		float		m_c;					// +0x08
		float		m_d;					// +0x0c
};

// One Cubic for each axis. The size is 0x30.
class Cubic3
{
	public:

		void		Set(DVector *pPos1, DVector *pPos2, DVector *pVel1, DVector *pVel2, float fTime);	// 0x100c7230
		void		SetLine(DVector *pPos1, DVector *pPos2, float fTime);	// 0x100c72b0
		void		Get(float fTime, DVector *pPos);				// 0x100c7300
		void		Save(HMESSAGEWRITE hWrite);						// 0x100c7350
		void		Load(HMESSAGEREAD hRead);						// 0x100c7380

		Cubic		m_x;					// +0x00
		Cubic		m_y;					// +0x10
		Cubic		m_z;					// +0x20
};

// A place of the camera. The size is 0x1c.
struct CameraPlace
{
					CameraPlace()		{ROT_INIT(m_rRot);}

	DVector			m_vPos;					// +0x00
	DRotation		m_rRot;					// +0x0c
};

// A point of the curve. The size is 0x38.
struct CameraPoint
{
					CameraPoint()		{ROT_INIT(m_rRot);}

	void			Set(CameraPlace *pPlace)
	{
		m_vPos = pPlace->m_vPos;
		*(DRotation*)&m_rRot = pPlace->m_rRot;
	}
	void			SetAngles()			{m_rRot.GetYawPitch(&m_fYaw, &m_fPitch);}

	void			Save(HMESSAGEWRITE hWrite);						// 0x10101e60
	void			Load(HMESSAGEREAD hRead);						// 0x10101ef0

	DVector			m_vPos;					// +0x00
	DVector			m_vVel;					// +0x0c
	Rotation		m_rRot;					// +0x18
	float			m_fYaw;					// +0x28
	float			m_fPitch;				// +0x2c
	float			m_fYawVel;				// +0x30
	float			m_fPitchVel;			// +0x34
};

// A smooth motion through points. The object knows three points: the start and the end of
// the motion, and the point after that. The size is 0x6c.
class CameraCurve
{
	public:

					CameraCurve();										// 0x101010b0
					~CameraCurve();										// 0x101033b0

		// A motion on a line, which does not continue.
		void		StartLine(CameraPlace *pPlace1, float fTime, CameraPlace *pPlace2);		// 0x10101130
		void		Start(CameraPlace *pPlace1, float fTime1, CameraPlace *pPlace2,
						float fTime2, CameraPlace *pPlace3);			// 0x101011c0

		// Goes to the next part of the motion. The parameters give a new third point.
		void		Next(float fTime, CameraPlace *pPlace);				// 0x10101750
		void		NextLast();											// 0x10101b70

		void		GetPos(float fTime, DVector *pPos);					// 0x10101d10
		float		GetYaw(float fTime);								// 0x10101d30
		float		GetPitch(float fTime);								// 0x10101d40

		void		Save(HMESSAGEWRITE hWrite);							// 0x10101d50
		void		Load(HMESSAGEREAD hRead);							// 0x10101de0

		CameraPoint	*m_pPoint1;				// +0x00
		float		m_fTime1;				// +0x04: from the first point to the second
		float		m_fLength1;				// +0x08
		CameraPoint	*m_pPoint2;				// +0x0c
		float		m_fTime2;				// +0x10
		float		m_fLength2;				// +0x14
		CameraPoint	*m_pPoint3;				// +0x18
		Cubic3		m_Pos;					// +0x1c
		Cubic		m_Yaw;					// +0x4c
		Cubic		m_Pitch;				// +0x5c
};

#endif  // __CAMERACURVE_H__
