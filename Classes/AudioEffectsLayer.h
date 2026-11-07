#ifndef _AUDIO_EFFECTS_LAYER_H
#define _AUDIO_EFFECTS_LAYER_H

#include "cocos2d.h"

// Audio-reactive layer owned by PlayLayer. The audio string (LevelTools::getAudioString)
// is "time;scale;time;scale;...": audioStep() fires triggerEffect(scale) once the
// elapsed time passes each entry, pulsing m_audioScale through an "audioScale" tween.
class AudioEffectsLayer : public cocos2d::CCLayerColor {
public:
	AudioEffectsLayer();
	virtual ~AudioEffectsLayer();

	static AudioEffectsLayer* create(std::string audioString);
	bool init(std::string audioString);

	void audioStep(float dt);
	void resetAudioVars();
	void triggerEffect(float value);
	void goingDown();
	cocos2d::CCSprite* getBGSquare();

	virtual void draw();
	virtual void updateTweenAction(float value, const char* key);

protected:
	cocos2d::CCSpriteBatchNode* m_batchNode; // 0x188
	cocos2d::CCArray* m_audioArray; // 0x18c
	cocos2d::CCArray* m_remainingArray; // 0x190
	float m_audioTime; // 0x194
	float m_targetScale; // 0x198
	bool m_goingDown; // 0x19c

	CC_SYNTHESIZE_READONLY(float, m_audioScale, AudioScale); // 0x1a0
	CC_SYNTHESIZE(bool, m_rainActive, RainActive); // 0x1a4
};

#endif
