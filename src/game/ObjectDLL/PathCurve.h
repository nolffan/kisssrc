// PathCurve.h -- PathCurve, a smooth curve through the points of a path. Not complete.
//
// object.lto 0x10103380 to 0x10103940. The names of the functions and of the members are ours.

#ifndef __PATHCURVE_H__
#define __PATHCURVE_H__

#include "cpp_server_de.h"

// The size is 0x4c.
class PathCurve
{
	public:

						PathCurve();							// 0x10103380
						~PathCurve();							// 0x101033b0

		// Next goes to the next part of the path. The curve ends at pPos.
		void			Start(float fStep, DVector *pPos0, DVector *pPos1, DVector *pPos2);	// 0x10103400
		void			Next(float fStep, DVector *pPos);		// 0x10103660
		float			GetLength();							// 0x101037e0
		void			GetPos(float fTime, DVector *pPos);		// 0x10101d10

		void			Save(HMESSAGEWRITE hWrite);				// 0x101037f0
		void			Load(HMESSAGEREAD hRead);				// 0x10103870

		DDWORD			m_Unknown00[0x13];
};

#endif  // __PATHCURVE_H__
