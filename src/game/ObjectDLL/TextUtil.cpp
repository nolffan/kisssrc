// TextUtil.cpp -- reads words and numbers from text. (The names are ours.)
//
// object.lto 0x10103940 to 0x10103c50.

#include <ctype.h>
#include "cpp_server_de.h"
#include "TextUtil.h"

int ParseArgs(char *pText, char **ppArgs)
{
	int nState = 0;
	int nArgs = 0;

	for(int i = 0; ; i++)
	{
		if(nState == 0)
		{
			if(!pText[i])
				return nArgs;
			if(pText[i] == ' ' || pText[i] == '\t')
				pText[i] = 0;
			else if(pText[i] == '"')
			{
				*ppArgs = &pText[i + 1];
				nState = 2;
			}
			else
			{
				*ppArgs = &pText[i];
				nState = 1;
			}
		}
		else if(nState == 1)
		{
			if(!pText[i])
				return nArgs + 1;
			if(pText[i] == ' ' || pText[i] == '\t')
			{
				nArgs++;
				ppArgs++;
				pText[i] = 0;
				nState = 0;
			}
		}
		else if(nState == 2)
		{
			if(!pText[i])
				return nArgs + 1;
			if(pText[i] == '"')
			{
				nArgs++;
				ppArgs++;
				pText[i] = 0;
				nState = 0;
			}
		}
	}
}


bool ParseUnsignedFloat(char *pText, float *pVal)
{
	DDWORD nWhole = 0;
	DDWORD nPart = 0;
	float fScale = 1.0f;
	bool bPoint = false;

	while(*pText && *pText == ' ')
		pText++;

	for(char *p = pText; *p; p++)
	{
		int c = *p;
		if(!isdigit(c) && *p != '.')
			return false;

		if(*p == '.')
		{
			if(bPoint == true)
				return false;
			bPoint = true;
		}
		else if(bPoint == true)
		{
			nPart = nPart * 10 + (c - '0');
			fScale *= 10.0f;
		}
		else
			nWhole = nWhole * 10 + (c - '0');
	}

	*pVal = (float)nPart / fScale + (int)nWhole;
	return true;
}


bool ParseInt(char *pText, int *pVal)
{
	if(!pText)
		return false;
	if(!*pText)
		return false;

	*pVal = 0;
	while(*pText && *pText == ' ')
		pText++;

	while(*pText)
	{
		int c = *pText;
		if(!isdigit(c))
			return false;
		*pVal = *pVal * 10 + (c - '0');
		pText++;
	}
	return true;
}


bool ParseFloat(char *pText, float *pVal)
{
	DDWORD nWhole = 0;
	DDWORD nPart = 0;
	float fScale = 1.0f;
	bool bPoint = false;
	bool bMinus = false;

	while(*pText && *pText == ' ')
		pText++;

	for(int i = 0; pText[i]; i++)
	{
		int c = pText[i];
		if(!isdigit(c) && pText[i] != '.' && pText[i] != '-')
			return false;

		if(pText[i] == '-')
		{
			if(i != 0)
				return false;
			bMinus = true;
		}
		else if(pText[i] == '.')
		{
			if(bPoint == true)
				return false;
			bPoint = true;
		}
		else if(bPoint == true)
		{
			nPart = nPart * 10 + (c - '0');
			fScale *= 10.0f;
		}
		else
			nWhole = nWhole * 10 + (c - '0');
	}

	*pVal = (float)nPart / fScale + nWhole;
	if(bMinus == true)
		*pVal = -*pVal;
	return true;
}
