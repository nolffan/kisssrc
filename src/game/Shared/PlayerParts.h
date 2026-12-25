// PlayerParts.h -- the parts of the body of a player, and the weapons in the hands. (The names are ours.)
//
// object.lto 0x10143f58 to 0x10144818. cshell.dll has the same tables at
// 0x20116b58 to 0x20117418.

#ifndef __PLAYERPARTS_H__
#define __PLAYERPARTS_H__

enum PartNode
{
	PART_RHAND,
	PART_RFOREARM,
	PART_LHAND,
	PART_LFOREARM,
	PART_RFOOT,
	PART_RCALF,
	PART_LFOOT,
	PART_LCALF,
	PART_WAIST,
	PART_RTHIGH,
	PART_LTHIGH,
	PART_TORSO,
	PART_RUPARM,
	PART_LUPARM,
	PART_HEAD,
	PART_TORSO2,
	PART_END			// the last item of a table
};

// A weapon on a node. The size is 0x10.
struct PlayerWeaponModel
{
	int			m_nNode;			// PART_
	char		*m_pModel;
	char		*m_pSkin;
	bool		m_bKeepNode;		// +0x0c: the node of the body stays visible
};

// A part of the armor for each character. The size is 0x34.
struct PlayerPart
{
	int			m_nNode;			// +0x00: PART_
	char		*m_Models[4];		// +0x04
	char		*m_Skins[4];		// +0x14
	bool		m_bHideNode;		// +0x24: hide the node of the body
	float		m_Scale[3];			// +0x28
};

// Another model on a node. The size is 0x28.
struct PlayerAttachment
{
	int			m_nNode;			// +0x00: PART_
	int			m_nSlot;			// +0x04: in PlayerView::m_Attachments
	DDWORD		m_dwHideFlag;		// +0x08: a user flag that removes the attachment
	DDWORD		m_dwShowFlag;		// +0x0c: a user flag that adds the attachment
	char		*m_pModel;			// +0x10
	char		*m_pSkin;			// +0x14
	bool		m_bHideNode;		// +0x18: hide the node of the body
	bool		m_bCopyAnim;		// +0x19: the attachment has the animation of the body
	float		m_Scale[3];			// +0x1c
};

static PlayerWeaponModel s_NoneModels[] =		// 0x10143f58
{
	{PART_END, 0, 0, false}
};

static PlayerWeaponModel s_BeastClawsModels[] =		// 0x10143f68
{
	{PART_RHAND, "models/player/weapons/3rdrclaw.abc", "skins/player/weapons/3rdBeastClaws.dtx", false},
	{PART_LHAND, "models/player/weapons/3rdlclaw.abc", "skins/player/weapons/3rdBeastClaws.dtx", false},
	{PART_END, 0, 0, false}
};

static PlayerWeaponModel s_PunisherModels[] =		// 0x10143f98
{
	{PART_LHAND, "models/player/weapons/3rdPunisher.abc", "skins/player/weapons/3rdPunisher.dtx", false},
	{PART_END, 0, 0, false}
};

static PlayerWeaponModel s_ThornBladeModels[] =		// 0x10143fb8
{
	{PART_RHAND, "models/player/weapons/3rdThornBlade.abc", "skins/player/weapons/3rdThornBlade.dtx", false},
	{PART_END, 0, 0, false}
};

static PlayerWeaponModel s_TwisterModels[] =		// 0x10143fd8
{
	{PART_RHAND, "models/player/weapons/3rdrTwister.abc", "skins/player/weapons/3rdTwister.dtx", false},
	{PART_LHAND, "models/player/weapons/3rdlTwister.abc", "skins/player/weapons/3rdTwister.dtx", false},
	{PART_END, 0, 0, false}
};

static PlayerWeaponModel s_ScourgeModels[] =		// 0x10144008
{
	{PART_RHAND, "models/player/weapons/3rdScourge.abc", "skins/player/weapons/3rdScourge.dtx", false},
	{PART_END, 0, 0, false}
};

static PlayerWeaponModel s_MagmaCannonModels[] =		// 0x10144028
{
	{PART_RHAND, 0, 0, false},
	{PART_RFOREARM, "models/player/weapons/3rdMagmaCannon.abc", "skins/player/weapons/3rdMagmaCannon.dtx", false},
	{PART_END, 0, 0, false}
};

