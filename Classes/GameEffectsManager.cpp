#include "GameEffectsManager.h"
USING_NS_CC;

// 0x001e3e30
GameEffectsManager* GameEffectsManager::create(PlayLayer* playLayer)
{
	GameEffectsManager* pRet = new GameEffectsManager();
	if (pRet->init(playLayer)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

// 0x001e3e10
bool GameEffectsManager::init(PlayLayer* playLayer)
{
	m_playLayer = playLayer;
	return true;
}

// 0x001e3ed0
void GameEffectsManager::scaleParticle(CCParticleSystemQuad* particle, float scale)
{
	if (particle->getPositionType() == kCCPositionTypeGrouped) {
		particle->setScale(particle->getScale() * scale);
		return;
	}

	particle->setStartSize(particle->getStartSize() * scale);
	particle->setStartSizeVar(particle->getStartSizeVar() * scale);
	particle->setEndSize(particle->getEndSize() * scale);
	particle->setEndSizeVar(particle->getEndSizeVar() * scale);
	particle->setPosVar(particle->getPosVar() * scale);

	if (particle->getEmitterMode() != kCCParticleModeGravity)
		return;

	particle->setSpeed(particle->getSpeed() * scale);
	particle->setSpeedVar(particle->getSpeedVar() * scale);
}

// 0x001e4080
void GameEffectsManager::addParticleEffect(CCParticleSystemQuad* particle, int)
{
}
