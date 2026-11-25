#include "CCMenuItemSpriteExtra.h"
#include "../GameSoundManager.h"

USING_NS_CC;

CCMenuItemSpriteExtra::CCMenuItemSpriteExtra()
{
	m_scaleVar = 0.0f;
	m_originalScale = 0.0f;
	m_shouldAnimate = false;
	m_darkenClick = false;
	m_volume = 0.0f;
	m_clickSound = NULL;
}

CCMenuItemSpriteExtra::~CCMenuItemSpriteExtra()
{
}

CCMenuItemSpriteExtra* CCMenuItemSpriteExtra::create(CCNode* normalSprite, CCNode* selectedSprite, CCObject* target, SEL_MenuHandler selector)
{
	CCMenuItemSpriteExtra* pRet = new CCMenuItemSpriteExtra();
	if (pRet->init(normalSprite, selectedSprite, target, selector))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

bool CCMenuItemSpriteExtra::init(CCNode* normalSprite, CCNode* selectedSprite, CCObject* target, SEL_MenuHandler selector)
{
	if (!CCMenuItemSprite::initWithNormalSprite(normalSprite, selectedSprite, NULL, target, selector))
		return false;

	m_originalScale = 1.0f;
	normalSprite->setAnchorPoint(ccp(0.5f, 0.5f));
	this->setContentSize(CCSize(normalSprite->getContentSize().width * normalSprite->getScaleX(),
		normalSprite->getContentSize().height * normalSprite->getScaleY()));
	normalSprite->setPosition(normalSprite->getParent()->convertToNodeSpace(CCPointZero));

	m_shouldAnimate = true;
	this->setClickSound(NULL);
	m_volume = 0.6f;
	m_scaleVar = 1.26f;
	return true;
}

void CCMenuItemSpriteExtra::activate()
{
	if (!m_bEnabled)
		return;

	this->stopAllActions();
	this->setScale(m_originalScale);

	if (m_clickSound)
		GameSoundManager::sharedManager()->playEffect(m_clickSound, 1.0f, 0.0f, m_volume);

	CCMenuItem::activate();
}

void CCMenuItemSpriteExtra::selected()
{
	if (!m_bEnabled)
		return;

	CCMenuItemSprite::selected();

	if (m_shouldAnimate)
	{
		this->stopActionByTag(0);
		CCAction* action = CCEaseBounceOut::create(CCScaleTo::create(0.3f, m_originalScale * m_scaleVar));
		action->setTag(0);
		this->runAction(action);
	}
	else if (m_darkenClick)
	{
		static_cast<CCSprite*>(this->getNormalImage())->setColor(ccc3(200, 200, 200));
	}
}

void CCMenuItemSpriteExtra::unselected()
{
	if (!m_bEnabled)
		return;

	CCMenuItemSprite::unselected();

	if (m_shouldAnimate)
	{
		this->stopActionByTag(0);
		CCAction* action = CCEaseBounceOut::create(CCScaleTo::create(0.4f, m_originalScale));
		action->setTag(0);
		this->runAction(action);
	}
	else if (m_darkenClick)
	{
		static_cast<CCSprite*>(this->getNormalImage())->setColor(ccc3(255, 255, 255));
	}
}

void CCMenuItemSpriteExtra::setSizeMult(float size)
{
	CCNode* normalImage = this->getNormalImage();
	if (!normalImage)
		return;

	CCSize oldSize = this->getContentSize();
	CCSize newSize(normalImage->getContentSize().width * normalImage->getScaleX() * size,
		normalImage->getContentSize().height * normalImage->getScaleY() * size);
	this->setContentSize(newSize);

	CCSize diff(newSize.width - oldSize.width, newSize.height - oldSize.height);
	normalImage->setPosition(normalImage->getPosition() + ccp(diff.width * 0.5f, diff.height * 0.5f));
}
