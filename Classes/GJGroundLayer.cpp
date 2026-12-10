#include "GJGroundLayer.h"
#include "GameManager.h"
#include <cmath>
USING_NS_CC;

// inlined into GJGroundLayer::create (0x367fb0)
GJGroundLayer::GJGroundLayer()
{
	m_groundSprite3 = nullptr;
	m_groundSprite4 = nullptr;
	m_groundWidth = 0;
	m_line = nullptr;
	m_isActive = false;
	m_lineBlending = false;
	m_lineID = 0;
}

// 0x3671f0
GJGroundLayer::~GJGroundLayer()
{
}

// 0x367fb0
GJGroundLayer* GJGroundLayer::create(int groundID, int lineID)
{
	GJGroundLayer* ret = new GJGroundLayer();
	if (ret->init(groundID, lineID)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

// 0x3679c0
bool GJGroundLayer::init(int groundID, int lineID)
{
	if (!CCLayer::init())
		return false;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	const char* texture = GameManager::sharedState()->getGTexture(groundID);

	m_lineBlending = true;
	createLine(lineID);

	CCSprite* leftShadow = CCSprite::createWithSpriteFrameName("groundSquareShadow_001.png");
	leftShadow->setAnchorPoint(ccp(0, 1));
	leftShadow->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() - 1, 90));
	addChild(leftShadow, 6);
	leftShadow->setTag(0);

	CCSprite* rightShadow = CCSprite::createWithSpriteFrameName("groundSquareShadow_001.png");
	rightShadow->setAnchorPoint(ccp(1, 1));
	rightShadow->setPosition(ccp(CCDirector::sharedDirector()->getScreenRight() + 1, 90));
	addChild(rightShadow, 6);
	rightShadow->setFlipX(true);
	rightShadow->setTag(1);

	leftShadow->setOpacity(100);
	rightShadow->setOpacity(100);
	leftShadow->setScaleX(0.7f);
	rightShadow->setScaleX(0.7f);
	leftShadow->setBlendFunc({ GL_DST_COLOR, GL_ONE_MINUS_SRC_ALPHA });
	rightShadow->setBlendFunc({ GL_DST_COLOR, GL_ONE_MINUS_SRC_ALPHA });

	m_isActive = false;
	ccColor3B color = { 0, 102, 255 };

	CCSpriteBatchNode* batch = CCSpriteBatchNode::create(texture, 29);
	addChild(batch, 2);
	CCSize texSize = batch->getTexture()->getContentSize();
	m_groundWidth = texSize.width;
	int count = (int)(ceil(winSize.width / texSize.width) + 1.0);
	m_groundYOffset = 128 - texSize.height;
	float groundY = 90 - m_groundYOffset;

	m_groundSprite3 = CCSprite::createWithTexture(batch->getTexture(), CCRectZero);
	m_groundSprite3->setDontDraw(true);
	m_groundSprite3->setPosition(ccp(0, groundY));
	m_groundSprite3->setColor(color);
	batch->addChild(m_groundSprite3);
	batch->setBlendFunc({ GL_ONE, GL_ZERO });
	loadGroundSprites(count, true);
	updateGround01Color(color);

	if (groundID < 8 || groundID > 11)
		return true;

	CCSpriteBatchNode* batch2 = CCSpriteBatchNode::create(CCString::createWithFormat("groundSquare_%02d_2_001.png", groundID)->getCString(), 29);
	addChild(batch2, 3);
	m_groundSprite4 = CCSprite::createWithTexture(batch2->getTexture(), CCRectZero);
	m_groundSprite4->setDontDraw(true);
	m_groundSprite4->setPosition(ccp(0, groundY));
	m_groundSprite4->setColor(color);
	batch2->addChild(m_groundSprite4);
	loadGroundSprites(count, false);
	// 2.011 calls updateGround01Color (not 02) here
	updateGround01Color(color);
	return true;
}

