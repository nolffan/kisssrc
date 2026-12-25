// dtxmgr.cpp -- loads DTX textures (src/engine/SPLIT.md, package P5).
// Client.exe 0x421300..0x421812 (3 functions).
//
// dtx_Create reads a DTX file into one block of memory: the TextureData
// header, the mipmap descriptions, the texture data and the alpha data.
// The 3.x file is runtime/shared/src/dtxmgr.cpp (its code is different).

// Includes....
#include "bdefs.h"
#include "dtxmgr.h"


// The DTX structures: dtxmgr.h.


// ------------------------------------------------------------------ //
// Defined in other files (to headers at integration).
// ------------------------------------------------------------------ //

// render.cpp (name ours). Finds the palette with this key (8 bytes) in
// the palette table of the renderer, or adds a copy of pColors (0x400
// bytes) to it.
void*	r_FindOrAddPalette(void *pPaletteTable, DDWORD *pKey, DDWORD *pColors);	// Client 0x4404b0



// ------------------------------------------------------------------ //
// Functions.
// ------------------------------------------------------------------ //

// KISS client 0x1d41920: the widths and heights that dtx_Save permits.
static DDWORD g_TextureSizes[] = {1024, 512, 256, 128, 64, 32, 16, 8};


// KISS client 0x1cc88e0 (name ours).
static DDWORD dtx_GetNumTextureSizes()
{
	return sizeof(g_TextureSizes) / sizeof(g_TextureSizes[0]);
}


// KISS client 0x1cc88f0 (name ours).
static BOOL dtx_IsTextureSizeValid(DDWORD size)
{
	DDWORD i, nSizes;

	nSizes = dtx_GetNumTextureSizes();
	for(i=0; i < nSizes; i++)
	{
		if(size == g_TextureSizes[i])
			return TRUE;
	}

	return FALSE;
}


// Client 0x421300. Allocates a TextureData and sets up its mipmaps. The
// sizes of the allocation, the texture data and the alpha data go to
// pAllocSize, pTextureDataSize and pAlphaDataSize (each can be NULL).
TextureData* dtx_Alloc(DDWORD baseWidth, DDWORD baseHeight, DDWORD bAlphaMasks, DDWORD nMipmaps,
	DDWORD *pAllocSize, DDWORD *pTextureDataSize, DDWORD *pAlphaDataSize)
{
	TextureData *pRet;
	DDWORD i, size, width, height;
	DDWORD textureDataSize, alphaDataSize, allocSize;
	DBYTE *pOutData, *pOutAlpha;

	textureDataSize = 0;
	alphaDataSize = 0;
	width = baseWidth;
	height = baseHeight;
	for(i=0; i < nMipmaps; i++)
	{
		size = width * height;
		textureDataSize += size;

		if(bAlphaMasks)
		{
			if(size > 1)
				size >>= 1;

			alphaDataSize += size;
		}

		width >>= 1;
		height >>= 1;
	}

	allocSize = TEXTUREDATA_HEADERSIZE + nMipmaps*sizeof(TextureMipData) + alphaDataSize + textureDataSize;
	pRet = (TextureData*)dalloc(allocSize);
	if(!pRet)
		return NULL;

	pRet->m_AllocSize = allocSize;
	pRet->m_Link.m_pData = pRet;
	pRet->m_Unknown00 = 0;
	pRet->m_Header.m_ResType = 0;
	pRet->m_Header.m_IFlags = DTX_SECTIONSFIXED;
	pRet->m_Header.m_UserFlags = 0;
	pRet->m_Header.m_nMipmaps = (D_WORD)nMipmaps;
	pRet->m_Header.m_BaseWidth = (D_WORD)baseWidth;
	pRet->m_Header.m_BaseHeight = (D_WORD)baseHeight;
	pRet->m_Header.m_Version = DTX_VERSION;
	pRet->m_pSections = NULL;
	pRet->m_Header.m_nSections = 0;
	pRet->m_Header.m_Extra[0] = pRet->m_Header.m_Extra[1] = pRet->m_Header.m_Extra[2] = 0;

	pRet->m_pPalette = NULL;
	pRet->m_pSharedTexture = NULL;
	pRet->m_Unknown_0xc4 = 0;

	// Set up the mipmaps.
	pOutData = (DBYTE*)&pRet->m_Mips[nMipmaps];
	if(bAlphaMasks)
		pOutAlpha = pOutData + textureDataSize;
	else
		pOutAlpha = NULL;

	width = baseWidth;
	height = baseHeight;
	for(i=0; i < nMipmaps; i++)
	{
		pRet->m_Mips[i].m_Width = width;
		pRet->m_Mips[i].m_Height = height;
		pRet->m_Mips[i].m_Pitch = width;
		pRet->m_Mips[i].m_Data = pOutData;
		pRet->m_Mips[i].m_AlphaData = pOutAlpha;

		size = width * height;
		pOutData += size;

		if(bAlphaMasks)
		{
			if(size > 1)
				size >>= 1;

			pOutAlpha += size;
		}

		width >>= 1;
		height >>= 1;
	}

	if(pAllocSize)
		*pAllocSize = allocSize;

	if(pTextureDataSize)
		*pTextureDataSize = textureDataSize;

	if(pAlphaDataSize)
		*pAlphaDataSize = alphaDataSize;

	return pRet;
}


