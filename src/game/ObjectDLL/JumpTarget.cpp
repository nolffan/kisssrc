// JumpTarget.cpp -- CJumpTarget, the place where a jump of CJumpStart ends.
//
// object.lto 0x1008f370 to 0x1008f460.

#include "BaseClass.h"

class CJumpTarget : public CBaseClass
{
	public:

						CJumpTarget();								// 0x1008f3e0
						~CJumpTarget();								// 0x1008f420

		virtual void	InitialUpdate(int nType);						// 0x1008f430
		virtual void	Update()	{g_pServerDE->RemoveObject(m_hObject);}
};

BEGIN_CLASS(CJumpTarget)
	ADD_COLORPROP_FLAG(Color, 255.0f, 0.0f, 255.0f, PF_HIDDEN)
END_CLASS_DEFAULT_FLAGS(CJumpTarget, CBaseClass, NULL, NULL, CF_ALWAYSLOAD)


CJumpTarget::CJumpTarget() : CBaseClass(OT_NORMAL)
{
}


CJumpTarget::~CJumpTarget()
{
}


void CJumpTarget::InitialUpdate(int nType)
{
	CBaseClass::InitialUpdate(nType);
	g_pServerDE->SetNextUpdate(m_hObject, 1.0f);
}
