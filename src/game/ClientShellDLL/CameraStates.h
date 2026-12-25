// CameraStates.h -- what moves the camera: the player, a death, a chase, a scene.
//
// cshell.dll 0x200a8280 to 0x200abc60. The names are ours.

#ifndef __CAMERASTATES_H__
#define __CAMERASTATES_H__

#include "ClientGlobals.h"
#include "HeadBob.h"
#include "Rotation.h"

// The number of the state.
enum CameraStateID
{
	CAMERA_NONE,
	CAMERA_PLAYER,
	CAMERA_SCENE,
	CAMERA_CHASE,
	CAMERA_DEATH
};

// The base class of the states. The size is 0x10.
class CameraState
{
	public:

						CameraState();								// 0x200a8290
		virtual			~CameraState();								// 0x200a82d0
		virtual void	Start();									// 0x200a82e0
		virtual void	Update(float fTime, DVector *pPos, Rotation *pRot, float *pFovX, float *pFovY);	// 0x200a82f0
		virtual void	Stop();										// 0x200a8300
		virtual void	Save(HMESSAGEWRITE hWrite);					// 0x200a8440
		virtual void	Load(HMESSAGEREAD hRead);					// 0x200a8460

		void			ShowPlayer();								// 0x200a8310
		void			HidePlayer();								// 0x200a8320
		void			GetRotation(DRotation *pRot);				// 0x200a8330
		void			GetPos(DVector *pPos);						// 0x200a8350
		void			LimitPitch(bool bLimit);					// 0x200a8370
		void			HideWeapon();								// 0x200a8380
		void			ShowWeapon();								// 0x200a83a0
		void			HideHud();									// 0x200a83c0: and the crosshair
		void			ShowHud();									// 0x200a83e0
		void			SetShift(float x, float y, float z);		// 0x200a8400
		void			GetShift(float *pX, float *pY, float *pZ);	// 0x200a8420

		float			m_fShiftX;			// +0x04: rotations in radians
		float			m_fShiftY;			// +0x08
		float			m_fShiftZ;			// +0x0c
};

// The camera is behind an object, or at a side of it. The size is 0x28.
class ChaseCamera : public CameraState
{
	public:

						ChaseCamera();								// 0x200a8480
		virtual			~ChaseCamera();								// 0x200a84d0
		virtual void	Start();									// 0x200a84e0
		virtual void	Update(float fTime, DVector *pPos, Rotation *pRot, float *pFovX, float *pFovY);	// 0x200a8520
		virtual void	Stop();										// 0x200a8bf0
		virtual void	Save(HMESSAGEWRITE hWrite);					// 0x200a8d20
		virtual void	Load(HMESSAGEREAD hRead);					// 0x200a8da0

		void			SetTarget(const HLOCALOBJ &hObject);		// 0x200a8c00
		void			ClearTarget();								// 0x200a8c10: then the target is the player
		void			NextSide();									// 0x200a8c18
		float			Sway(float fTime, float *pFovX, float *pFovY);	// 0x200a8c40: the camera is in water

		HLOCALOBJ		m_hTarget;			// +0x10
		int				m_nSide;			// +0x14: 0 to 3
		float			m_fSwayX;			// +0x18
		float			m_fSwayY;			// +0x1c
		float			m_fSwayRoll;		// +0x20
		bool			m_bSway;			// +0x24
};

// A cinematic scene gives the camera. The size is 0x30.
class SceneCamera : public CameraState
{
	public:

						SceneCamera();								// 0x200a8e20
		virtual			~SceneCamera();								// 0x200a8e70
		virtual void	Start();									// 0x200a8e80
		virtual void	Update(float fTime, DVector *pPos, Rotation *pRot, float *pFovX, float *pFovY);	// 0x200a8eb0
		virtual void	Stop();										// 0x200a8f20
		virtual void	Save(HMESSAGEWRITE hWrite);					// 0x200a8fb0
		virtual void	Load(HMESSAGEREAD hRead);					// 0x200a9000

