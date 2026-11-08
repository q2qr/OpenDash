#include "UndoObject.h"

USING_NS_CC;

// inlined into UndoObject::create @0x1d0190
UndoObject::UndoObject()
{
	m_object = nullptr;
	m_command = (UndoCommand)0;
}

// 0x1cde20
UndoObject::~UndoObject()
{
	CC_SAFE_RELEASE(m_object);
}

// 0x1d0190
UndoObject* UndoObject::create(GameObject* obj, UndoCommand command)
{
	UndoObject* pRet = new UndoObject();
	if (pRet && pRet->init(obj, command))
	{
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

// 0x1d0140
bool UndoObject::init(GameObject* obj, UndoCommand command)
{
	if (obj) {
		m_object = obj;
		obj->retain();
	}
	m_command = command;
	return true;
}
