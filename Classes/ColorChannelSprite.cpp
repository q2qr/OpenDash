#include "ColorChannelSprite.h"
#include "ColorAction.h"
#include "GJSpecialColorSelect.h" // TODO(GJSpecialColorSelect::textForColorIdx): needed here (triggers group, wave 2)
USING_NS_CC;

// inlined into ColorChannelSprite::create @0x3dd590
ColorChannelSprite::ColorChannelSprite()
{
	m_copyLabel = nullptr;
	m_opacityLabel = nullptr;
	m_blendingLabel = nullptr;
}

// 0x3dd590
ColorChannelSprite* ColorChannelSprite::create()
{
	ColorChannelSprite* pRet = new ColorChannelSprite();
	if (pRet && pRet->init())
	{
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// 0x3dc840
bool ColorChannelSprite::init()
{
	return initWithSpriteFrameName("GJ_colorBtn_001.png");
}

// 0x3dd650 (index 0 hides the label; indices above 999 are the special channels)
void ColorChannelSprite::updateCopyLabel(int colorIdx, bool red)
{
	if (colorIdx == 0) {
		if (m_copyLabel)
			m_copyLabel->setVisible(false);
		return;
	}
	if (!m_copyLabel) {
		m_copyLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
		addChild(m_copyLabel, 1);
		m_copyLabel->setPosition(CCPoint(getContentSize().width * 0.5f, getContentSize().height * 0.5f + 3.0f));
		m_copyLabel->setScale(0.5f);
	}
	const char* text;
	if (colorIdx > 999)
		text = GJSpecialColorSelect::textForColorIdx(colorIdx);
	else
		text = CCString::createWithFormat("%i", colorIdx)->getCString();
	m_copyLabel->setString(text);
	m_copyLabel->limitLabelWidth(28.0f, 0.5f, 0.0f);
	m_copyLabel->setVisible(true);
	m_copyLabel->setColor(red ? ccRED : ccWHITE);
}

// 0x3dd870 (opacity 1 hides the label)
void ColorChannelSprite::updateOpacity(float opacity)
{
	if (opacity == 1.0f) {
		if (m_opacityLabel)
			m_opacityLabel->setVisible(false);
		return;
	}
	if (!m_opacityLabel) {
		m_opacityLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
		addChild(m_opacityLabel);
		m_opacityLabel->setPosition(CCPoint(getContentSize().width * 0.5f, getContentSize().height * 0.5f - 9.5f));
		m_opacityLabel->setScale(0.3f);
	}
	m_opacityLabel->setString(CCString::createWithFormat("%0.2f", (double)opacity)->getCString());
	m_opacityLabel->setVisible(true);
}

// 0x3dda40 (a bullet marks blending channels)
void ColorChannelSprite::updateBlending(bool blending)
{
	if (!blending) {
		if (m_blendingLabel)
			m_blendingLabel->setVisible(false);
		return;
	}
	if (!m_blendingLabel) {
		m_blendingLabel = CCLabelBMFont::create("\xe2\x80\xa2", "bigFont.fnt");
		addChild(m_blendingLabel);
		m_blendingLabel->setPosition(CCPoint(getContentSize().width * 0.5f - 10.0f, getContentSize().height * 0.5f + 12.0f));
		m_blendingLabel->setScale(0.5f);
	}
	m_blendingLabel->setVisible(blending);
}

// 0x3ddb90 (copied channels that keep their own color show grey)
void ColorChannelSprite::updateValues(ColorAction* action)
{
	if (!action) {
		setColor(ccWHITE);
		updateCopyLabel(0, false);
		updateOpacity(1.0f);
		updateBlending(false);
		return;
	}
	updateCopyLabel(action->getInheritColorIndex(), action->getIgnoreCopyColor());
	updateOpacity(action->m_fromOpacity);
	updateBlending(action->getBlend());
	ccColor3B color = action->m_fromColor;
	if (action->getInheritColorIndex() != 0 && !action->getIgnoreCopyColor())
		color = ccc3(166, 166, 166);
	setColor(color);
}
