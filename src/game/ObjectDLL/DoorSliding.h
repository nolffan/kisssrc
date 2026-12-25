#include "BaseClass.h"
class CDoorSliding : public CBaseClass
{
	public:
		DECLARE_GAMECLASS(CDoorSliding)
		static CDoorSliding* Find(char *pName);
		void Open();
		void Close();
};
