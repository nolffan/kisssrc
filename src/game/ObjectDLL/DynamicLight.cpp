// DynamicLight.cpp -- CDynamicLight, a light that the clients make.
//
// object.lto 0x100391e0 to 0x100394a0.

#include "DynamicLight.h"
#include "ObjectCreate.h"
#include "ObjectMessage.h"
#include "PropReader.h"


BEGIN_CLASS(CDynamicLight)
	ADD_BOOLPROP_FLAG(LightWorldOnly, 0, 0)
	ADD_BOOLPROP_FLAG(CastShadows, 1, 0)
	ADD_BOOLPROP_FLAG(UpdateFast, 0, 0)
	ADD_COLORPROP_FLAG(Color, 255.0f, 255.0f, 255.0f, 0)
	ADD_LONGINTPROP_FLAG(StyleNumber, 0, 0)
	ADD_STRINGPROP_FLAG(UserStyle, "", 0)
	ADD_REALPROP_FLAG(Radius, 128.0f, 0)
	ADD_BOOLPROP_FLAG(ModifyRadius, 1, 0)
	ADD_BOOLPROP_FLAG(ModifyColor, 0, 0)
	ADD_BOOLPROP_FLAG(FastDraw, 0, 0)
END_CLASS_DEFAULT_FLAGS(CDynamicLight, CBaseClass, NULL, NULL, CF_ALWAYSLOAD)


// The code of the special effect: a dynamic light.
#define SFX_DYNAMICLIGHT		0x38			// name ours

// What the clients get. (The names are ours.)
#define LIGHTFLAG_USERSTYLE		0x01		// the message has the text of the style, not the number
#define LIGHTFLAG_WORLDONLY		0x02
#define LIGHTFLAG_SHADOWS		0x04
#define LIGHTFLAG_UPDATEFAST	0x08
#define LIGHTFLAG_MODIFYCOLOR	0x20
#define LIGHTFLAG_MODIFYRADIUS	0x40
#define LIGHTFLAG_FASTDRAW		0x80


CDynamicLight::CDynamicLight(DBYTE nType) : CBaseClass(nType)
{
}


void CDynamicLight::PreCreate(ObjectCreate *pCreate, int nType)
{
	pCreate->m_pStruct->m_ObjectType = OT_NORMAL;
	*pCreate->m_pFlags = FLAG_FORCECLIENTUPDATE;
}


void CDynamicLight::InitialUpdate(int nType)
{
	PropReader prop;
	bool bWorldOnly, bShadows, bUpdateFast, bModifyRadius, bModifyColor, bFastDraw;
	DVector vColor;
	long nStyle;
	float fRadius;
	char *pUserStyle;

	prop.GetByte((DBYTE*)&bWorldOnly, "LightWorldOnly");
	prop.GetByte((DBYTE*)&bShadows, "CastShadows");
	prop.GetByte((DBYTE*)&bUpdateFast, "UpdateFast");
	prop.GetVector(&vColor, "Color");
	prop.GetByte((DBYTE*)&bModifyRadius, "ModifyRadius");
	prop.GetByte((DBYTE*)&bModifyColor, "ModifyColor");
	prop.GetByte((DBYTE*)&bFastDraw, "FastDraw");
	prop.GetLong(&nStyle, "StyleNumber");
	prop.GetFloat(&fRadius, "Radius");
	prop.GetString(&pUserStyle, "UserStyle");
	VEC_MULSCALAR(vColor, vColor, (1.0f/255.0f));

	ObjectMessage msg(this);
	msg.WriteByte(SFX_DYNAMICLIGHT);

	DBYTE nFlags = 0;
	if(pUserStyle[0])
		nFlags |= LIGHTFLAG_USERSTYLE;
	if(bWorldOnly == true)
		nFlags |= LIGHTFLAG_WORLDONLY;
	if(bShadows == true)
		nFlags |= LIGHTFLAG_SHADOWS;
	if(bUpdateFast == true)
		nFlags |= LIGHTFLAG_UPDATEFAST;
	if(bModifyColor == true)
		nFlags |= LIGHTFLAG_MODIFYCOLOR;
	if(bModifyRadius == true)
		nFlags |= LIGHTFLAG_MODIFYRADIUS;
	if(bFastDraw == true)
		nFlags |= LIGHTFLAG_FASTDRAW;

	msg.WriteByte(nFlags);
	msg.WriteVector(vColor);
	msg.WriteFloat(fRadius);
	if(nFlags & LIGHTFLAG_USERSTYLE)
		msg.WriteString(pUserStyle);
	else
		msg.WriteByte((DBYTE)nStyle);
}
