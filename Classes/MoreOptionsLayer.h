#ifndef __MORE_OPTIONS_LAYER_H__
#define __MORE_OPTIONS_LAYER_H__

#include "cocos2d.h"
#include "FLAlertLayer.h"

// new in 1.8
class MoreOptionsLayer : public FLAlertLayer {
public:
	virtual ~MoreOptionsLayer() {}

	static MoreOptionsLayer* create();
	bool init();

	virtual void keyBackClicked();

	void onClose(cocos2d::CCObject* sender);
	void onToggleFlip2PlayerControls(cocos2d::CCObject* sender);
	void onToggleLock2PlayerControls(cocos2d::CCObject* sender);
	void onToggleMaxUndo(cocos2d::CCObject* sender);
};

#endif
