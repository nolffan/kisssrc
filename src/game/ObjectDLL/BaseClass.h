// BaseClass.h -- CBaseClass, the base of nearly all classes of the game.
//
// object.lto. The names of the classes and of the properties are in the
// retail binary. The names of the functions and of the members are ours,
// but for those that the SDK gives.

#ifndef __BASECLASS_H__
#define __BASECLASS_H__

#include "cpp_engineobjects_de.h"
#include "cpp_server_de.h"
#include "physics_lt.h"
#include "common_de.h"

class ObjectCreate;
struct DamageInfo;			// Damage.h

// Each class has these two functions. (The names are ours.)
// FromHandle gives NULL if the object is not of the class.
#define DECLARE_GAMECLASS(name) \
		static name*	FromHandle(HOBJECT &hObject); \
		static name*	Create(ObjectCreateStruct *pStruct);

#define IMPLEMENT_GAMECLASS(name) \
	name* name::FromHandle(HOBJECT &hObject) \
	{ \
		static HCLASS hClass = g_pServerDE->GetClass(#name); \
		HCLASS hObjClass = g_pServerDE->GetObjectClass(hObject); \
		bool bIsClass = false; \
		if(hClass) \
			bIsClass = (g_pServerDE->IsKindOf(hObjClass, hClass) == DTRUE); \
		if(bIsClass) \
			return (name*)g_pServerDE->HandleToObject(hObject); \
		return 0; \
	} \
	name* name::Create(ObjectCreateStruct *pStruct) \
	{ \
		static HCLASS hClass = g_pServerDE->GetClass(#name); \
		return (name*)g_pServerDE->CreateObject(hClass, pStruct); \
	}

extern PhysicsLT	*g_pPhysicsLT;				// 0x1016de64
extern CommonLT		*g_pCommonLT;				// 0x1016de68

extern DVector		g_vZero;					// 0x1016ddf8 (name ours): 0, 0, 0

#define GROUPNAME_LEN		64

// A handle to an object, which the functions get by value. (Name ours.)
class ObjectRef
{
	public:

					ObjectRef(HOBJECT hObject)			{m_hObject = hObject;}			// 0x100ccb10
					ObjectRef(const ObjectRef &other)	{m_hObject = other.m_hObject;}	// 0x100654e0

		HOBJECT		m_hObject;
};


// The size is 0x54.
class CBaseClass : public BaseClass
{
	public:

						CBaseClass(DBYTE nType=OT_NORMAL);
		virtual			~CBaseClass();

		DECLARE_GAMECLASS(CBaseClass)

		void			SetNextUpdate(float fTime)		{g_pServerDE->SetNextUpdate(m_hObject, fTime);}

		DRESULT			SetClipFlags(D_WORD flags);
		DRESULT			SetClipToFlags(D_WORD flags);
		DRESULT			SetDims(DVector *pMin, DVector *pMax, bool bPush)	// 0x100187f0
		{
			HOBJECT hObject = m_hObject;
			PhysicsLT *pPhysics = g_pServerDE->Physics();
			return pPhysics->SetObjectDims(hObject, pMin, pMax, bPush ? 1 : 0);
		}

		// Turns on the vertical axis to a point. (The name is ours.)
		void			TurnToPoint(DVector *pPoint, float fTime, float fRate);	// 0x100d3d50

		virtual DDWORD	EngineMessageFn(DDWORD messageID, void *pData, DFLOAT fData);
		virtual DDWORD	ObjectMessageFn(HOBJECT hSender, DDWORD messageID, HMESSAGEREAD hRead);

		// The engine messages.
		virtual void	PreCreate(ObjectCreate *pCreate, int nType);
		virtual void	InitialUpdate(int nType);
		virtual void	Update()						{}
		virtual void	Unknown6(DDWORD p1, const ObjectRef &hObject, float fForce);
		virtual void	TouchNotify(ObjectRef hObject, float fForce)	{}
		virtual void	LinkBroken(ObjectRef hObject)	{}
		virtual void	ModelStringKey(void *pData)	{}
		virtual void	Crush(ObjectRef hObject)		{}
		virtual void	LoadObject(HMESSAGEREAD hRead, DDWORD dwParam);
		virtual void	SaveObject(HMESSAGEWRITE hWrite, DDWORD dwParam);
		virtual void	AffectPhysics(void *pData)	{}
		virtual void	ParentAttachmentRemoved()		{}
		virtual void	GetForceUpdateObjects(void *pData)	{}
		virtual void	Unknown16()						{}
		virtual void	SetGroup(char *pName);
		virtual void	Unknown18(DDWORD p1)			{}
		virtual void	Unknown19(DDWORD p1)			{}
		virtual void	Unknown20(DamageInfo *pDamage)			{}
		virtual bool	Unknown21()						{return false;}
		virtual bool	Unknown22()						{return false;}
		virtual bool	Unknown23()						{return false;}
		virtual bool	Unknown24()						{return true;}
		virtual DBYTE	Unknown25()						{return false;}		// can a player use it?
		virtual DBYTE	Unknown26();
		virtual DBYTE	Unknown27();

		char			m_GroupName[GROUPNAME_LEN];	// +0x14
};

// These give the object of a handle, or NULL. The handle is a copy, as in retail.
inline CBaseClass*	GetObjectOf(HOBJECT hObject)		{return CBaseClass::FromHandle(hObject);}

#endif  // __BASECLASS_H__
