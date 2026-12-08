#ifndef _END_LEVEL_LAYER_H
#define _END_LEVEL_LAYER_H

#include "GJDropDownLayer.h"

// size 0x1b8
class EndLevelLayer : public GJDropDownLayer {
public:
	EndLevelLayer();
	virtual ~EndLevelLayer();
	static EndLevelLayer* create();

	virtual void customSetup();
	virtual void showLayer(bool instant);
	virtual void enterAnimFinished();
	virtual void keyBackClicked();
	virtual void keyDown(cocos2d::enumKeyCodes key);
	virtual void keyUp(cocos2d::enumKeyCodes key);

	char const* getEndText();
	void tryShowBanner(float dt);

	void playStarEffect(float delay);
	void starEnterFinished();
	void playCoinEffect(float delay);
	void coinEnterFinished(cocos2d::CCPoint pos);
	void coinEnterFinishedO(cocos2d::CCObject* coin);

	void onMenu(cocos2d::CCObject* sender);
	void onReplay(cocos2d::CCObject* sender);
	void onEdit(cocos2d::CCObject* sender);
	void onEveryplay(cocos2d::CCObject* sender);
	void goEdit();

protected:
	bool m_exiting; // 0x1bc: set by onMenu/onEdit so they only run once
	bool m_coinCollected; // 0x1bd: a coin was picked up this run (onMenu then quick-saves)
	cocos2d::CCMenu* m_buttonMenu; // 0x1c0
	cocos2d::CCArray* m_coinsToAnimate; // 0x1c4
	cocos2d::CCPoint m_starPos; // 0x1c8
};

#endif