// 0x3677a0
void GJGroundLayer::createLine(int lineID)
{
	if (m_line) {
		m_line->removeFromParent();
		m_line = nullptr;
	}
	m_lineID = lineID;
	float xMod = 0.5f;
	float yOffset;
	if (lineID > 2) {
		m_lineID = 2;
		yOffset = 0.2f;
	} else {
		m_lineID = lineID > 0 ? lineID : 1;
		yOffset = m_lineID == 1 ? 0.5f : 0.2f;
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	m_line = CCSprite::createWithSpriteFrameName(CCString::createWithFormat("floorLine_%02d_001.png", m_lineID)->getCString());
	addChild(m_line, 5);
	m_line->setPosition(ccp(xMod * winSize.width, yOffset + 90));
	m_line->setAnchorPoint(ccp(0.5f, 1));
	m_line->setTag(2);
	if (m_lineBlending)
		m_line->setBlendFunc({ GL_SRC_ALPHA, GL_ONE });
	if (m_lineID == 2)
		m_line->setScaleX((winSize.width + 10) / m_line->getTextureRect().size.width);
}

// 0x367380
void GJGroundLayer::loadGroundSprites(int count, bool firstLayer)
{
	CCSprite* parent = firstLayer ? m_groundSprite3 : m_groundSprite4;
	if (!parent)
		return;

	CCArray* sprites = CCArray::create();
	if (parent->getChildren())
		sprites->addObjectsFromArray(parent->getChildren());
	if (sprites->count() == (unsigned int)count)
		return;

	if ((unsigned int)count <= sprites->count()) {
		int excess = sprites->count() - count;
		if (excess <= 0)
			return;
		do {
			if (!sprites->count())
				return;
			excess--;
			parent->removeChild((CCNode*)sprites->lastObject(), true);
			sprites->removeLastObject(true);
		} while (excess);
		return;
	}

	int i = sprites->count();
	if (count <= i)
		return;
	ccColor3B color = { 166, 166, 166 };
	do {
		CCSprite* sprite = CCSprite::createWithTexture(parent->getTexture());
		parent->addChild(sprite);
		sprite->setPosition(ccp(i * sprite->getTextureRect().size.width, firstLayer ? 0 : m_groundYOffset));
		i++;
		sprite->setAnchorPoint(ccp(0, 1));
		sprite->setColor(color);
	} while (i != count);
}

// 0x367670
void GJGroundLayer::updateGroundPos(CCPoint pos)
{
	m_groundSprite3->setPosition(pos);
	if (m_groundSprite4)
		m_groundSprite4->setPosition(pos);
}

// 0x3676c0
void GJGroundLayer::updateGround01Color(ccColor3B color)
{
	CCArray* children = m_groundSprite3->getChildren();
	for (unsigned int i = 0; i < children->count(); i++)
		((CCSprite*)children->objectAtIndex(i))->setColor(color);
}

// 0x367730
void GJGroundLayer::updateGround02Color(ccColor3B color)
{
	if (!m_groundSprite4)
		return;
	CCArray* children = m_groundSprite4->getChildren();
	for (unsigned int i = 0; i < children->count(); i++)
		((CCSprite*)children->objectAtIndex(i))->setColor(color);
}

// 0x3680c0
void GJGroundLayer::updateGroundWidth()
{
	if (!getParent())
		return;
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	getPosition(); // TODO: 2.011 calls getPosition() here and ignores the result
	float scale = getParent()->getScale();
	float width = winSize.width / scale + 10;
	int count = (int)(ceilf(width / m_groundWidth) + 1);
	loadGroundSprites(count, true);
	loadGroundSprites(count, false);
	if (m_lineID == 2)
		m_line->setScaleX((winSize.width + 10) / scale / m_line->getTextureRect().size.width);
	m_line->setPosition(ccp(width * 0.5f - 5, m_line->getPosition().y));
}

// 0x368260
void GJGroundLayer::updateLineBlend(bool additive)
{
	if (m_lineBlending == additive)
		return;
	m_lineBlending = additive;
	if (additive)
		m_line->setBlendFunc({ GL_SRC_ALPHA, GL_ONE });
	else
		m_line->setBlendFunc({ GL_ONE, GL_ONE_MINUS_SRC_ALPHA });
}

// 0x3682d0
void GJGroundLayer::hideShadows()
{
	CCNode* left = getChildByTag(0);
	CCNode* right = getChildByTag(1);
	if (left)
		left->setVisible(false);
	if (right)
		right->setVisible(false);
}

// 0x368380
void GJGroundLayer::positionGround(float y)
{
	setPosition(ccp(0, y - 90));
}

// 0x3683f0
float GJGroundLayer::getGroundY()
{
	return m_groundSprite3->getPosition().y + m_groundYOffset;
}

// 0x367150
void GJGroundLayer::fadeInGround(float duration)
{
	stopActionByTag(3);
	CCAction* seq = CCSequence::create(
		CCDelayTime::create(duration),
		CCCallFunc::create(this, callfunc_selector(GJGroundLayer::fadeInFinished)),
		nullptr);
	seq->setTag(3);
	runAction(seq);
}

// 0x367060
void GJGroundLayer::fadeInFinished()
{
	m_isActive = true;
}

// 0x367050
void GJGroundLayer::fadeOutGround(float duration)
{
	m_isActive = false;
}

// 0x367070
void GJGroundLayer::draw()
{
}

// 0x367040
void GJGroundLayer::showGround()
{
	m_isActive = true;
}

// 0x368340
void GJGroundLayer::deactivateGround()
{
	stopAllActions();
	m_isActive = false;
}

// GJFlyGroundLayer

// 0x367310
GJFlyGroundLayer::~GJFlyGroundLayer()
{
}

// 0x368430
GJFlyGroundLayer* GJFlyGroundLayer::create()
{
	GJFlyGroundLayer* ret = new GJFlyGroundLayer();
	if (ret->init()) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

// 0x367080
bool GJFlyGroundLayer::init()
{
	if (!CCLayer::init())
		return false;
	m_isActive = false;
	return true;
}
