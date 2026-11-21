#include "BonusDropdown.h"
#include "PriceLabel.h"
USING_NS_CC;

// 0x15d390
BonusDropdown::~BonusDropdown()
{
}

// 0x15d740
BonusDropdown* BonusDropdown::create(std::string text, int price)
{
	BonusDropdown* ret = new BonusDropdown();
	if (ret && ret->init(text, price)) {
		ret->autorelease();
		return ret;
	}
	CC_SAFE_DELETE(ret);
	return NULL;
}

// 0x15d410
bool BonusDropdown::init(std::string text, int price)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* bg = CCSprite::createWithSpriteFrameName("shopTabBG_001.png");
	bg->setPosition(CCPoint(winSize.width * 0.5f, bg->getContentSize().height * 0.5f));
	bg->setScaleX(1.8f);

	m_height = bg->getContentSize().height - 2.0f;
	m_layer = CCLayerColor::create(ccc4(0, 0, 0, 0), winSize.width, m_height);
	addChild(m_layer);
	m_layer->setPosition(CCPoint(0, winSize.height));
	m_layer->addChild(bg);

	PriceLabel* priceLabel = PriceLabel::create(price);
	priceLabel->setPosition(bg->getPosition() + CCPoint(100.0f, -4.0f));
	priceLabel->setAnchorPoint(CCPoint(1.0f, 0.5f));
	priceLabel->setScale(0.9f);
	m_layer->addChild(priceLabel);

	CCLabelBMFont* label = CCLabelBMFont::create(text.c_str(), "bigFont.fnt");
	label->setPosition(bg->getPosition() + CCPoint(-134.0f, -1.0f));
	label->setAnchorPoint(CCPoint(0, 0.5f));
	label->setScale(0.9f);
	m_layer->addChild(label, 2);

	return true;
}

// 0x15d850
void BonusDropdown::show()
{
	CCNode* scene = m_targetScene ? m_targetScene : CCDirector::sharedDirector()->getRunningScene();
	scene->addChild(this, 105);

	CCActionInterval* moveDown = CCEaseInOut::create(CCMoveBy::create(1.0f, CCPoint(0, -m_height)), 2.0f);
	CCDelayTime* delay = CCDelayTime::create(1.5f);
	CCActionInterval* moveUp = CCEaseInOut::create(CCMoveBy::create(1.0f, CCPoint(0, m_height)), 2.0f);
	CCCallFunc* remove = CCCallFunc::create(this, callfunc_selector(CCNode::removeMeAndCleanup));
	m_layer->runAction(CCSequence::create(moveDown, delay, moveUp, remove, NULL));
}
