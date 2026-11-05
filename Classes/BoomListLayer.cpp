#include "BoomListLayer.h"
USING_NS_CC;

BoomListLayer* BoomListLayer::create(BoomListView* listView, const char* title)
{
	BoomListLayer* pRet = new BoomListLayer();
	if (pRet->init(listView, title)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

bool BoomListLayer::init(BoomListView* listView, const char* title)
{
	if (!CCLayerColor::initWithColor(ccc4(161, 88, 44, 255), 300.0f, 280.0f))
		return false;

	CCSprite* bottomBar = CCSprite::createWithSpriteFrameName("blueBottomBar_001.png");
	bottomBar->setPosition(ccp(150.0f, -10.0f));
	addChild(bottomBar, 10);

	CCSprite* top = CCSprite::createWithSpriteFrameName("highscore_hr_top_001.png");
	top->setPosition(ccp(150.0f, 280.0f));
	top->setAnchorPoint(ccp(0.5f, 1.0f));
	addChild(top, 10);

	CCSprite* sideLeft = CCSprite::createWithSpriteFrameName("highscore_hr_side_001.png");
	sideLeft->setAnchorPoint(ccp(0.0f, 0.0f));
	addChild(sideLeft, 9);
	sideLeft->setScaleY(280.0f / sideLeft->getTextureRect().size.height);

	CCSprite* sideRight = CCSprite::createWithSpriteFrameName("highscore_hr_side_001.png");
	sideRight->setAnchorPoint(ccp(1.0f, 0.0f));
	addChild(sideRight, 9);
	sideRight->setPosition(ccp(300.0f, 0.0f));
	sideRight->setScaleY(sideLeft->getScaleY());
	sideRight->setFlipX(true);

	CCSprite* tabBG = CCSprite::createWithSpriteFrameName("fullTabBG_001.png");
	addChild(tabBG);
	tabBG->setPosition(ccp(top->getPosition().x, 293.0f));

	CCLabelBMFont* titleLabel = CCLabelBMFont::create(title, "goldFont.fnt");
	addChild(titleLabel);
	titleLabel->setPosition(tabBG->getPosition() + ccp(0.0f, -1.0f));

	addChild(listView, 6);
	return true;
}
