// ObjectMessage.h -- a message that the server sends to the clients.
//
// object.lto 0x10052140 to 0x100523d0. The names are ours.

#ifndef __OBJECTMESSAGE_H__
#define __OBJECTMESSAGE_H__

#include "BaseClass.h"
#include "lmessage.h"

// If the owner of the message is known and the message is not sent, the
// destructor makes it the special-effect message of the owner.
class ObjectMessage
{
	public:

					ObjectMessage(CBaseClass *pOwner);
					~ObjectMessage();

		void		WriteByte(DBYTE val);
		void		WriteWord(D_WORD val);
		void		WriteDWord(DDWORD val);
		void		WriteVector(DVector &vec);
		void		WriteCompVector(DVector &vec);
		void		WriteCompPos(DVector &vec);
		void		WriteFloat(float val);
		void		WriteString(char *pData);
		void		WriteRotation(DRotation &rot);
		void		WriteObject(HOBJECT hObj);

		// These release the message.
		void		SetSFXMessage();
		void		SendToAll(DBYTE msgID);
		void		SendToClient(HCLIENT hClient, DBYTE msgID);
		void		SendSFX(DVector vPos);

		CBaseClass	*m_pOwner;
		LMessage	*m_pMsg;
};

#endif  // __OBJECTMESSAGE_H__
