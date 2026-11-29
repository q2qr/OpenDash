#ifndef _MORE_SEARCH_LAYER_H_
#define _MORE_SEARCH_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"

class CCMenuItemSpriteExtra;

class MoreSearchLayer : public FLAlertLayer {
public:
	static MoreSearchLayer* create();
	bool init();

	virtual void keyBackClicked();

	void createToggleButton(std::string text, cocos2d::SEL_MenuHandler selector, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint position);
	void onClose(cocos2d::CCObject* sender);
	void onFeatured(cocos2d::CCObject* sender);
	void onOriginal(cocos2d::CCObject* sender);
	void onTwoPlayer(cocos2d::CCObject* sender);
	void onUncompleted(cocos2d::CCObject* sender);
	void onSongFilter(cocos2d::CCObject* sender);
	void audioPrevious(cocos2d::CCObject* sender);
	void audioNext(cocos2d::CCObject* sender);
	void selectSong(int song);
	void updateAudioLabel();

	// not zeroed in the binary (no ctor), init sets them all
	cocos2d::CCLabelBMFont* m_audioLabel = nullptr; // 0x1a4
	CCMenuItemSpriteExtra* m_leftBtn = nullptr; // 0x1a8
	CCMenuItemSpriteExtra* m_rightBtn = nullptr; // 0x1ac
};

#endif
