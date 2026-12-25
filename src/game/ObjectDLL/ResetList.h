// ResetList.h -- the functions that the server shell calls to clear the lists of the game.
//
// object.lto 0x100ff880. The names are ours.

#ifndef __RESETLIST_H__
#define __RESETLIST_H__

// A static object of this class adds a function that PreStartWorld calls.
class PreStart
{
	public:

		PreStart(void (*pFn)());			// 0x100ff880
};

#endif  // __RESETLIST_H__
