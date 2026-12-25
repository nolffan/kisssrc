//------------------------------------------------------------------
//
//	FILE	  : dtxmgr.h
//
//	PURPOSE	  : The DTX textures of Client.exe (client/dtxmgr.cpp):
//              the file structures and TextureData, the texture in
//              system memory.
//
//	NOTE	  : Ours. The names are from LithTech 3.x where they agree.
//              d3d.ren has its own copies of a part of TextureData
//              (d3d/d3d_texture.cpp).
//
//------------------------------------------------------------------

#ifndef __DTXMGR_H__
#define __DTXMGR_H__


	#include "bdefs.h"


	class SharedTexture;	// render.h


	#define DTX_VERSION			-3		// m_Version in the DTX header (KISS client 0x1cc8aec; 1.0: -2).
	#define MAX_DTX_MIPMAPS		15		// Client 0x4214f7.

	// DtxHeader m_IFlags.
	#define DTX_ALPHAMASKS		(1<<1)	// The file has 4-bit alpha data after the texture data.
	#define DTX_MIPSALLOCED		(1<<2)	// Each mipmap has its own allocation (dtx_Destroy frees it).
	#define DTX_SECTIONSFIXED	(1<<3)	// m_nSections is correct (older files have a bad count).
	#define DTX_ALPHAALLOCED	(1<<4)	// Each alpha mask has its own allocation (dtx_Destroy frees it).

	#define DTX_NOSYSCACHE		(1<<6)	// KISS: the texture is not in the system memory cache (a video; client 0x1d1ac1a).

	#define DTX_SAVEFLAGS		0x2b	// The flags that dtx_Save writes (KISS client 0x1cc8f12).

	// The header of a DTX file (0xa4 bytes: KISS client 0x1cc8ab4; 1.0: 0x24).
	struct DtxHeader
	{
		DDWORD		m_ResType;			// +0x00 Must be 0.
		long		m_Version;			// +0x04 DTX_VERSION.
		D_WORD		m_BaseWidth;		// +0x08
		D_WORD		m_BaseHeight;		// +0x0a
		D_WORD		m_nMipmaps;			// +0x0c
		D_WORD		m_nSections;		// +0x0e
		DDWORD		m_IFlags;			// +0x10 DTX_ flags.
		DDWORD		m_UserFlags;		// +0x14
		DDWORD		m_Extra[3];			// +0x18
		char		m_CommandString[128];	// +0x24 KISS: new

		// KISS: the parts of m_Extra (names ours).
		DBYTE		GetTextureGroup()		{ return ((DBYTE*)m_Extra)[0]; }
		DBYTE		GetMipsToUse()			{ return ((DBYTE*)m_Extra)[1]; }
		float		GetDetailScale()		{ return ((float*)m_Extra)[1]; }
		D_WORD		GetDetailAngle()		{ return ((D_WORD*)m_Extra)[4]; }
	};

	typedef char __check_DtxHeader[(sizeof(DtxHeader) == 0xa4) ? 1 : -1];

	// The header of a section of a DTX file (0x20 bytes: Client 0x42167a).
	struct SectionHeader
	{
		char		m_Type[15];			// +0x00
		char		m_Name[10];			// +0x0f
		DDWORD		m_DataLen;			// +0x1c
	};

	typedef char __check_SectionHeader[(sizeof(SectionHeader) == 0x20) ? 1 : -1];

	// A section in memory (dalloc'd: sizeof - 1 + m_DataLen, Client 0x421686).
	struct DtxSection
	{
		SectionHeader	m_Header;		// +0x00
		DtxSection		*m_pNext;		// +0x20
		char			m_Data[1];		// +0x24
	};

	// One mipmap (0x14 bytes).
	struct TextureMipData
	{
		DDWORD		m_Width;			// +0x00
		DDWORD		m_Height;			// +0x04
		long		m_Pitch;			// +0x08
		DBYTE		*m_Data;			// +0x0c
		DBYTE		*m_AlphaData;		// +0x10 4 bits for each pixel.
	};

	// A texture in memory. The mipmaps come after the header, then the
	// texture data, then the alpha data (dtx_Alloc).
	struct TextureData
	{
		DDWORD			m_Unknown00;	// +0x00
		DtxHeader		m_Header;		// +0x04
		DLink			m_Link;			// +0xa8 m_pData is the texture.
		DDWORD			m_AllocSize;	// +0xb4
		void			*m_pPalette;	// +0xb8 r_FindOrAddPalette.
		DtxSection		*m_pSections;	// +0xbc
		SharedTexture	*m_pSharedTexture;	// +0xc0 (Client 0x442386)
		DDWORD			m_Unknown_0xc4;	// +0xc4
		TextureMipData	m_Mips[1];		// +0xc8 m_Header.m_nMipmaps of them.
	};

	#define TEXTUREDATA_HEADERSIZE	0xc8	// TextureData without m_Mips.


	// Reads a DTX file into one block of memory. Client 0x421460.
	DRESULT		dtx_Create(DStream *pStream, void *pPaletteTable, TextureData **ppOut, BOOL bLoadSections);

	// Makes the key (2 dwords) of a palette for r_FindOrAddPalette. KISS
	// client 0x1cc9160 (name ours).
	void		dtx_MakePaletteKey(DDWORD *pColors, DDWORD *pKey);

	TextureData* dtx_Alloc(DDWORD baseWidth, DDWORD baseHeight, DDWORD bAlphaMasks, DDWORD nMipmaps,
		DDWORD *pAllocSize, DDWORD *pTextureDataSize, DDWORD *pAlphaDataSize);

	// Frees a texture of dtx_Create. Client 0x421780.
	void		dtx_Destroy(TextureData *pData);


#endif  // __DTXMGR_H__
