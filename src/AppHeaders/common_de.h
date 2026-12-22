
#ifndef __COMMON_DE_H__
#define __COMMON_DE_H__


	#include "basedefs_de.h"


	class LMessage;


	class CommonLT
	{
	public:

		virtual		~CommonLT() {}

	// Helpers.
	public:

		// Initialize the ConParse and call.  Fills in m_Args and m_nArgs with each set of tokens.  
		// Returns DE_FINISHED when done.  Sample loop:
		// parse.Init(pStr);
		// while(pEngine->Parse2(&parse) == LT_OK)
		// {
		//     .. process args ..
		// }
		virtual DRESULT	Parse(ConParse *pParse)=0;

		// Tells you what type of object this is.
		virtual DRESULT GetObjectType(HOBJECT hObj, DDWORD *type)=0;

		// Gets a model animation's user dimensions (what they set for dimensions in ModelEdit).
		virtual DRESULT	GetModelAnimUserDims(HOBJECT hObject, DVector *pMin, DVector *pMax, HMODELANIM hAnim)=0;

		// Get the vectors from a rotation.
		virtual DRESULT GetRotationVectors(DRotation &rot, DVector &up, DVector &right, DVector &forward)=0;

		// Setup the rotation based on euler angles 
		// pitch = rotation around X
		// yaw = rotation around Y
		// roll = rotation around Z
		virtual DRESULT SetupEuler(DRotation &rot, float pitch, float yaw, float roll)=0;

		// Start a message.  Send it with a SendTo function and free it by calling LMessage::Release.
		virtual DRESULT	CreateMessage(LMessage* &pMsg)=0;


	// Geometry stuff.
	public:
		// Returns DE_NOTINWORLD if no world is loaded, or DE_INSIDE if the point
		// is in the world or DE_OUTSIDE if the point is not in the world.
		virtual DRESULT GetPointStatus(DVector *pPoint)=0;

		// Get the shade (RGB, 0-255) at the point you specify.
		// Returns DE_NOTINWORLD if the point is outside the world.
		virtual DRESULT GetPointShade(DVector *pPoint, DVector *pColor)=0;
			
		// Get the texture flags from a poly.  Returns DE_OK
		// or DE_ERROR if no world is loaded or hPoly is invalid.
		virtual DRESULT	GetPolyTextureFlags(HPOLY hPoly, DDWORD *pFlags)=0;


	// KISS: the console (1.0: in ServerDE and ClientDE). The names of the
	// last two parameters and of SetConVar2 are ours.
	public:
		// Run a string through the console.
		virtual void	RunConsoleString(char *pString)=0;

		// Set a console variable.  Creates a new one if it doesn't exist.
		// owner is a VAROWNER_ value (console.h).
		virtual HCONSOLEVAR	SetConVar2(char *pName, char *pVal, DDWORD owner)=0;
		virtual HCONSOLEVAR	SetConVar(char *pName, char *pVal)=0;

		// Get a handle to a console variable.
		virtual HCONSOLEVAR	GetConVar(char *pName)=0;

		// These return 0 if hVar is NULL.
		virtual float	GetVarValueFloat(HCONSOLEVAR hVar)=0;
		virtual char*	GetVarValueString(HCONSOLEVAR hVar)=0;

		// Only the client has console programs.
		virtual DRESULT	RegisterConsoleProgram(char *pName, ConsoleProgramFn fn)=0;
		virtual DRESULT	UnregisterConsoleProgram(char *pName)=0;
	};


#endif 





