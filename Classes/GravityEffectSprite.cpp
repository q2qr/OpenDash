#include "GravityEffectSprite.h"
USING_NS_CC;

// @0x1cb460
GravityEffectSprite::~GravityEffectSprite()
{
}

// @0x1da560
GravityEffectSprite* GravityEffectSprite::create()
{
	GravityEffectSprite* pRet = new GravityEffectSprite();
	if (pRet && pRet->init()) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

// @0x1cc530
bool GravityEffectSprite::init()
{
	if (!CCSprite::init())
		return false;

	CCSpriteBatchNode* batch = CCSpriteBatchNode::create("gravityLine_001.png", 22);
	batch->setTag(1);
	addChild(batch);
	ccBlendFunc additive = { GL_SRC_ALPHA, GL_ONE };
	batch->setBlendFunc(additive);

	float scaleFactor = CCDirector::sharedDirector()->getContentScaleFactor();
	float scaleX = scaleFactor * 480.0f / CCDirector::sharedDirector()->getScreenRight();
	float spacing = (CCDirector::sharedDirector()->getScreenRight() - 60.0f) / 22.0f;

	for (int i = 0; i < 22; i++) {
		CCSprite* line = CCSprite::create("gravityLine_001.png");
		batch->addChild(line);
		line->setPosition(ccp(30.0f - CCDirector::sharedDirector()->getScreenRight() * 0.5f + i * spacing + CCRANDOM_0_1() * spacing,
			CCRANDOM_MINUS1_1() * 10.0f));
		line->setScaleX((CCRANDOM_0_1() * 4.0f + 2.0f) * scaleX);
		line->setScaleY((CCRANDOM_0_1() + 2.0f) * scaleFactor);
		line->setOpacity((GLubyte)(CCRANDOM_0_1() * 130.0f + 50.0f));
	}
	return true;
}

// @0x1cb420
void GravityEffectSprite::draw()
{
}

// @0x1dc000
void GravityEffectSprite::updateSpritesColor(ccColor3B color)
{
	CCNode* batch = getChildByTag(1);
	if (!batch)
		return;
	CCArray* children = batch->getChildren();
	for (unsigned int i = 0; i < children->count(); i++)
		static_cast<CCSprite*>(children->objectAtIndex(i))->setColor(color);
}