// NEAR: 793 bytes, retail 794. bLoadSections is a BOOL (retail tests
// it as a DWORD). At the read of the alpha data, retail puts the
// address in a new register (lea) and keeps pData in esi; this code
// adds to esi. The forms tried (a pAlpha local, &pData[n], casts,
// pData += n) give the same code.
// Client 0x421460. Reads a DTX file. pPaletteTable is the palette table
// of the renderer. If bLoadSections is FALSE, the sections are not read.
DRESULT dtx_Create(DStream *pStream, void *pPaletteTable, TextureData **ppOut, BOOL bLoadSections)
{
	DtxHeader hdr;
	DDWORD palette[0x408 / 4];
	void *pPalette;
	DDWORD i, allocSize, textureDataSize, alphaDataSize;
	SectionHeader sectionHeader;
	DtxSection *pSection;
	DBYTE *pData;
	TextureData *pRet;

	hdr.m_CommandString[0] = 0;
	pStream->Read(&hdr, sizeof(hdr));
	if(hdr.m_ResType != 0)
		RETURN_ERROR(1, dtx_Create, DE_INVALIDDATA);

	if(hdr.m_Version != DTX_VERSION)
		RETURN_ERROR(1, dtx_Create, DE_INVALIDVERSION);

	if(hdr.m_nMipmaps == 0 || hdr.m_nMipmaps > MAX_DTX_MIPMAPS)
		RETURN_ERROR(1, dtx_Create, DE_INVALIDDATA);

	// Get the palette.
	pStream->Read(palette, sizeof(palette));
	pPalette = r_FindOrAddPalette(pPaletteTable, &palette[0], &palette[2]);
	if(!pPalette)
		RETURN_ERROR(1, dtx_Create, DE_MISSINGPALETTE);

	pRet = dtx_Alloc(hdr.m_BaseWidth, hdr.m_BaseHeight, hdr.m_IFlags & DTX_ALPHAMASKS, hdr.m_nMipmaps,
		&allocSize, &textureDataSize, &alphaDataSize);
	if(pRet == NULL)
		RETURN_ERROR(1, dtx_Create, DE_OUTOFMEMORY);

	pRet->m_pPalette = pPalette;
	pRet->m_pSharedTexture = NULL;
	memcpy(&pRet->m_Header, &hdr, sizeof(hdr));

	// Read the texture data and the alpha data.
	pData = (DBYTE*)&pRet->m_Mips[hdr.m_nMipmaps];
	pStream->Read(pData, textureDataSize);

	if(hdr.m_IFlags & DTX_ALPHAMASKS)
		pStream->Read(pData + textureDataSize, alphaDataSize);

	// Read the sections.
	if(hdr.m_IFlags & DTX_SECTIONSFIXED)
	{
		if(bLoadSections)
		{
			for(i=0; i < hdr.m_nSections; i++)
			{
				pStream->Read(&sectionHeader, sizeof(sectionHeader));

				pSection = (DtxSection*)dalloc(sizeof(DtxSection) - 1 + sectionHeader.m_DataLen);
				memcpy(&pSection->m_Header, &sectionHeader, sizeof(sectionHeader));
				pStream->Read(pSection->m_Data, sectionHeader.m_DataLen);

				pSection->m_pNext = pRet->m_pSections;
				pRet->m_pSections = pSection;
			}
		}
	}
	else
	{
		pRet->m_Header.m_nSections = 0;
		pRet->m_Header.m_IFlags |= DTX_SECTIONSFIXED;
	}

	if(pStream->ErrorStatus())
	{
		dtx_Destroy(pRet);
		RETURN_ERROR(1, dtx_Create, DE_INVALIDDATA);
	}

	*ppOut = pRet;
	return LT_OK;
}


