#include "TutorialPopup.h"
USING_NS_CC;

TutorialPopup::TutorialPopup()
{
	m_internalLayer = NULL;
	m_hasCallback = false;
	m_callback = NULL;
	m_nextBtn = NULL;
}

TutorialPopup::~TutorialPopup()
{
	this->removeAllChildrenWithCleanup(true);
	CCTextureCache::sharedTextureCache()->removeTextureForKey(m_fileName.c_str());
}

TutorialPopup* TutorialPopup::create(std::string file)
{
	TutorialPopup* pRet = new TutorialPopup();
	if (pRet->init(file))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

bool TutorialPopup::init(std::string file)
{
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	this->setTouchEnabled(true);
	this->setKeypadEnabled(true);

	m_fileName = file;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	this->addChild(m_internalLayer);

	CCSprite* image = CCSprite::create(file.c_str());
	image->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 30.0f));
	m_internalLayer->addChild(image, 1);

	CCSprite* nextSpr = CCSprite::createWithSpriteFrameName("NextBtn_001.png");
	m_nextBtn = CCMenuItemSpriteExtra::create(nextSpr, NULL, this, menu_selector(TutorialPopup::closeTutorial));

	m_buttonMenu = CCMenu::create(m_nextBtn, NULL);
	m_internalLayer->addChild(m_buttonMenu, 10);
	// binary reads CCSprite::m_obRect.size.height (0x13c)
	m_buttonMenu->setPosition(image->getPosition() + ccp(0.0f, -image->getTextureRect().size.height * 0.5f - 35.0f));

	m_nextBtn->setScale(0.8f);
	m_nextBtn->setVisible(false);

	m_controlTouchID = -1;
	return true;
}

void TutorialPopup::registerForCallback(SEL_MenuHandler callback, CCNode* target)
{
	m_callback = callback;
	m_hasCallback = true;
	// the binary stores the target in FLAlertLayer's m_pParent slot (2.011: 0x19c)

	m_pParent = reinterpret_cast<FLAlertLayerProtocol*>(target);
}

void TutorialPopup::closeTutorial(CCObject* sender)
{
	this->setKeypadEnabled(false);
	if (m_hasCallback)
		(reinterpret_cast<CCNode*>(m_pParent)->*m_callback)(this);
	this->removeFromParentAndCleanup(true);
}

void TutorialPopup::keyBackClicked()
{
	this->closeTutorial(NULL);
}

void TutorialPopup::animateMenu()
{
	m_nextBtn->setScale(0.1f);
	m_nextBtn->setVisible(true);
	m_nextBtn->runAction(CCEaseElasticOut::create(CCScaleTo::create(0.5f, 1.0f), 0.6f));
}

void TutorialPopup::show()
{
	FLAlertLayer::show();
	this->runAction(CCSequence::create(CCDelayTime::create(0.5f), CCCallFunc::create(this, callfunc_selector(TutorialPopup::animateMenu)), NULL));
}
