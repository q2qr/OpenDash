#include "EndPortalObject.h"
#include "GameManager.h"
USING_NS_CC;

// 0x216e30
bool EndPortalObject::init() {
	if (!GameObject::init("edit_eLevelEndBtn_001.png"))
		return false;

	// binary passes a TU-local static CCRect from .bss (header-defined const CCRectZero)
	setTextureRect(CCRectZero);
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_shouldSpawn = false;
	unk_0x1d0 = false;
	m_isInvisible = false;
	m_dontTransform = true;
	m_type = Decoration;

	CCParticleSystemQuad* particle = createAndAddParticle(7, "endEffectPortal.plist", 3, kCCPositionTypeGrouped);
	if (particle) {
		particle->setStartRadius(winSize.height * 0.5f);
		unk_0x1f4 = CCPoint(-15.0f, 0.0f);

		ccColor3B startColor = GameManager::sharedState()->getPlayLayer()->getPlayer()->getGlowColor1();
		particle->setStartColor(ccc4f(startColor.r / 255.0f, startColor.g / 255.0f, startColor.b / 255.0f, 1.0f));
		ccColor3B endColor = GameManager::sharedState()->getPlayLayer()->getPlayer()->getGlowColor1();
		particle->setEndColor(ccc4f(endColor.r / 255.0f, endColor.g / 255.0f, endColor.b / 255.0f, 1.0f));
	}

	m_gradientBar = CCSprite::createWithSpriteFrameName("gradientBar.png");
	GameManager::sharedState()->getPlayLayer()->getBatchNodeAdd()->addChild(m_gradientBar);
	ccBlendFunc blend = { GL_SRC_ALPHA, GL_ONE };
	m_gradientBar->setBlendFunc(blend);
	m_gradientBar->setScaleY(winSize.height * 1.5f / m_gradientBar->getTextureRect().size.height);

	int count = (int)roundf(winSize.height * 1.5f / 30.0f);
	for (int i = 0; i < count; i++) {
		CCSprite* square = CCSprite::createWithSpriteFrameName("square_02_001.png");
		addChild(square);
		square->setRotation(-90.0f);
		square->setPosition(CCPoint(0.0f, (count / 2) * 30.0f - i * 30.0f));
	}

	m_ignoreScreenCheck = true;
	return true;
}

// 0x2167c0
void EndPortalObject::calculateSpawnXPos() {
	m_spawnXPos = m_startPos.x - 300.0f;
}

// 0x216840
void EndPortalObject::setPosition(CCPoint const& position) {
	GameObject::setPosition(position);

	if (m_gradientBar)
		m_gradientBar->setPosition(position + CCPoint(-29.0f, 0.0f));

	if (m_particleSystem)
		m_particleSystem->setPosition(getPosition() + unk_0x1f4);
}

// 0x216930
void EndPortalObject::setVisible(bool visible) {
	bool wasVisible = isVisible();
	GameObject::setVisible(visible);

	if (!visible || wasVisible)
		return;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	float y;
	if (GameManager::sharedState()->getPlayLayer()->getPlayer()->getFlyMode())
		y = winSize.height * 0.5f + GameManager::sharedState()->getPlayLayer()->getCameraPos().y;
	else
		y = MAX(225.0f, winSize.height * 0.5f + GameManager::sharedState()->getPlayLayer()->getCameraPos().y);

	setStartPos(CCPoint(getPosition().x, y));

	if (m_particleSystem)
		m_particleSystem->update(1.0f);
}

// 0x216b20
void EndPortalObject::triggerObject() {
	if (GameManager::sharedState()->getPlayLayer()->getPlayer()->getIsDead())
		return;

	GameManager::sharedState()->getPlayLayer()->setEndTriggered(true);
	GameManager::sharedState()->getPlayLayer()->getUILayer()->disableMenu();

	PlayerObject* player = GameManager::sharedState()->getPlayLayer()->getPlayer();
	player->lockPlayer();
	player->toggleGhostEffect(GhostType::Enabled);

	CCPoint playerPos = player->getPosition();
	CCPoint endPos = getStartPos() + CCPoint(50.0f, 0.0f);

	ccBezierConfig bezier;
	bezier.controlPoint_1 = CCPoint(playerPos.x, playerPos.y);
	bezier.controlPoint_2 = CCPoint(playerPos.x + 40.0f, endPos.y + 150.0f);
	bezier.endPosition = CCPoint(endPos.x, endPos.y - 20.0f);

	CCActionInterval* move = CCEaseIn::create(CCBezierTo::create(1.0f, bezier), 1.2f);
	CCCallFunc* complete = CCCallFunc::create(GameManager::sharedState()->getPlayLayer(), callfunc_selector(PlayLayer::levelComplete));
	player->runAction(CCSequence::create(move, complete, NULL));
	player->runAction(CCEaseIn::create(CCRotateBy::create(1.0f, 360.0f), 1.5f));
}

// 0x217590
void EndPortalObject::updateColors(ccColor3B color) {
	if (m_particleSystem) {
		m_particleSystem->setStartColor(ccc4f(color.r / 255.0f, color.g / 255.0f, color.b / 255.0f, 1.0f));
		m_particleSystem->setEndColor(ccc4f(color.r / 255.0f, color.g / 255.0f, color.b / 255.0f, 1.0f));
	}
	m_gradientBar->setColor(color);
}
