#include "SimplePlayer.h"
USING_NS_CC;

SimplePlayer::SimplePlayer()
{
	m_firstLayer = NULL;
	m_secondLayer = NULL;
	m_birdDome = NULL;
	m_outlineSprite = NULL;
	m_special = 0;
}

SimplePlayer* SimplePlayer::create(int iconID)
{
	auto pRet = new SimplePlayer;

	if (pRet && pRet->init(iconID))
	{
		pRet->autorelease();
		return pRet;
	}

	CC_SAFE_DELETE(pRet);
	return nullptr;
}

bool SimplePlayer::init(int iconID)
{
#if (CC_TARGET_PLATFORM != CC_PLATFORM_WIN32)
    int id = std::min(iconID, 48) <= 0 ? 1 : std::min(iconID, 48);
#else
	int id = (std::min)(iconID, 48) <= 0 ? 1 : (std::min)(iconID, 48);
#endif
    std::string layer1 = CCString::createWithFormat("player_%02d_001.png", id)->getCString();
    std::string layer2 = CCString::createWithFormat("player_%02d_2_001.png", id)->getCString();
    std::string layerGlow = CCString::createWithFormat("player_%02d_glow_001.png", id)->getCString();
    
	if (!CCSprite::init())
		return false;

	// the binary passes an uninitialised global CCRect / CCPoint (0x75fdf8 / 0x75fdf0) here
	setTextureRect(CCRectZero);

	m_firstLayer = CCSprite::createWithSpriteFrameName(layer1.c_str());
	addChild(m_firstLayer, 1);

	m_secondLayer = CCSprite::createWithSpriteFrameName(layer2.c_str());
	m_firstLayer->addChild(m_secondLayer, -1);
	m_secondLayer->setPosition(m_firstLayer->convertToNodeSpace(CCPointZero));

	m_birdDome = CCSprite::createWithSpriteFrameName(layer2.c_str());
	m_firstLayer->addChild(m_birdDome, -2);
	m_birdDome->setPosition(m_firstLayer->convertToNodeSpace(CCPointZero));

	m_outlineSprite = CCSprite::createWithSpriteFrameName(layerGlow.c_str());
	m_firstLayer->addChild(m_outlineSprite, -3);
	m_outlineSprite->setPosition(m_firstLayer->convertToNodeSpace(CCPointZero));
	m_outlineSprite->setVisible(false);

    return true;
}

void SimplePlayer::updatePlayerFrame(int iconID, IconType type)
{
	const char* prefix;
	int maxID;
	switch (type) {
	case IconType::Ball:
		prefix = "player_ball";
		maxID = 10;
		break;
	case IconType::UFO:
		prefix = "bird";
		maxID = 10;
		break;
	case IconType::Ship:
		prefix = "ship";
		maxID = 18;
		break;
	case IconType::Dart:
		prefix = "dart";
		maxID = 1;
		break;
	default:
		prefix = "player";
		maxID = 48;
		break;
	}

	if (iconID > maxID)
		iconID = maxID;
	else if (iconID <= 0)
		iconID = 1;

	const char* firstFrame = CCString::createWithFormat("%s_%02d_001.png", prefix, iconID)->getCString();
	const char* secondFrame = CCString::createWithFormat("%s_%02d_2_001.png", prefix, iconID)->getCString();
	const char* domeFrame = NULL;
	if (type == IconType::UFO)
		domeFrame = CCString::createWithFormat("%s_%02d_3_001.png", prefix, iconID)->getCString();
	const char* glowFrame = CCString::createWithFormat("%s_%02d_glow_001.png", prefix, iconID)->getCString();

	setFrames(firstFrame, secondFrame, domeFrame, glowFrame);

	switch (type) {
	case IconType::Cube:
	case IconType::Ship:
	case IconType::Dart:
		m_firstLayer->setScale(1.0f);
		m_firstLayer->setPosition(ccp(0.0f, 0.0f));
		break;
	case IconType::Ball:
		m_firstLayer->setScale(0.88f);
		m_firstLayer->setPosition(ccp(0.0f, 0.0f));
		break;
	case IconType::UFO:
		m_firstLayer->setScale(0.9f);
		m_firstLayer->setPosition(ccp(0.0f, -7.0f));
		break;
	default:
		break;
	}
}

void SimplePlayer::setFrames(char const* firstLayer, char const* secondLayer, char const* birdDome, char const* outlineSprite)
{
	CCSpriteFrameCache* cache = CCSpriteFrameCache::sharedSpriteFrameCache();
	m_firstLayer->setDisplayFrame(cache->spriteFrameByName(firstLayer));
	m_secondLayer->setDisplayFrame(cache->spriteFrameByName(secondLayer));
	m_outlineSprite->setDisplayFrame(cache->spriteFrameByName(outlineSprite));

	CCSize size = m_firstLayer->getContentSize();
	m_secondLayer->setPosition(ccp(size.width * 0.5f, size.height * 0.5f));
	m_outlineSprite->setPosition(m_secondLayer->getPosition());

	if (birdDome) {
		m_birdDome->setDisplayFrame(cache->spriteFrameByName(birdDome));
		m_birdDome->setPosition(m_secondLayer->getPosition());
		m_birdDome->setVisible(true);
	}
	else {
		m_birdDome->setVisible(false);
	}
}

void SimplePlayer::updateColors()
{
	ccColor3B firstColor = m_firstLayer->getColor();
	ccColor3B secondColor = m_secondLayer->getColor();
	bool firstBlack = firstColor.r == 0 && firstColor.g == 0 && firstColor.b == 0;
	bool secondBlack = secondColor.r == 0 && secondColor.g == 0 && secondColor.b == 0;

	if (firstBlack) {
		m_outlineSprite->setColor(secondBlack ? ccc3(255, 255, 255) : secondColor);
		m_outlineSprite->setVisible(true);
	}
	else {
		m_outlineSprite->setColor(secondBlack ? firstColor : secondColor);
		m_outlineSprite->setVisible(m_special == 2);
	}
}

void SimplePlayer::setColor(ccColor3B const& color)
{
	m_firstLayer->setColor(color);
	updateColors();
}

void SimplePlayer::setSecondColor(ccColor3B const& color)
{
	m_secondLayer->setColor(color);
	updateColors();
}

// @0x2659c0
void SimplePlayer::setOpacity(GLubyte opacity)
{
	m_firstLayer->setOpacity(opacity);
	m_secondLayer->setOpacity(opacity);
	m_birdDome->setOpacity(opacity);
	m_outlineSprite->setOpacity(opacity);
}