static PlayerWeaponModel s_ZeroCannonModels[] =		// 0x10144058
{
	{PART_RHAND, 0, 0, false},
	{PART_RFOREARM, "models/player/weapons/3rdZeroCannon.abc", "skins/player/weapons/3rdZeroCannon.dtx", false},
	{PART_END, 0, 0, false}
};

static PlayerWeaponModel s_WindBladeModels[] =		// 0x10144088
{
	{PART_RHAND, 0, 0, false},
	{PART_RFOREARM, "models/player/weapons/3rdWindBlade.abc", "skins/player/weapons/3rdWindBlade.dtx", false},
	{PART_END, 0, 0, false}
};

static PlayerWeaponModel s_DracoModels[] =		// 0x101440b8
{
	{PART_TORSO2, "models/player/weapons/3rdDraco.abc", "skins/player/weapons/3rdDraco.dtx", true},
	{PART_END, 0, 0, false}
};

static PlayerWeaponModel s_GalaxionModels[] =		// 0x101440d8
{
	{PART_TORSO2, "models/player/weapons/3rdGalaxion.abc", "skins/player/weapons/3rdGalaxion.dtx", true},
	{PART_END, 0, 0, false}
};

static PlayerWeaponModel s_SpiritLanceModels[] =		// 0x101440f8
{
	{PART_RHAND, "models/player/weapons/3rdSpiritLance.abc", "skins/player/weapons/3rdSpiritLance.dtx", false},
	{PART_END, 0, 0, false}
};

static PlayerWeaponModel s_EndModels[] =		// 0x10144118
{
	{PART_END, 0, 0, false}
};

static PlayerWeaponModel *s_WeaponModels[] =		// 0x10144128
{
	s_NoneModels,
	s_BeastClawsModels,
	s_PunisherModels,
	s_ThornBladeModels,
	s_TwisterModels,
	s_ScourgeModels,
	s_MagmaCannonModels,
	s_ZeroCannonModels,
	s_WindBladeModels,
	s_DracoModels,
	s_GalaxionModels,
	s_SpiritLanceModels,
	s_EndModels,
	0,
	0
};

static PlayerPart s_HandsParts[] =		// 0x10144160
{
	{PART_RHAND,
		{"models/player/starbearer/R_Hand.abc", "models/player/beastking/R_Hand.abc", "models/player/celestial/R_Hand.abc", "models/player/demon/R_Hand.abc"},
		{"skins/player/starbearer/starbearer", "skins/player/beastking/beastking", "skins/player/celestial/celestial", "skins/player/demon/demon"},
		true, {1.1f, 1.1f, 1.1f}},
	{PART_RFOREARM,
		{"models/player/starbearer/R_ForeArm.abc", "models/player/beastking/R_ForeArm.abc", "models/player/celestial/R_ForeArm.abc", "models/player/demon/R_ForeArm.abc"},
		{"skins/player/starbearer/starbearer", "skins/player/beastking/beastking", "skins/player/celestial/celestial", "skins/player/demon/demon"},
		true, {1.1f, 1.1f, 1.1f}},
	{PART_LHAND,
		{"models/player/starbearer/L_Hand.abc", "models/player/beastking/L_Hand.abc", "models/player/celestial/L_Hand.abc", "models/player/demon/L_Hand.abc"},
		{"skins/player/starbearer/starbearer", "skins/player/beastking/beastking", "skins/player/celestial/celestial", "skins/player/demon/demon"},
		true, {1.1f, 1.1f, 1.1f}},
	{PART_LFOREARM,
		{"models/player/starbearer/L_ForeArm.abc", "models/player/beastking/L_ForeArm.abc", "models/player/celestial/L_ForeArm.abc", "models/player/demon/L_ForeArm.abc"},
		{"skins/player/starbearer/starbearer", "skins/player/beastking/beastking", "skins/player/celestial/celestial", "skins/player/demon/demon"},
		true, {1.1f, 1.1f, 1.1f}},
	{PART_END,
		{0, 0, 0, 0},
		{0, 0, 0, 0},
		false, {1.0f, 1.0f, 1.0f}}
};

