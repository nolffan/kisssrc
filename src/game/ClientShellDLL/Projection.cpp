// Projection.cpp -- from a position in the world to a position on the screen.
//
// cshell.dll 0x200e3fe0 to 0x200e4130. The names are ours.

#include <math.h>
#include "Projection.h"


Projection::Projection()
{
}


Projection::~Projection()
{
}


bool Projection::Project(DVector *pPos, float *pX, float *pY, DVector *pView)
{
	((MatrixPoint*)pView)->Transform(&m_View, pPos);
	if(pView->z < 0.001f)
		return false;

	float f = 1.0f / pView->z;
	float y = pView->y * f;
	*pX = pView->x * f * m_fScaleX + m_fCenterX;
	*pY = y * m_fScaleY + m_fCenterY;
	return true;
}


void Projection::Init(DDWORD nWidth, DDWORD nHeight, int x, int y, float fFovX, float fFovY)
{
	float fWidth = (float)(int)nWidth;
	m_fScaleX = fWidth / ((float)tan((float)((float)(fFovX * MATH_PI) * (1.0f/180.0f)) * 0.5f) * 2.0f);
	float fHeight = (float)(int)nHeight;
	m_fScaleY = fHeight / ((float)tan((float)((float)(fFovY * MATH_PI) * (1.0f/180.0f)) * 0.5f) * 2.0f);
	m_fCenterX = fWidth * 0.5f + x;
	m_fCenterY = fHeight * 0.5f + y;
}


void Projection::SetCamera(Rotation *pRot, DVector *pPos)
{
	DVector vForward, vRight, vUp;

	pRot->GetVectors(&vForward, &vUp, &vRight);
	m_View.SetView(&vForward, &vRight, &vUp, pPos);
}