		void			SetPos(DVector *pPos, Rotation *pRot);		// 0x200a8f30
		void			SetFOV(float fFov);							// 0x200a8f70: 1 to 120 degrees

		DVector			m_vPos;				// +0x10
		Rotation		m_rRot;				// +0x1c
		float			m_fFov;				// +0x2c
};

// The death of the player. The size is 0x48.
class DeathCamera : public CameraState
{
	public:

						DeathCamera();								// 0x200a9100
		virtual			~DeathCamera();								// 0x200a9150
		virtual void	Start();									// 0x200a9160
		virtual void	Update(float fTime, DVector *pPos, Rotation *pRot, float *pFovX, float *pFovY);	// 0x200a91c0
		virtual void	Stop();										// 0x200a9850
		virtual void	Save(HMESSAGEWRITE hWrite);					// 0x200a9970
		virtual void	Load(HMESSAGEREAD hRead);					// 0x200a9a30

		void			Begin(int p1);								// 0x200a9860
		float			Sway(float fTime, float *pFovX, float *pFovY);	// 0x200a9890

		float			m_fStartTime;		// +0x10
		Rotation		m_rStart;			// +0x14
		DVector			m_vStart;			// +0x24
		bool			m_bFirst;			// +0x30: no frame after the end of the path yet
		float			m_fSwayX;			// +0x34
		float			m_fSwayY;			// +0x38
		float			m_fSwayRoll;		// +0x3c
		bool			m_bSway;			// +0x40
		int				m_nPath;			// +0x44: 0 to 4
};

#define NUM_MOUSE_MOVES		5

// The camera is in the eyes of the player. The size is 0xc4.
class PlayerCamera : public CameraState
{
	public:

						PlayerCamera();								// 0x200a9ae0
		virtual			~PlayerCamera();							// 0x200a9bd0
		virtual void	Start();									// 0x200a9be0
		virtual void	Update(float fTime, DVector *pPos, Rotation *pRot, float *pFovX, float *pFovY);	// 0x200a9d20
		virtual void	Stop();										// 0x200aa170
		virtual void	Save(HMESSAGEWRITE hWrite);					// 0x200aa830
		virtual void	Load(HMESSAGEREAD hRead);					// 0x200aaa50

		void			GetEyePos(DVector *pPos, Rotation *pRot, bool bBob);	// 0x200a9c90
		float			GetRoll(float fRoll, float *pFovX, float *pFovY);		// 0x200aa180
		float			GetSpectatorRoll(float fRoll);				// 0x200aa4f0
		float			Sway(float fTime, float *pFovX, float *pFovY);			// 0x200aa790

		float			m_fStepFrom;		// +0x10: the height of the eyes before a step of a stair
		float			m_fStepSize;		// +0x14
		float			m_fStepStart;		// +0x18: a time
		float			m_fStepTime;		// +0x1c
		bool			m_bStep;			// +0x20
		DVector			m_Unknown24;
		DVector			m_vLast;			// +0x30: the last position
		bool			m_bRollRight;		// +0x3c: the last state of the strafe keys
		bool			m_bRollLeft;		// +0x3d
		float			m_fRollStart;		// +0x40: a time
		float			m_fRollStop;		// +0x44: a time
		float			m_fRoll;			// +0x48
		bool			m_bMouseRight;		// +0x4c: the same for the mouse of a spectator
		bool			m_bMouseLeft;		// +0x4d
		float			m_Unknown50;
		float			m_Unknown54;
		float			m_fMouse[NUM_MOUSE_MOVES];	// +0x58: the last movements of the mouse
		DBYTE			m_Unknown6c;
		float			m_fBobTime;			// +0x70: the change of m_bBob is complete at this time
		bool			m_bBob;				// +0x74
		HeadBob			m_Bob;				// +0x78
		float			m_fSwayX;			// +0xb4
		float			m_fSwayY;			// +0xb8
		float			m_fSwayRoll;		// +0xbc
		bool			m_bSway;			// +0xc0
};

