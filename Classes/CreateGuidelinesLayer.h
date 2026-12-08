#ifndef _CREATE_GUIDELINES_LAYER_H_
#define _CREATE_GUIDELINES_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"

class LevelSettingsObject;
class CCTextInputNode;

// 1.93: size 0x1e8 (operator new in CreateGuidelinesLayer::create @0x1ce970; ctor inlined there)
// Records taps against the level song and stores them as "time~0~" pairs in LevelSettingsObject::m_songString.
class CreateGuidelinesLayer : public FLAlertLayer, public FLAlertLayerProtocol {
public:
	CreateGuidelinesLayer();
	virtual ~CreateGuidelinesLayer();
	static CreateGuidelinesLayer* create(LevelSettingsObject* settings);
	bool init(LevelSettingsObject* settings);

	virtual void update(float dt);
	virtual bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchCancelled(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void registerWithTouchDispatcher();
	virtual void keyBackClicked();
	virtual void FLAlert_Clicked(FLAlertLayer* alert, bool btn2);

	void doClearGuidelines();
	std::string getMergedRecordString(std::string oldString, std::string newString);
	void onClearGuidelines(cocos2d::CCObject* sender);
	void onClose(cocos2d::CCObject* sender);
	void onInfo(cocos2d::CCObject* sender);
	void onRecord(cocos2d::CCObject* sender);
	void onStop(cocos2d::CCObject* sender);
	void toggleItems(bool recording);

	LevelSettingsObject* m_settingsObject; // 0x1c0 (retained)
	CCTextInputNode* m_offsetInput; // 0x1c4 (start offset in seconds)
	cocos2d::CCArray* m_idleItems; // 0x1c8 (retained; shown while not recording)
	cocos2d::CCArray* m_recordingItems; // 0x1cc (retained; shown while recording)
	cocos2d::CCLabelBMFont* m_statusLabel; // 0x1d0
	cocos2d::CCSprite* m_tapIndicator; // 0x1d4
	float m_time; // 0x1d8 (song time of the recording)
	bool m_recording; // 0x1dc
	bool m_unk1dd; // 0x1dd (zeroed in the ctor; no other use found)
	int m_recordCount; // 0x1e0 (taps recorded; capped at 1000)
	std::string m_recordString; // 0x1e4
};

#endif
