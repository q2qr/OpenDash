#ifndef __SONG_OPTIONS_LAYER_H__
#define __SONG_OPTIONS_LAYER_H__

#include "cocos2d.h"
#include "FLAlertLayer.h"

class LevelSettingsObject;
class CCTextInputNode;
class CCMenuItemSpriteExtra;

// 1.93: song settings popup (fade in / fade out / start offset). Object size 0x1c8 (create).
class SongOptionsLayer : public FLAlertLayer {
public:
	SongOptionsLayer();
	virtual ~SongOptionsLayer();

	static SongOptionsLayer* create(LevelSettingsObject* levelSettings);
	bool init(LevelSettingsObject* levelSettings);

	virtual void keyBackClicked();

	void onClose(cocos2d::CCObject* sender);
	void onFadeIn(cocos2d::CCObject* sender);
	void onFadeOut(cocos2d::CCObject* sender);
	void onInfo(cocos2d::CCObject* sender);
	void onPlayback(cocos2d::CCObject* sender);
	void updatePlaybackBtn();

	LevelSettingsObject* m_levelSettings; // 0x1bc (retained)
	CCTextInputNode* m_offsetInput; // 0x1c0
	CCMenuItemSpriteExtra* m_playbackBtn; // 0x1c4
};

#endif