// One position of a path. The size is 0x20.
struct KeyFrame
{
					KeyFrame();						// 0x200ab8a0

	void			Save(HMESSAGEWRITE hWrite);		// 0x200ab8c0
	void			Load(HMESSAGEREAD hRead);		// 0x200ab900

	float			m_fTime;			// +0x00
	DVector			m_vPos;				// +0x04
	Rotation		m_rRot;				// +0x10
};

// A path of the camera, from a file. The size is 0x18.
class KeyFramePath
{
	public:

					KeyFramePath();					// 0x200ab940
					~KeyFramePath();				// 0x200ab960

		bool		Load(char *pFilename);			// 0x200ab990: always false
		void		Free();							// 0x200aba70
		void		Start();						// 0x200abaa0
		void		Update(float fTime, DVector *pPos, Rotation *pRot);		// 0x200abab0
		void		Save(HMESSAGEWRITE hWrite);		// 0x200abbe0
		void		Load(HMESSAGEREAD hRead);		// 0x200abc20

		int			m_nFrames;				// +0x00
		int			m_Unknown04;			// from the file
		KeyFrame	*m_pFrames;				// +0x08
		float		m_fTime;				// +0x0c
		int			m_nFrame;				// +0x10
		bool		m_bPlaying;				// +0x14
};

void	InitCamera();									// 0x200aacd0
void	UpdateCameraState(DVector *pPos, Rotation *pRot, float *pFovX, float *pFovY);	// 0x200aade0
void	TermCamera();									// 0x200aaee0
void	GetCameraStatePos(DVector *pPos);				// 0x200aaf50
void	GetCameraStateRotation(Rotation *pRot);			// 0x200aaf70
void	GetViewRotation(Rotation *pRot);				// 0x200aafa0: without the recoil of the weapon
void	SetViewRotation(Rotation rRot);					// 0x200aafd0
void	GetCameraStateFOV(float *pFovX, float *pFovY);	// 0x200ab000
bool		IsPlayerCamera();								// 0x200ab020
void	StartPlayerCamera();							// 0x200ab040
void	StartSceneCamera();								// 0x200ab060
void	SetSceneCamera(DVector *pPos, Rotation *pRot);	// 0x200ab0f0
void	SetSceneFOV(float fFov);						// 0x200ab110
void	StopSceneCamera();								// 0x200ab130: the state before the scene
bool	ToggleChaseCamera(int nSide);					// 0x200ab150: 4 = the camera of the player. Tells if that one is active
void	ReadChaseCamera(HMESSAGEREAD hRead);			// 0x200ab1c0
void	StartDeathCamera(int p1);						// 0x200ab270
void	SetStateShift(float x, float y, float z);		// 0x200ab290
void	GetStateShift(float *pX, float *pY, float *pZ);	// 0x200ab2c0
void	ResetCameraShift();								// 0x200ab2f0
void	UpdateCameraShift(float fTime);					// 0x200ab330
void	ShakeCamera(DVector *pPos, float fSize);		// 0x200ab420: an explosion at pPos
void	SetCameraShift(float x, float y, float z);		// 0x200ab4d0: a rotation in radians for each frame
void	SaveCamera(HMESSAGEWRITE hWrite);				// 0x200ab4f0
void	LoadCamera(HMESSAGEREAD hRead);					// 0x200ab640
void	SetCameraState(int nState);						// 0x200ab780: CAMERA_
void	SaveCameraState(HMESSAGEWRITE hWrite, CameraState *pState);	// 0x200ab800
void	LoadCameraState(HMESSAGEREAD hRead, CameraState *pState);	// 0x200ab840
void	FreezeCamera();									// 0x200ab870
void	UnfreezeCamera();								// 0x200ab880
bool	IsCameraFrozen();								// 0x200ab890

#endif  // __CAMERASTATES_H__
