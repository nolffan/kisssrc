// GibDetail.h -- the number of the gibs that a dead character gives.
//
// object.lto 0x100d6c40 to 0x100d6ca0. The names are ours.

#ifndef __GIBDETAIL_H__
#define __GIBDETAIL_H__

class GibDetail
{
	public:

					GibDetail()		{m_nGibs = 5;}		// 0x100d6c50
		void		Update();							// 0x100d6c60: reads the console variable

		int			m_nGibs;
};

extern GibDetail	g_GibDetail;			// 0x1015bb94

#endif  // __GIBDETAIL_H__
