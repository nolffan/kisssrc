// VideoModes.h -- the renderers, the devices of each renderer and the modes of each device.
//
// The menu of the display uses it. The names are ours.

#ifndef __VIDEOMODES_H__
#define __VIDEOMODES_H__

#include <string.h>
#include "ClientGlobals.h"

#define MAX_VIDEO_MODES		32
#define MAX_VIDEO_DEVICES	8
#define MAX_VIDEO_RENDERERS	4

// The size is 0x0c.
struct VideoMode
{
	void Clear()
	{
		memset(this, 0, sizeof(VideoMode));
	}

	DDWORD			m_nWidth;				// +0x00
	DDWORD			m_nHeight;				// +0x04
	DDWORD			m_nDepth;				// +0x08: bits
};

// The size is 0x24c.
class VideoDevice
{
	public:

						VideoDevice()		{m_nModes = 0;}	// 0x20032190

		void			Clear()							// 0x200331a0
		{
			for(int i=0; i < m_nModes; i++)
				m_Modes[i].Clear();
			m_nModes = 0;
		}

		VideoMode*		Find(DDWORD nWidth, DDWORD nHeight, DDWORD nDepth)	// 0x200331e0
		{
			for(int i=0; i < m_nModes; i++)
			{
				if(m_Modes[i].m_nWidth == nWidth && m_Modes[i].m_nHeight == nHeight && m_Modes[i].m_nDepth == nDepth)
					return &m_Modes[i];
			}
			return 0;
		}

		void			SetDescription(char *pText)		// 0x20033170
		{
			strncpy(m_Description, pText, sizeof(m_Description)-1);
			m_Description[sizeof(m_Description)-1] = 0;
		}

		void			SetInternalName(char *pName)
		{
			strncpy(m_InternalName, pName, sizeof(m_InternalName)-1);
			m_InternalName[sizeof(m_InternalName)-1] = 0;
		}

		void			Add(DDWORD nWidth, DDWORD nHeight, DDWORD nDepth)
		{
			if(m_nModes < MAX_VIDEO_MODES)
			{
				VideoMode *pMode = &m_Modes[m_nModes++];
				pMode->m_nWidth = nWidth;
				pMode->m_nHeight = nHeight;
				pMode->m_nDepth = nDepth;
			}
		}

		VideoMode*		GetMode(int nMode)
		{
			if(nMode < m_nModes && nMode >= 0)
				return &m_Modes[nMode];
			return 0;
		}

		int				GetIndex(VideoMode *pMode)
		{
			for(int i=0; i < m_nModes; i++)
			{
				if(pMode == &m_Modes[i])
					return i;
			}
			return -1;
		}

		int				m_nModes;				// +0x000
		VideoMode		m_Modes[MAX_VIDEO_MODES];	// +0x004
		char			m_InternalName[100];	// +0x184
		char			m_Description[100];		// +0x1e8
};

// The size is 0x1394.
class VideoRenderer
{
	public:

						VideoRenderer()		{m_nDevices = 0;}

		void			SetDLL(char *pName);			// 0x20033230
		void			SetName(char *pName);			// 0x20033260

		void			Clear()
		{
			for(int i=0; i < m_nDevices; i++)
				m_Devices[i].Clear();
			m_nDevices = 0;
		}

		VideoDevice*	Find(char *pInternalName)
		{
			for(int i=0; i < m_nDevices; i++)
			{
				if(stricmp(m_Devices[i].m_InternalName, pInternalName) == 0)
					return &m_Devices[i];
			}
			return 0;
		}

		VideoDevice*	Add()
		{
			if(m_nDevices < MAX_VIDEO_DEVICES)
				return &m_Devices[m_nDevices++];
			return 0;
		}

		VideoDevice*	GetDevice(int nDevice)
		{
			if(nDevice < m_nDevices && nDevice >= 0)
				return &m_Devices[nDevice];
			return 0;
		}

		int				GetIndex(VideoDevice *pDevice)
		{
			for(int i=0; i < m_nDevices; i++)
			{
				if(pDevice == &m_Devices[i])
					return i;
			}
			return -1;
		}

		int				m_nDevices;				// +0x0000
		VideoDevice		m_Devices[MAX_VIDEO_DEVICES];	// +0x0004
		char			m_DLL[200];				// +0x1264
		char			m_Name[100];			// +0x132c: for the player
		bool			m_bHardware;			// +0x1390
};

// The size is 0x4e54.
class VideoRenderers
{
	public:

						VideoRenderers()	{m_nRenderers = 0;}

		void			Clear()
		{
			for(int i=0; i < m_nRenderers; i++)
				m_Renderers[i].Clear();
			m_nRenderers = 0;
		}

		VideoRenderer*	Find(char *pDLL)
		{
			for(int i=0; i < m_nRenderers; i++)
			{
				if(stricmp(m_Renderers[i].m_DLL, pDLL) == 0)
					return &m_Renderers[i];
			}
			return 0;
		}

		VideoRenderer*	Add()
		{
			if(m_nRenderers < MAX_VIDEO_RENDERERS)
				return &m_Renderers[m_nRenderers++];
			return 0;
		}

		VideoRenderer*	GetRenderer(int nRenderer)
		{
			if(nRenderer < m_nRenderers && nRenderer >= 0)
				return &m_Renderers[nRenderer];
			return 0;
		}

		int				GetIndex(VideoRenderer *pRenderer)
		{
			for(int i=0; i < m_nRenderers; i++)
			{
				if(pRenderer == &m_Renderers[i])
					return i;
			}
			return -1;
		}

		VideoRenderer	m_Renderers[MAX_VIDEO_RENDERERS];	// +0x0000
		int				m_nRenderers;			// +0x4e50
};

#endif  // __VIDEOMODES_H__
