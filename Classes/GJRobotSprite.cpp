#include "GJRobotSprite.h"
#include "CCPartAnimSprite.h"
#include "CCSpritePart.h"
#include "SpriteAnimationManager.h"
#include "GameToolbox.h"
USING_NS_CC;

// inlined into GJRobotSprite::create (0x3fcaa0)
GJRobotSprite::GJRobotSprite()
{
	unk_0x1e0 = false;
	m_color01 = ccc3(255, 255, 255);
	m_color02 = ccc3(255, 255, 255);
	m_secondSprites = nullptr;
	m_glowSprite = nullptr;
	m_fireBoostSprite = nullptr;
	m_headSprite = nullptr;
}

// 0x3fc180
GJRobotSprite::~GJRobotSprite()
{
	CC_SAFE_RELEASE(m_secondSprites);
	CC_SAFE_RELEASE(unk_0x1dc);
}

// 0x3fc250 (local helper, no symbol): replaces every "_001.png" in frame with suffix
static std::string replaceFrameSuffix(const char* frame, std::string suffix)
{
	std::string result = frame;
	std::string from = "_001.png";
	std::string::size_type pos = 0;
	while ((pos = result.find(from, pos)) != std::string::npos) {
		result.replace(pos, from.length(), suffix.c_str(), suffix.length());
		pos += suffix.length();
	}
	return result;
}

