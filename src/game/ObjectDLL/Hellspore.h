#include "BaseClass.h"
class CHellspore : public CBaseClass
{
	public:
		static CHellspore* Find(char *pName);
		void Start();
		void Stop();
};
