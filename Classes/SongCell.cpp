#include "SongCell.h"
#include "SongObject.h"
#include "LevelTools.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;

SongCell::SongCell(const char* identifier, float width, float height) : CCTableViewCell(identifier, width, height)
{
	init();
}

bool SongCell::init()
{
	m_songObject = NULL;
	return true;
}

void SongCell::draw()
{
	CCSize size = CCSize(m_width, m_height);
	ccDrawColor4B(0, 0, 0, 75);
	glLineWidth(2.0f);
	ccDrawLine(CCPoint(1.0f, size.height), CCPoint(size.width - 1.0f, size.height));
	ccDrawLine(CCPoint(1.0f, 0.0f), CCPoint(size.width - 1.0f, 0.0f));
}

void SongCell::loadFromObject(SongObject* song)
{
	m_mainLayer->removeAllChildrenWithCleanup(true);
	m_songObject = song;

	// TODO(LevelTools::artistForAudio): needed here; the binary does
	// int artist = LevelTools::artistForAudio(song->getAudioTrack());

	CCLabelBMFont* title = CCLabelBMFont::create(LevelTools::getAudioTitle(song->getAudioTrack()), "bigFont.fnt");
	m_mainLayer->addChild(title);
	title->setAnchorPoint(CCPoint(0.0f, 0.5f));
	title->setScale(1.0f);
	title->setPosition(CCPoint(10.0f, m_height * 0.5f + 10.0f));
	if (title->getContentSize().width > 240.0f)
		title->setScale(240.0f / title->getContentSize().width);
	title->setScale(title->getScale() > 0.7f ? 0.7f : title->getScale());

	ButtonSprite* viewSprite = ButtonSprite::create("View", 50, 0, 0.6f, false, "bigFont.fnt", "GJ_button_01.png", 30.0f);
	CCMenuItemSpriteExtra* viewBtn = CCMenuItemSpriteExtra::create(viewSprite, NULL, this, menu_selector(SongCell::onClick));
	viewBtn->setSizeMult(1.5f);
	CCMenu* menu = CCMenu::create(viewBtn, NULL);
	m_mainLayer->addChild(menu);
	menu->setPosition(CCPoint(m_width - viewSprite->getContentSize().width * 0.5f - 9.0f, m_height * 0.5f));

	// TODO(LevelTools::artistForAudio): the artist label below needs `artist` from above
	/*
	CCLabelBMFont* artistLabel = CCLabelBMFont::create(CCString::createWithFormat("By %s", LevelTools::nameForArtist(artist))->getCString(), "goldFont.fnt");
	m_mainLayer->addChild(artistLabel);
	artistLabel->setAnchorPoint(CCPoint(0.0f, 0.5f));
	artistLabel->setScale(1.0f);
	artistLabel->setPosition(title->getPosition() + CCPoint(2.0f, -21.0f));
	if (artistLabel->getContentSize().width > 140.0f)
		artistLabel->setScale(140.0f / artistLabel->getContentSize().width);
	artistLabel->setScale(artistLabel->getScale() > 0.7f ? 0.7f : artistLabel->getScale());
	*/
}

void SongCell::onClick(CCObject* sender)
{
	// TODO(SongInfoLayer::create): needed here; SongInfoLayer.h is empty. The binary does
	// SongInfoLayer::create(m_songObject)->show();
}

void SongCell::updateBGColor(int index)
{
	if (index & 1)
		m_backgroundLayer->setColor(ccc3(194, 114, 62));
	else
		m_backgroundLayer->setColor(ccc3(161, 88, 44));
	m_backgroundLayer->setOpacity(255);
}
