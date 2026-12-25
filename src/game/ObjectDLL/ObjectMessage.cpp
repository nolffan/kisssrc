// ObjectMessage.cpp -- a message that the server sends to the clients.
//
// object.lto 0x10052140 to 0x100523d0. The names are ours.

#include "ObjectMessage.h"
#include "Print.h"


ObjectMessage::ObjectMessage(CBaseClass *pOwner)
{
	m_pOwner = pOwner;
	m_pMsg = 0;
	m_pMsg = CreateMessage();
}


ObjectMessage::~ObjectMessage()
{
	if(m_pMsg)
	{
		if(m_pOwner)
			g_pServerDE->SetObjectSFXMessage(m_pOwner->m_hObject, *m_pMsg);
		m_pMsg->Release();
	}
}


void ObjectMessage::WriteByte(DBYTE val)
{
	if(m_pMsg)
		m_pMsg->WriteByte(val);
}


void ObjectMessage::WriteWord(D_WORD val)
{
	if(m_pMsg)
		m_pMsg->WriteWord(val);
}


void ObjectMessage::WriteDWord(DDWORD val)
{
	if(m_pMsg)
		m_pMsg->WriteDWord(val);
}


void ObjectMessage::WriteVector(DVector &vec)
{
	if(m_pMsg)
		m_pMsg->WriteVector(vec);
}


void ObjectMessage::WriteCompVector(DVector &vec)
{
	if(m_pMsg)
		m_pMsg->WriteCompVector(vec);
}


void ObjectMessage::WriteCompPos(DVector &vec)
{
	if(m_pMsg)
		m_pMsg->WriteCompPos(vec);
}


void ObjectMessage::WriteFloat(float val)
{
	if(m_pMsg)
		m_pMsg->WriteFloat(val);
}


void ObjectMessage::WriteString(char *pData)
{
	if(m_pMsg)
		m_pMsg->WriteString(pData);
}


void ObjectMessage::WriteRotation(DRotation &rot)
{
	if(m_pMsg)
		m_pMsg->WriteRotation(rot);
}


void ObjectMessage::WriteObject(HOBJECT hObj)
{
	if(m_pMsg)
		m_pMsg->WriteObject(hObj);
}


void ObjectMessage::SetSFXMessage()
{
	if(m_pMsg && m_pOwner)
	{
		g_pServerDE->SetObjectSFXMessage(m_pOwner->m_hObject, *m_pMsg);
		m_pMsg->Release();
		m_pMsg = 0;
	}
}


void ObjectMessage::SendToAll(DBYTE msgID)
{
	if(m_pMsg)
	{
		g_pServerDE->SendToClient(*m_pMsg, msgID, DNULL, DTRUE);
		m_pMsg->Release();
		m_pMsg = 0;
	}
}


void ObjectMessage::SendToClient(HCLIENT hClient, DBYTE msgID)
{
	if(m_pMsg)
	{
		g_pServerDE->SendToClient(*m_pMsg, msgID, hClient, DTRUE);
		m_pMsg->Release();
		m_pMsg = 0;
	}
}


void ObjectMessage::SendSFX(DVector vPos)
{
	if(m_pMsg)
	{
		g_pServerDE->SendSFXMessage(*m_pMsg, vPos, DTRUE);
		m_pMsg->Release();
		m_pMsg = 0;
	}
}
