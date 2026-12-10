#include "GJCommentListLayer.h"
USING_NS_CC;

// inlined into create in the binary (0x3f1a10)
GJCommentListLayer::GJCommentListLayer()
{
	m_listView = nullptr;
}

// 0x3ec710
GJCommentListLayer::~GJCommentListLayer()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

GJCommentListLayer* GJCommentListLayer::create(BoomListView* listView, const char* title, ccColor4B color, float width, float height)
{
	GJCommentListLayer* pRet = new GJCommentListLayer();
	if (pRet->init(listView, title, color, width, height)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// title is unused by the binary
bool GJCommentListLayer::init(BoomListView* listView, const char* title, ccColor4B color, float width, float height)
{
	if (!CCLayerColor::initWithColor(color, width, height))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);

	CCSprite* topBorder = CCSprite::createWithSpriteFrameName("GJ_commentTop_001.png");
	topBorder->setFlipY(true);
	topBorder->setPosition(ccp(width * 0.5f, 4.0f));
	addChild(topBorder, 10);

	CCSprite* bottomBorder = CCSprite::createWithSpriteFrameName("GJ_commentTop_001.png");
	bottomBorder->setPosition(ccp(width * 0.5f, height - 4.0f));
	bottomBorder->setAnchorPoint(ccp(0.5f, 0.5f));
	addChild(bottomBorder, 10);

	CCSprite* sideL = CCSprite::createWithSpriteFrameName("GJ_commentSide_001.png");
	sideL->setAnchorPoint(ccp(0.0f, 0.0f));
	addChild(sideL, 9);
	sideL->setPosition(ccp(-7.5f, 0.0f));
	// binary reads CCSprite::m_obRect.size.height (0x13c)
	sideL->setScaleY((height - 5.0f) / sideL->getTextureRect().size.height);

	CCSprite* sideR = CCSprite::createWithSpriteFrameName("GJ_commentSide_001.png");
	sideR->setAnchorPoint(ccp(1.0f, 0.0f));
	addChild(sideR, 9);
	sideR->setPosition(ccp(width + 7.5f, 0.0f));
	sideR->setScaleY(sideL->getScaleY());
	sideR->setFlipX(true);

	if (listView) {
		m_listView = listView;
		addChild(listView, 6);
	}

	return true;
}
