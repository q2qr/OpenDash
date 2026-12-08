#ifndef _MORE_SEARCH_LAYER_H_
#define _MORE_SEARCH_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCTextInputNode.h"

class CCMenuItemSpriteExtra;

// size 0x1e4
class MoreSearchLayer : public FLAlertLayer, public TextInputDelegate {
public:
	virtual ~MoreSearchLayer();
	static MoreSearchLayer* create();
	bool init();

	virtual void keyBackClicked();
	virtual void textInputShouldOffset(CCTextInputNode* input, float offset);
	virtual void textInputReturn(CCTextInputNode* input);

	void createToggleButton(std::string text, cocos2d::SEL_MenuHandler selector, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint position);
	void onClose(cocos2d::CCObject* sender);
	void onInfo(cocos2d::CCObject* sender);
	void onFeatured(cocos2d::CCObject* sender);
	void onOriginal(cocos2d::CCObject* sender);
	void onTwoPlayer(cocos2d::CCObject* sender);
	void onUncompleted(cocos2d::CCObject* sender);
	void onNoStar(cocos2d::CCObject* sender);
	void onSongFilter(cocos2d::CCObject* sender);
	void onSongMode(cocos2d::CCObject* sender);
	void toggleSongNodes(bool custom, bool hideAll);
	void audioPrevious(cocos2d::CCObject* sender);
	void audioNext(cocos2d::CCObject* sender);
	void selectSong(int song);
	void updateAudioLabel();

	// not zeroed in the binary (no ctor), init sets them all
	cocos2d::CCLabelBMFont* m_audioLabel = nullptr; // 0x1c0
	CCMenuItemSpriteExtra* m_leftBtn = nullptr; // 0x1c4
	CCMenuItemSpriteExtra* m_rightBtn = nullptr; // 0x1c8
	CCMenuItemSpriteExtra* m_normalBtn = nullptr; // 0x1cc
	CCMenuItemSpriteExtra* m_customBtn = nullptr; // 0x1d0
	CCTextInputNode* m_songIDInput = nullptr; // 0x1d4
	cocos2d::CCArray* m_songNodes = nullptr; // 0x1d8, shown while the song filter is on
	cocos2d::CCArray* m_normalSongNodes = nullptr; // 0x1dc
	cocos2d::CCArray* m_customSongNodes = nullptr; // 0x1e0
};

#endif
