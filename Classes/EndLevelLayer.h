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
	bool m_exiting; // 0x1b1 (1.8) set by onMenu/onEdit so they only run once
	cocos2d::CCMenu* m_buttonMenu; // 0x1a8
	cocos2d::CCArray* m_coinsToAnimate; // 0x1ac
	cocos2d::CCPoint m_starPos; // 0x1b0
};

#endif