// 0x3fcaa0
GJRobotSprite* GJRobotSprite::create()
{
	GJRobotSprite* ret = new GJRobotSprite();
	if (ret->init()) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

// 0x3fc3a0
bool GJRobotSprite::init()
{
	if (!initWithType("Robot"))
		return false;

	getAnimManager()->stopAnimations();
	setContentSize(CCSize(30, 30));
	m_animatedSprite->setPosition(ccp(15, 15));

	m_secondSprites = CCArray::create();
	m_secondSprites->retain();
	unk_0x1dc = CCArray::create();
	unk_0x1dc->retain();

	m_glowSprite = CCSprite::create();
	getAnimatedSprite()->addChild(m_glowSprite, -1);
	m_glowSprite->setVisible(false);

	CCArray* parts = getAnimatedSprite()->getSpriteContainer();
	for (unsigned int i = 0; i < parts->count(); i++) {
		CCSpritePart* part = (CCSpritePart*)parts->objectAtIndex(i);
		std::string frame = part->getActiveFrame();
		if (frame.empty())
			continue;

		int tag = -1;
		if (frame.length() > 10)
			tag = atoi(frame.substr(9, 2).c_str());
		part->setTag(tag);

		std::string secondFrame = replaceFrameSuffix(frame.c_str(), "_2_001.png");
		CCSprite* second = CCSprite::createWithSpriteFrameName(secondFrame.c_str());
		part->addChild(second, -1);
		second->setPosition(ccp(part->getContentSize().width * 0.5f, part->getContentSize().height * 0.5f));
		m_secondSprites->addObject(second);

		std::string glowFrame = replaceFrameSuffix(frame.c_str(), "_glow_001.png");
		CCSprite* glow = CCSprite::createWithSpriteFrameName(glowFrame.c_str());
		m_glowSprite->addChild(glow, -1);
		part->addFollower(glow);

		if (i == 6) {
			m_fireBoostSprite = CCSprite::createWithSpriteFrameName("fireBoost_001.png");
			m_fireBoostSprite->setAnchorPoint(ccp(0.5f, 1));
			part->addChild(m_fireBoostSprite, -2);
			m_fireBoostSprite->setPosition(ccp(part->getContentSize().width * 0.5f, part->getContentSize().height * 0.5f - 1));
			m_fireBoostSprite->setVisible(false);
		} else if (i == 4) {
			m_headSprite = part;
		}
	}

	runAnimation("idle");
	return true;
}

// 0x3fc0c0
void GJRobotSprite::setOpacity(GLubyte opacity)
{
	for (unsigned int i = 0; i < m_secondSprites->count(); i++)
		((CCSprite*)m_secondSprites->objectAtIndex(i))->setOpacity(opacity);
	getAnimatedSprite()->setOpacity(opacity);
	CCArray* glows = m_glowSprite->getChildren();
	for (unsigned int i = 0; i < glows->count(); i++)
		((CCSprite*)glows->objectAtIndex(i))->setOpacity(opacity);
}

// 0x3fcd40
void GJRobotSprite::updateColors()
{
	ccColor3B dark01 = ccc3((GLubyte)(m_color01.r * 0.7f), (GLubyte)(m_color01.g * 0.7f), (GLubyte)(m_color01.b * 0.7f));
	ccColor3B dark02 = ccc3((GLubyte)(m_color02.r * 0.7f), (GLubyte)(m_color02.g * 0.7f), (GLubyte)(m_color02.b * 0.7f));
	m_animatedSprite->setColor(m_color01);
	for (unsigned int i = 0; i < m_secondSprites->count(); i++)
		((CCSprite*)m_secondSprites->objectAtIndex(i))->setColor(m_color02);

	CCSprite* back01 = m_animatedSprite->getSpriteForKey("back01");
	CCSprite* back02 = m_animatedSprite->getSpriteForKey("back02");
	CCSprite* back03 = m_animatedSprite->getSpriteForKey("back03");
	if (!back01)
		return;
	back01->setColor(dark01);
	back02->setColor(dark01);
	back03->setColor(dark01);
	((CCSprite*)back01->getChildren()->objectAtIndex(0))->setColor(dark02);
	((CCSprite*)back02->getChildren()->objectAtIndex(0))->setColor(dark02);
	((CCSprite*)back03->getChildren()->objectAtIndex(0))->setColor(dark02);
}

// 0x3fcfb0
void GJRobotSprite::updateColor01(ccColor3B color)
{
	m_color01 = color;
	updateColors();
}

// 0x3fcf70
void GJRobotSprite::updateColor02(ccColor3B color)
{
	m_color02 = color;
	updateColors();
}

// 0x3fcc50
void GJRobotSprite::updateGlowColor(ccColor3B color, bool keepColor)
{
	if (!keepColor && !(color.r == 255 && color.g == 255 && color.b == 255))
		color = GameToolbox::transformColor(color, 0, -0.3f, 0.4f);
	CCArray* glows = m_glowSprite->getChildren();
	for (unsigned int i = 0; i < glows->count(); i++)
		((CCSprite*)glows->objectAtIndex(i))->setColor(color);
}

// 0x3fcbf0
void GJRobotSprite::showGlow()
{
	m_glowSprite->setVisible(true);
}

// 0x3fcc20
void GJRobotSprite::hideGlow()
{
	m_glowSprite->setVisible(false);
}

// 0x3fcff0
void GJRobotSprite::updateFrame(int frame)
{
	frame = frame > 6 ? 6 : frame;
	if (frame <= 0)
		frame = 1;
	CCArray* parts = getAnimatedSprite()->getSpriteContainer();
	for (unsigned int i = 0; i < parts->count(); i++) {
		CCSprite* part = (CCSprite*)parts->objectAtIndex(i);
		std::string name = CCString::createWithFormat("robot_%02d_%02d", frame, part->getTag())->getCString();
		std::string frameName = CCString::createWithFormat("%s_001.png", name.c_str())->getCString();
		std::string secondName = CCString::createWithFormat("%s_2_001.png", name.c_str())->getCString();
		std::string glowName = CCString::createWithFormat("%s_glow_001.png", name.c_str())->getCString();

		part->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(frameName.c_str()));
		CCSprite* second = (CCSprite*)m_secondSprites->objectAtIndex(i);
		if (second) {
			second->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(secondName.c_str()));
			second->setPosition(ccp(part->getContentSize().width * 0.5f, part->getContentSize().height * 0.5f));
		}
		CCSprite* glow = (CCSprite*)m_glowSprite->getChildren()->objectAtIndex(i);
		glow->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(glowName.c_str()));
	}
}
