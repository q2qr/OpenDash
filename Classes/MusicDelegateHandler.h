#ifndef __MUSIC_DELEGATE_HANDLER_H__
#define __MUSIC_DELEGATE_HANDLER_H__

#include "cocos2d.h"

class MusicDownloadDelegate;

// 1.93: CCNode wrapper around a MusicDownloadDelegate. Object size 0xec (create)
class MusicDelegateHandler : public cocos2d::CCNode {
public:
	MusicDelegateHandler() : m_delegate(NULL) {}

	static MusicDelegateHandler* create(MusicDownloadDelegate* delegate);
	bool init(MusicDownloadDelegate* delegate);

	CC_SYNTHESIZE_READONLY(MusicDownloadDelegate*, m_delegate, Delegate); // 0xe8
};

#endif