static PlayerPart s_FeetParts[] =		// 0x10144268
{
	{PART_RFOOT,
		{"models/player/starbearer/R_Foot.abc", "models/player/beastking/R_Foot.abc", "models/player/celestial/R_Foot.abc", "models/player/demon/R_Foot.abc"},
		{"skins/player/starbearer/starbearer", "skins/player/beastking/beastking", "skins/player/celestial/celestial", "skins/player/demon/demon"},
		true, {1.1f, 1.1f, 1.1f}},
	{PART_RCALF,
		{"models/player/starbearer/R_Calf.abc", "models/player/beastking/R_Calf.abc", "models/player/celestial/R_Calf.abc", "models/player/demon/R_Calf.abc"},
		{"skins/player/starbearer/starbearer", "skins/player/beastking/beastking", "skins/player/celestial/celestial", "skins/player/demon/demon"},
		true, {1.1f, 1.1f, 1.1f}},
	{PART_LFOOT,
		{"models/player/starbearer/L_Foot.abc", "models/player/beastking/L_Foot.abc", "models/player/celestial/L_Foot.abc", "models/player/demon/L_Foot.abc"},
		{"skins/player/starbearer/starbearer", "skins/player/beastking/beastking", "skins/player/celestial/celestial", "skins/player/demon/demon"},
		true, {1.1f, 1.1f, 1.1f}},
	{PART_LCALF,
		{"models/player/starbearer/L_Calf.abc", "models/player/beastking/L_Calf.abc", "models/player/celestial/L_Calf.abc", "models/player/demon/L_Calf.abc"},
		{"skins/player/starbearer/starbearer", "skins/player/beastking/beastking", "skins/player/celestial/celestial", "skins/player/demon/demon"},
		true, {1.1f, 1.1f, 1.1f}},
	{PART_END,
		{0, 0, 0, 0},
		{0, 0, 0, 0},
		false, {1.0f, 1.0f, 1.0f}}
};

static PlayerPart s_HipsParts[] =		// 0x10144370
{
	{PART_WAIST,
		{"models/player/starbearer/Waist.abc", "models/player/beastking/Waist.abc", "models/player/celestial/Waist.abc", "models/player/demon/Waist.abc"},
		{"skins/player/starbearer/starbearer", "skins/player/beastking/beastking", "skins/player/celestial/celestial", "skins/player/demon/demon"},
		true, {1.025f, 1.025f, 1.025f}},
	{PART_RTHIGH,
		{"models/player/starbearer/R_Thigh.abc", "models/player/beastking/R_Thigh.abc", "models/player/celestial/R_Thigh.abc", "models/player/demon/R_Thigh.abc"},
		{"skins/player/starbearer/starbearer", "skins/player/beastking/beastking", "skins/player/celestial/celestial", "skins/player/demon/demon"},
		true, {1.025f, 1.025f, 1.025f}},
	{PART_LTHIGH,
		{"models/player/starbearer/L_Thigh.abc", "models/player/beastking/L_Thigh.abc", "models/player/celestial/L_Thigh.abc", "models/player/demon/L_Thigh.abc"},
		{"skins/player/starbearer/starbearer", "skins/player/beastking/beastking", "skins/player/celestial/celestial", "skins/player/demon/demon"},
		true, {1.025f, 1.025f, 1.025f}},
	{PART_END,
		{0, 0, 0, 0},
		{0, 0, 0, 0},
		false, {1.0f, 1.0f, 1.0f}}
};

static PlayerPart s_TorsoParts[] =		// 0x10144440
{
	{PART_TORSO,
		{"models/player/starbearer/Torso.abc", "models/player/beastking/Torso.abc", "models/player/celestial/Torso.abc", "models/player/demon/Torso.abc"},
		{"skins/player/starbearer/starbearer", "skins/player/beastking/beastking", "skins/player/celestial/celestial", "skins/player/demon/demon"},
		true, {1.025f, 1.025f, 1.025f}},
	{PART_END,
		{0, 0, 0, 0},
		{0, 0, 0, 0},
		false, {1.0f, 1.0f, 1.0f}}
};

static PlayerPart s_ShouldersParts[] =		// 0x101444a8
{
	{PART_RUPARM,
		{"models/player/starbearer/R_UpArm.abc", "models/player/beastking/R_UpArm.abc", "models/player/celestial/R_UpArm.abc", "models/player/demon/R_UpArm.abc"},
		{"skins/player/starbearer/starbearer", "skins/player/beastking/beastking", "skins/player/celestial/celestial", "skins/player/demon/demon"},
		true, {1.1f, 1.1f, 1.1f}},
	{PART_LUPARM,
		{"models/player/starbearer/L_UpArm.abc", "models/player/beastking/L_UpArm.abc", "models/player/celestial/L_UpArm.abc", "models/player/demon/L_UpArm.abc"},
		{"skins/player/starbearer/starbearer", "skins/player/beastking/beastking", "skins/player/celestial/celestial", "skins/player/demon/demon"},
		true, {1.1f, 1.1f, 1.1f}},
	{PART_END,
		{0, 0, 0, 0},
		{0, 0, 0, 0},
		false, {1.0f, 1.0f, 1.0f}}
};

