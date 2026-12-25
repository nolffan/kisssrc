// FormatName.h -- a name with a fixed size that a format makes.
//
// cshell.dll 0x2004a4a0. The names are ours.

#ifndef __FORMATNAME_H__
#define __FORMATNAME_H__

#include <stdarg.h>
#include <stdio.h>

// The size is 0x100.
class FormatName
{
	public:

						FormatName(char *pFormat, ...)				// 0x2004a4a0
		{
			va_list args;
			va_start(args, pFormat);
			_vsnprintf(m_Text, sizeof(m_Text), pFormat, args);
			va_end(args);
			m_Text[sizeof(m_Text)-1] = 0;
		}

		void			Set(char *pText)
		{
			if(pText && pText[0])
			{
				strncpy(m_Text, pText, sizeof(m_Text)-1);
				m_Text[sizeof(m_Text)-1] = 0;
			}
			else
				m_Text[0] = 0;
		}

		char			m_Text[0x100];
};

#endif  // __FORMATNAME_H__