// Client 0x421780. Frees a TextureData.
void dtx_Destroy(TextureData *pData)
{
	DDWORD i;
	DtxSection *pSection, *pNext;

	if(!pData)
		return;

	if(pData->m_Header.m_IFlags & DTX_MIPSALLOCED)
	{
		for(i=0; i < pData->m_Header.m_nMipmaps; i++)
		{
			if(pData->m_Mips[i].m_Data)
				dfree(pData->m_Mips[i].m_Data);
		}
	}

	if(pData->m_Header.m_IFlags & DTX_ALPHAALLOCED)
	{
		for(i=0; i < pData->m_Header.m_nMipmaps; i++)
		{
			if(pData->m_Mips[i].m_AlphaData)
				dfree(pData->m_Mips[i].m_AlphaData);
		}
	}

	pSection = pData->m_pSections;
	while(pSection)
	{
		pNext = pSection->m_pNext;
		dfree(pSection);
		pSection = pNext;
	}

	dfree(pData);
}


// KISS client 0x1cc8e90. Writes a DTX file. No function of the game calls
// it: the tools have the same code.
DRESULT dtx_Save(TextureData *pData, void *pPalette, DStream *pStream)
{
	DtxHeader hdr;
	DtxSection *pSection;
	DDWORD i, size, width, height;

	hdr.m_CommandString[0] = 0;

	if(!dtx_IsTextureSizeValid(pData->m_Header.m_BaseWidth) || !dtx_IsTextureSizeValid(pData->m_Header.m_BaseHeight))
	{
		RETURN_ERROR_PARAM(1, dtx_Save, LT_UNSUPPORTED, "Invalid size");
	}

	// Count the sections.
	pData->m_Header.m_nSections = 0;
	for(pSection=pData->m_pSections; pSection; pSection=pSection->m_pNext)
		pData->m_Header.m_nSections++;

	pData->m_Header.m_ResType = 0;
	memcpy(&hdr, &pData->m_Header, sizeof(hdr));
	hdr.m_IFlags &= DTX_SAVEFLAGS;

	pStream->Write(&hdr, sizeof(hdr));
	pStream->Write(pPalette, 0x408);

	width = pData->m_Header.m_BaseWidth;
	height = pData->m_Header.m_BaseHeight;
	for(i=0; i < pData->m_Header.m_nMipmaps; i++)
	{
		pStream->Write(pData->m_Mips[i].m_Data, width * height);
		width >>= 1;
		height >>= 1;
	}

	if(pData->m_Header.m_IFlags & DTX_ALPHAMASKS)
	{
		width = pData->m_Header.m_BaseWidth;
		height = pData->m_Header.m_BaseHeight;
		for(i=0; i < pData->m_Header.m_nMipmaps; i++)
		{
			size = width * height;
			if(size > 1)
				size >>= 1;

			pStream->Write(pData->m_Mips[i].m_AlphaData, size);
			width >>= 1;
			height >>= 1;
		}
	}

	for(pSection=pData->m_pSections; pSection; pSection=pSection->m_pNext)
	{
		pStream->Write(&pSection->m_Header, sizeof(SectionHeader));
		pStream->Write(pSection->m_Data, pSection->m_Header.m_DataLen);
	}

	if(pStream->ErrorStatus())
	{
		RETURN_ERROR(1, dtx_Save, DE_ERROR);
	}

	return LT_OK;
}


// KISS client 0x1cc90c0 (name ours; no caller).
DtxSection* dtx_FindSection(TextureData *pData, char *pType)
{
	DtxSection *pSection;

	for(pSection=pData->m_pSections; pSection; pSection=pSection->m_pNext)
	{
		if(strcmp(pSection->m_Header.m_Type, pType) == 0)
			return pSection;
	}

	return NULL;
}


// KISS client 0x1cc9120 (name ours; no caller).
DRESULT dtx_RemoveSection(TextureData *pData, DtxSection *pSection)
{
	DtxSection *pCur, **ppPrev;

	ppPrev = &pData->m_pSections;
	for(pCur=pData->m_pSections; pCur; pCur=pCur->m_pNext)
	{
		if(pCur == pSection)
		{
			*ppPrev = pCur->m_pNext;
			dfree(pSection);
			return LT_OK;
		}

		ppPrev = &pCur->m_pNext;
	}

	return LT_ERROR;
}


// KISS client 0x1cc9160. Makes the key of a palette. A color is 4 bytes;
// byte 0 is not used.
void dtx_MakePaletteKey(DDWORD *pColors, DDWORD *pKey)
{
	DBYTE *pBytes;
	DDWORD i;

	pBytes = (DBYTE*)pColors;
	pKey[0] = 0;
	pKey[1] = 0x4d0;

	for(i=0; i < 128; i++)
	{
		pKey[0] += pBytes[i*8+1]*i + pBytes[i*8+2]*(i+42) + pBytes[i*8+3]*i*3;
	}

	for(i=0; i < 128; i++)
	{
		pKey[1] += pBytes[i*8+5]*(i+22) + pBytes[i*8+6]*(i+2) + pBytes[i*8+7]*i*33;
	}
}
