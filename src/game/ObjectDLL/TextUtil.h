// TextUtil.h -- reads words and numbers from text. (The names are ours.)
//
// object.lto 0x10103940 to 0x10103c50.

#ifndef __TEXTUTIL_H__
#define __TEXTUTIL_H__

// Cuts the text into words and gives the number of the words. A word can have
// spaces if it is in quotation marks. The function does not limit the count.
int		ParseArgs(char *pText, char **ppArgs);		// 0x10103940

// These give false if the text is not a number.
bool	ParseUnsignedFloat(char *pText, float *pVal);	// 0x101039d0
bool	ParseInt(char *pText, int *pVal);				// 0x10103ab0: no sign
bool	ParseFloat(char *pText, float *pVal);			// 0x10103b20

#endif  // __TEXTUTIL_H__
