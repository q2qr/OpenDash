#include "MusicDelegateHandler.h"
USING_NS_CC;

MusicDelegateHandler* MusicDelegateHandler::create(MusicDownloadDelegate* delegate)
{
	MusicDelegateHandler* ret = new MusicDelegateHandler();
	if (ret->init(delegate))
	{
		ret->autorelease();
		return ret;
	}
	delete ret;
	return NULL;
}

bool MusicDelegateHandler::init(MusicDownloadDelegate* delegate)
{
	if (!CCNode::init())
		return false;
	m_delegate = delegate;
	return true;
}
