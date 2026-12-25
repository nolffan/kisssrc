// KeyNames.cpp -- the names and the characters of the keys.
//
// cshell.dll 0x200e4130 to 0x200e4810. The names of the functions are ours.

#include <windows.h>
#include "KeyNames.h"

// From '!' to 'z'. The name of '?' is wrong in retail.
static char	g_CharNames[][4] =		// 0x201244b8
{
	"!", "\"", "#", "$", "%", "&", "'", "(", ")", "*", "+", ",",
	"-", ".", "/", "0", "1", "2", "3", "4", "5", "6", "7", "8",
	"9", ":", ";", "<", "=", ">", ">", "@", "A", "B", "C", "D",
	"E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P",
	"Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z", "[", "\\",
	"]", "^", "_", "`", "a", "b", "c", "d", "e", "f", "g", "h",
	"i", "j", "k", "l", "m", "n", "o", "p", "q", "r", "s", "t",
	"u", "v", "w", "x", "y", "z", "{", "|", "}", "~",
};


char* GetKeyName(int nKey)
{
	if((nKey >= '!' && nKey <= 'Z') || (nKey >= 'a' && nKey <= 'z'))
		return g_CharNames[KeyToChar(nKey) - '!'];

	switch(nKey)
	{
		case VK_LBUTTON:
			return "Left Mouse Button";
		case VK_RBUTTON:
			return "Right Mouse Button";
		case VK_MBUTTON:
			return "Middle Mouse Button";
		case VK_BACK:
			return "Backspace";
		case VK_TAB:
			return "Tab";
		case VK_RETURN:
			return "Return";
		case VK_PAUSE:
			return "Pause";
		case VK_CAPITAL:
			return "Caps Lock";
		case VK_ESCAPE:
			return "Escape";
		case VK_SPACE:
			return "SPACE";
		case VK_END:
			return "End";
		case VK_HOME:
			return "Home";
		case VK_LEFT:
			return "Left";
		case VK_UP:
			return "Up";
		case VK_RIGHT:
			return "Right";
		case VK_DOWN:
			return "Down";
		case VK_PRINT:
			return "Print Screen";
		case VK_INSERT:
			return "Insert";
		case VK_DELETE:
			return "Delete";
		case VK_HELP:
			return "Help";
		case VK_NUMPAD0:
			return "Numpad 0";
		case VK_NUMPAD1:
			return "Numpad 1";
		case VK_NUMPAD2:
			return "Numpad 2";
		case VK_NUMPAD3:
			return "Numpad 3";
		case VK_NUMPAD4:
			return "Numpad 4";
		case VK_NUMPAD5:
			return "Numpad 5";
		case VK_NUMPAD6:
			return "Numpad 6";
		case VK_NUMPAD7:
			return "Numpad 7";
		case VK_NUMPAD8:
			return "Numpad 8";
		case VK_NUMPAD9:
			return "Numpad 9";
		case VK_MULTIPLY:
			return "Numpad *";
		case VK_ADD:
			return "Numpad +";
		case VK_SUBTRACT:
			return "Numpad -";
		case VK_DECIMAL:
			return "Numpad .";
		case VK_DIVIDE:
			return "Numpad \\";
		case VK_F1:
			return "F1";
		case VK_F2:
			return "F2";
		case VK_F3:
			return "F3";
		case VK_F4:
			return "F4";
		case VK_F5:
			return "F5";
		case VK_F6:
			return "F6";
		case VK_F7:
			return "F7";
		case VK_F8:
			return "F8";
		case VK_F9:
			return "F9";
		case VK_F10:
			return "F10";
		case VK_F11:
			return "F11";
		case VK_F12:
			return "F12";
		case VK_NUMLOCK:
			return "Numlock";
		case VK_SCROLL:
			return "Scroll Lock";
		case VK_LSHIFT:
			return "Left Shift";
		case VK_RSHIFT:
			return "Right Shift";
		case VK_LCONTROL:
			return "Left Control";
		case VK_RCONTROL:
			return "Right Control";
		case 0xb0:
			return "Left Mouse Double Click";
		case 0xb1:
			return "Right Mouse Double Click";
		case 0xb2:
			return "Middle Mouse Double Click";
		case 0xc0:
			return "~";
		default:
			return "NONE";
	}
}


char KeyToChar(int nKey)
{
	bool bShift = ((WORD)GetKeyState(VK_SHIFT) >> 15) & 1;
	bool bCaps = GetKeyState(VK_CAPITAL) & 1;
	bool bNum = GetKeyState(VK_NUMLOCK) & 1;
	bool bUpper = (bCaps && !bShift) || (!bCaps && bShift);

	if(nKey >= 'A' && nKey <= 'Z' && !bUpper)
	{
		nKey += 0x20;
		return nKey;
	}

	if(nKey >= '0' && nKey <= '9' && bShift)
	{
		switch(nKey)
		{
			case '0':
				nKey = ')';
				break;
			case '1':
				nKey = '!';
				break;
			case '2':
				nKey = '@';
				break;
			case '3':
				nKey = '#';
				break;
			case '4':
				nKey = '$';
				break;
			case '5':
				nKey = '%';
				break;
			case '6':
				nKey = '^';
				break;
			case '7':
				nKey = '&';
				break;
			case '8':
				nKey = '*';
				break;
			case '9':
				nKey = '(';
				break;
		}
	}
	else if((nKey >= 0xba && nKey <= 0xbf) || (nKey >= 0xdb && nKey <= 0xde))
	{
		switch(nKey)
		{
			case 0xba:
				nKey = bShift ? ':' : ';';
				break;
			case 0xbb:
				nKey = bShift ? '+' : '=';
				break;
			case 0xbc:
				nKey = bShift ? '<' : ',';
				break;
			case 0xbd:
				nKey = bShift ? '_' : '-';
				break;
			case 0xbe:
				nKey = bShift ? '>' : '.';
				break;
			case 0xbf:
				nKey = bShift ? '?' : '/';
				break;
			case 0xdb:
				nKey = bShift ? '{' : '[';
				break;
			case 0xdc:
				nKey = bShift ? '|' : '\\';
				break;
			case 0xdd:
				nKey = bShift ? '}' : ']';
				break;
			case 0xde:
				nKey = bShift ? '"' : '\'';
				break;
		}
	}
	else if(nKey >= VK_NUMPAD0 && nKey <= VK_NUMPAD9 && bNum)
	{
		switch(nKey)
		{
			case VK_NUMPAD0:
				nKey = '0';
				break;
			case VK_NUMPAD1:
				nKey = '1';
				break;
			case VK_NUMPAD2:
				nKey = '2';
				break;
			case VK_NUMPAD3:
				nKey = '3';
				break;
			case VK_NUMPAD4:
				nKey = '4';
				break;
			case VK_NUMPAD5:
				nKey = '5';
				break;
			case VK_NUMPAD6:
				nKey = '6';
				break;
			case VK_NUMPAD7:
				nKey = '7';
				break;
			case VK_NUMPAD8:
				nKey = '8';
				break;
			case VK_NUMPAD9:
				nKey = '9';
				break;
		}
	}
	else if(nKey >= VK_MULTIPLY && nKey <= VK_DIVIDE)
	{
		switch(nKey)
		{
			case VK_MULTIPLY:
				nKey = '*';
				break;
			case VK_ADD:
				nKey = '+';
				break;
			case VK_SUBTRACT:
				nKey = '-';
				break;
			case VK_DECIMAL:
				nKey = '.';
				break;
			case VK_DIVIDE:
				nKey = '/';
				break;
		}
	}
	return nKey;
}
