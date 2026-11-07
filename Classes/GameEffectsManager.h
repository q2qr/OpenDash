#ifndef __GeometryDash__GameEffectsManager__
#define __GeometryDash__GameEffectsManager__

#include "cocos2d.h"

class PlayLayer;

// size 0xec
class GameEffectsManager : public cocos2d::CCNode {
public:
	GameEffectsManager() : m_playLayer(nullptr) {}
	virtual ~GameEffectsManager() {}

	static GameEffectsManager* create(PlayLayer* playLayer);
	bool init(PlayLayer* playLayer);

	void scaleParticle(cocos2d::CCParticleSystemQuad* particle, float scale);
	void addParticleEffect(cocos2d::CCParticleSystemQuad* particle, int);

protected:
	PlayLayer* m_playLayer; // 0xe8
};

#endif