static PlayerPart s_HeadParts[] =		// 0x10144548
{
	{PART_HEAD,
		{"models/player/starbearer/starbearer_head.abc", "models/player/beastking/BeastKing_Head.abc", "models/player/celestial/Celestial_Head.abc", "models/player/demon/Demon_Head.abc"},
		{"skins/player/starbearer/starbearer_head", "skins/player/beastking/beastking_head", "skins/player/celestial/celestial_head", "skins/player/demon/demon_head"},
		true, {0.95f, 0.95f, 0.95f}},
	{PART_END,
		{0, 0, 0, 0},
		{0, 0, 0, 0},
		false, {1.0f, 1.0f, 1.0f}}
};

static PlayerPart *s_PlayerParts[] =		// 0x101445b0
{
	s_HandsParts,
	s_FeetParts,
	s_HipsParts,
	s_TorsoParts,
	s_ShouldersParts,
	s_HeadParts,
	0,
	0
};

static PlayerAttachment s_StarbearerAttachments[] =		// 0x101445d0
{
	{PART_HEAD, 0, 0x80000000, 0x0, "models/player/starbearer/pablo_head.abc", "skins/player/starbearer/pablo_head.dtx", true, false, {0.95f, 0.95f, 0.95f}},
	{PART_TORSO, 1, 0x0, 0x4000000, "models/player/starbearer/scabbard.abc", "skins/player/starbearer/starbearer", false, false, {1.1f, 1.1f, 1.1f}},
	{PART_TORSO, 2, 0x0, 0x40000000, "models/player/starbearer/vest.abc", "skins/player/starbearer/starbearer", false, false, {1.1f, 1.1f, 1.1f}},
	{PART_END, 5, 0x0, 0x0, 0, 0, false, false, {1.0f, 1.0f, 1.0f}}
};

static PlayerAttachment s_BeastKingAttachments[] =		// 0x10144670
{
	{PART_HEAD, 0, 0x80000000, 0x0, "models/player/BeastKing/patrick_head.abc", "skins/player/BeastKing/patrick_head.dtx", true, false, {1.05f, 1.05f, 1.05f}},
	{PART_TORSO, 1, 0x0, 0x40000000, "models/player/BeastKing/shoulderplate.abc", "skins/player/BeastKing/shoulderplate", false, false, {1.1f, 1.1f, 1.1f}},
	{PART_END, 5, 0x0, 0x0, 0, 0, false, false, {1.0f, 1.0f, 1.0f}}
};

static PlayerAttachment s_CelestialAttachments[] =		// 0x101446e8
{
	{PART_HEAD, 0, 0x80000000, 0x0, "models/player/Celestial/Andy_head.abc", "skins/player/Celestial/Andy_head.dtx", true, false, {0.95f, 0.95f, 0.95f}},
	{PART_TORSO, 1, 0x0, 0x40000000, "models/player/celestial/shoulderplate.abc", "skins/player/celestial/shoulderplate", false, false, {1.1f, 1.1f, 1.1f}},
	{PART_END, 5, 0x0, 0x0, 0, 0, false, false, {1.0f, 1.0f, 1.0f}}
};

static PlayerAttachment s_DemonAttachments[] =		// 0x10144760
{
	{PART_HEAD, 0, 0x80000000, 0x0, "models/player/Demon/Gabe_head.abc", "skins/player/Demon/Gabe_head.dtx", true, false, {0.95f, 0.95f, 0.95f}},
	{PART_TORSO, 1, 0x0, 0x40000000, "models/player/demon/shoulderplate.abc", "skins/player/demon/shoulderplate", false, false, {1.1f, 1.1f, 1.1f}},
	{PART_END, 5, 0x0, 0x0, 0, 0, false, false, {1.0f, 1.0f, 1.0f}}
};

// The names of the nodes. The index is a PART_ value. It is not static: the
// compiler removes a static table that has no use. 0x101447d8.
char *g_PartNodes[] =
{
	"R_Hand",
	"R_Forearm",
	"L_Hand",
	"L_Forearm",
	"R_Foot",
	"R_Calf",
	"L_Foot",
	"L_Calf",
	"waist",
	"R_Thigh",
	"L_Thigh",
	"torso",
	"R_Uparm",
	"L_Uparm",
	"head",
	"torso"
};

#endif  // __PLAYERPARTS_H__
