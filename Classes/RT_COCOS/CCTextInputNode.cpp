#include "CCTextInputNode.h"
#include "../PlatformToolbox.h"
#include <algorithm>
#include <ctype.h>
#include <string.h>
USING_NS_CC;

void TextInputDelegate::textChanged(CCTextInputNode* input) {}
void TextInputDelegate::textInputOpened(CCTextInputNode* input) {}
void TextInputDelegate::textInputClosed(CCTextInputNode* input) {}
void TextInputDelegate::textInputShouldOffset(CCTextInputNode* input, float offset) {}
void TextInputDelegate::textInputReturn(CCTextInputNode* input) {}
bool TextInputDelegate::allowTextInput(CCTextInputNode* input) { return true; }

// The following four helpers are unnamed file-local (static) functions in the 1.71 binary (no symbols);
// the names here are descriptive only.

// @0x183c60: node's position/contentSize as a rect, origin shifted by anchor * size.
static CCRect getNodeRect(CCNode* node, CCPoint anchor)
{
	CCRect rect;
	rect.origin = node->getPosition();
	rect.size = node->getContentSize();
	rect.origin.x -= rect.size.width * anchor.x;
	rect.origin.y -= rect.size.height * anchor.y;
	return rect;
}

// @0x183fd0: profanity word list (rebuilt on every call).
static CCArray* getProfanityWords()
{
	return CCArray::create(
		CCString::create("ahole"), CCString::create("ass-hole"), CCString::create("ass_hole"), CCString::create("ashole"), CCString::create("asholes"), CCString::create("assface"),
		CCString::create("asshole"), CCString::create("assholez"), CCString::create("asshole"), CCString::create("assholes"), CCString::create("assholz"), CCString::create("asswipe"),
		CCString::create("azzhole"), CCString::create("biatch"), CCString::create("bitch"), CCString::create("bitches"), CCString::create("blowjob"), CCString::create("boffing"),
		CCString::create("butthole"), CCString::create("buttwipe"), CCString::create("dildo"), CCString::create("cocks"), CCString::create("cockhead"), CCString::create("cock-head"),
		CCString::create("cocks"), CCString::create("cocksucker"), CCString::create("cock-sucker"), CCString::create("cunt"), CCString::create("cunts"), CCString::create("cuntz"),
		CCString::create("dildos"), CCString::create("dildo"), CCString::create("dildos"), CCString::create("enema"), CCString::create("fucker"), CCString::create("fagit"),
		CCString::create("faget"), CCString::create("faggit"), CCString::create("faggot"), CCString::create("fuckin"), CCString::create("fucking"), CCString::create("fucks"),
		CCString::create("fukah"), CCString::create("fuken"), CCString::create("fuker"), CCString::create("fukin"), CCString::create("fukkah"), CCString::create("fukken"),
		CCString::create("fukker"), CCString::create("fukkin"), CCString::create("jerk-off"), CCString::create("jerk-off"), CCString::create("dildo"), CCString::create("lipshits"),
		CCString::create("lipshitz"), CCString::create("masochist"), CCString::create("masokist"), CCString::create("massterbait"), CCString::create("masstrbait"), CCString::create("masstrbate"),
		CCString::create("masterbaiter"), CCString::create("masterbate"), CCString::create("masterbates"), CCString::create("mothafucker"), CCString::create("mothafuker"), CCString::create("mothafukkah"),
		CCString::create("mothafukker"), CCString::create("motherfucker"), CCString::create("motherfukah"), CCString::create("motherfuker"), CCString::create("motherfukkah"), CCString::create("motherfukker"),
		CCString::create("mother-fucker"), CCString::create("muthafucker"), CCString::create("muthafukah"), CCString::create("muthafuker"), CCString::create("muthafukkah"), CCString::create("muthafukker"),
		CCString::create("nastt"), CCString::create("nigger"), CCString::create("nigur"), CCString::create("niiger"), CCString::create("niigr"), CCString::create("orgasim"),
		CCString::create("orgasm"), CCString::create("orgasum"), CCString::create("oriface"), CCString::create("orifice"), CCString::create("orifiss"), CCString::create("peenus"),
		CCString::create("peinus"), CCString::create("penis"), CCString::create("penas"), CCString::create("penis"), CCString::create("phuker"), CCString::create("phukker"),
		CCString::create("poonani"), CCString::create("pussee"), CCString::create("pussee"), CCString::create("dildo"), CCString::create("puuke"), CCString::create("puuker"),
		CCString::create("queer"), CCString::create("qweers"), CCString::create("qweerz"), CCString::create("qweir"), CCString::create("recktum"), CCString::create("rectum"),
		CCString::create("retard"), CCString::create("sadist"), CCString::create("scank"), CCString::create("schlong"), CCString::create("screwing"), CCString::create("skankee"),
		CCString::create("skankey"), CCString::create("skanks"), CCString::create("skanky"), CCString::create("sluts"), CCString::create("slutty"), CCString::create("slutz"),
		CCString::create("vaijina"), CCString::create("vagina"), CCString::create("vagiina"), CCString::create("vagina"), CCString::create("vajina"), CCString::create("vullva"),
		CCString::create("vulva"), CCString::create("whore"), CCString::create("arschloch"), CCString::create("boiolas"), CCString::create("buceta"), CCString::create("chink"),
		CCString::create("clits"), CCString::create("cock"), CCString::create("cunt"), CCString::create("dildo"), CCString::create("dirsa"), CCString::create("ejakulate"),
		CCString::create("fcuk"), CCString::create("fuxor"), CCString::create("hoer"), CCString::create("hore"), CCString::create("jism"), CCString::create("kawk"),
		CCString::create("lesbian"), CCString::create("masturbate"), CCString::create("nigga"), CCString::create("nigger"), CCString::create("nutsack"), CCString::create("phuck"),
		CCString::create("pimpis"), CCString::create("pusse"), CCString::create("pussy"), CCString::create("scrotum"), CCString::create("shemale"), CCString::create("testical"),
		CCString::create("testicle"), CCString::create("jackoff"), CCString::create("whoar"), CCString::create("dyke"), CCString::create("fuck"), CCString::create("amcik"),
		CCString::create("andskota"), CCString::create("arse"), CCString::create("assrammer"), CCString::create("ayir"), CCString::create("bollock"), CCString::create("breasts"),
		CCString::create("butt-pirate"), CCString::create("cabron"), CCString::create("cazzo"), CCString::create("chraa"), CCString::create("cunt"), CCString::create("dick"),
		CCString::create("dike"), CCString::create("dupa"), CCString::create("dziwka"), CCString::create("ejackulate"), CCString::create("ekrem"), CCString::create("ekto"),
		CCString::create("enculer"), CCString::create("fanculo"), CCString::create("fanny"), CCString::create("feces"), CCString::create("felcher"), CCString::create("ficken"),
		CCString::create("flikker"), CCString::create("foreskin"), CCString::create("fotze"), CCString::create("futkretzn"), CCString::create("honkey"), CCString::create("huevon"),
		CCString::create("injun"), CCString::create("kanker"), CCString::create("klootzak"), CCString::create("kraut"), CCString::create("knulle"), CCString::create("kuksuger"),
		CCString::create("kurac"), CCString::create("kurwa"), CCString::create("kyrpa"), CCString::create("lesbo"), CCString::create("mamhoon"), CCString::create("masturbat"),
		CCString::create("mibun"), CCString::create("monkleigh"), CCString::create("mouliewop"), CCString::create("muie"), CCString::create("mulkku"), CCString::create("muschi"),
		CCString::create("nazis"), CCString::create("nepesaurio"), CCString::create("nigger"), CCString::create("orospu"), CCString::create("paska"), CCString::create("perse"),
		CCString::create("picka"), CCString::create("pierdol"), CCString::create("pillu"), CCString::create("pimmel"), CCString::create("pizda"), CCString::create("poontsee"),
		CCString::create("porn"), CCString::create("preteen"), CCString::create("puta"), CCString::create("qahbeh"), CCString::create("queef"), CCString::create("rapist"),
		CCString::create("raper"), CCString::create("rautenberg"), CCString::create("schaffer"), CCString::create("scheiss"), CCString::create("schlampe"), CCString::create("schmuck"),
		CCString::create("sharmuta"), CCString::create("sharmute"), CCString::create("shipal"), CCString::create("skribz"), CCString::create("skurwysyn"), CCString::create("sphencter"),
		CCString::create("spierdalaj"), CCString::create("splooge"), CCString::create("testicle"), CCString::create("wetback"), CCString::create("wichser"), CCString::create("zabourah"),
		NULL);
}

// @0x18fa20: leet-speak pairs (find, replace), rebuilt on every call.
static CCArray* getLeetReplacements()
{
	return CCArray::create(
		CCString::create("13"), CCString::create("b"), CCString::create("i3"), CCString::create("b"), CCString::create("l3"), CCString::create("b"),
		CCString::create("0"), CCString::create("o"), CCString::create("1"), CCString::create("i"), CCString::create("2"), CCString::create("r"),
		CCString::create("3"), CCString::create("e"), CCString::create("4"), CCString::create("a"), CCString::create("5"), CCString::create("s"),
		CCString::create("7"), CCString::create("t"), CCString::create("8"), CCString::create("b"), CCString::create("9"), CCString::create("g"),
		NULL);
}

// @0x190a40: replace every occurrence of `find` in `str` with `rep`.
static const char* replaceAll(const char* str, const char* find, const char* rep)
{
	std::string s = str;
	std::string f = find;
	std::string r = rep;
	size_t pos = 0;
	while ((pos = s.find(f, pos)) != std::string::npos)
	{
		s.replace(pos, f.size(), r);
		pos += r.size();
	}
	return CCString::create(s.c_str())->getCString();
}

CCTextInputNode::CCTextInputNode()
{
	m_keyboardOffset = 0;
	m_selected = false;
	m_keyboardPresent = false;
	m_maxLabelWidth = 0;
	m_maxLabelScale = 0;
	m_placeholderScale = 0;
	m_textField = NULL;
	m_delegate = NULL;
	m_charLimit = 0;
	m_label = NULL;
	m_blinkLabel = NULL;
	m_profanityFilter = false;
	m_isPassword = false;
	m_forceOffset = false;
	m_clearAtZero = false;
}

CCTextInputNode::~CCTextInputNode()
{
	if (m_selected)
		onClickTrackNode(false);
}

CCTextInputNode* CCTextInputNode::create(float width, float height, const char* placeholder, const char* textFont, int fontSize, const char* labelFont)
{
	CCTextInputNode* pRet = new CCTextInputNode();
	if (pRet && pRet->init(width, height, placeholder, textFont, fontSize, labelFont))
	{
		pRet->autorelease();
		return pRet;
	}
	else
	{
		CC_SAFE_DELETE(pRet);
		return NULL;
	}
}

bool CCTextInputNode::init(float width, float height, const char* placeholder, const char* textFont, int fontSize, const char* labelFont)
{
	if (!CCLayer::init())
		return false;

	setTouchEnabled(true);
	m_profanityFilter = false;
	m_caption = placeholder;

	m_textField = CCTextFieldTTF::textFieldWithPlaceHolder(placeholder, textFont, (float)fontSize);
	addChild(m_textField);
	m_textField->setDelegate(this);

	setContentSize(CCSize(width, height));

	m_maxLabelWidth = width;
	m_maxLabelScale = 1.0f;
	m_placeholderScale = 0;
	m_placeholderColor = ccWHITE;
	m_textColor = ccWHITE;
	m_allowedChars = " abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

	if (labelFont)
	{
		m_label = CCLabelBMFont::create(placeholder, labelFont);
		addChild(m_label);
		m_textField->setVisible(false);
	}

	return true;
}

void CCTextInputNode::setAllowedChars(std::string chars)
{
	m_allowedChars = chars;
}

std::string CCTextInputNode::getString()
{
	return m_textField->getString();
}

void CCTextInputNode::refreshLabel()
{
	bool isEmpty = std::string(m_textField->getString()) == std::string("");

	if (isEmpty && m_placeholderScale > 0)
		m_label->setScale(m_placeholderScale);
	else
		m_label->setScale(MIN(m_maxLabelScale, m_maxLabelWidth / m_label->getContentSize().width));

	m_label->setColor(isEmpty ? m_placeholderColor : m_textColor);
}

void CCTextInputNode::setLabelNormalColor(ccColor3B color)
{
	m_textColor = color;
	refreshLabel();
}

void CCTextInputNode::setLabelPlaceholderColor(ccColor3B color)
{
	m_placeholderColor = color;
	refreshLabel();
}

void CCTextInputNode::setLabelPlaceholderScale(float scale)
{
	m_placeholderScale = scale;
	refreshLabel();
}

void CCTextInputNode::setMaxLabelWidth(float width)
{
	m_maxLabelWidth = width;
	refreshLabel();
}

void CCTextInputNode::setMaxLabelScale(float scale)
{
	m_maxLabelScale = scale;
	refreshLabel();
}

void CCTextInputNode::updateLabel(std::string str)
{
	if (!m_label)
		return;

	if (std::string("") == str)
	{
		str = m_caption.c_str();
	}
	else if (m_isPassword)
	{
		std::string hidden = "";
		for (unsigned int i = 0; i < str.size(); i++)
			hidden.append("\xE2\x80\xA2", 3); // U+2022 bullet
		str = hidden;
	}

	m_label->setString(str.c_str());
	refreshLabel();
	updateBlinkLabel();
}

void CCTextInputNode::updateBlinkLabel()
{
	if (!m_blinkLabel)
		return;

	float width = m_label->getContentSize().width;
	width = (1.0f - m_label->getAnchorPoint().x) * width;
	m_blinkLabel->setPosition(m_label->getPosition() + CCPoint(m_label->getScale() * width + 2.0f, -1.0f));
	m_blinkLabel->setScale(m_label->getScale() * 0.8f);
}

void CCTextInputNode::forceOffset()
{
	m_forceOffset = true;
}

void CCTextInputNode::textChanged()
{
	updateLabel(m_textField->getString());
	if (m_delegate)
		m_delegate->textChanged(this);
}

void CCTextInputNode::setString(std::string str)
{
	m_textField->setString(str.c_str());
	updateLabel(str);
	if (m_delegate)
		m_delegate->textChanged(this);
}

void CCTextInputNode::visit()
{
	CCSize size = getContentSize();
	// built and never used in the 1.71 binary
	CCRect rect(-size.width * 0.5f, -size.height * 0.5f, size.width, size.height);
	CCLayer::visit();
}

void CCTextInputNode::registerWithTouchDispatcher()
{
	int prio = -500;
	if (CCDirector::sharedDirector()->getTouchDispatcher()->getForcePrio())
		prio = CCDirector::sharedDirector()->getTouchDispatcher()->getTargetPrio() - 1;
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, prio, false);
}

bool CCTextInputNode::ccTouchBegan(CCTouch* touch, CCEvent* event)
{
	CCPoint location = touch->getLocationInView();
	location = CCDirector::sharedDirector()->convertToGL(location);
	location = convertToWorldSpace(location);
	location = convertToNodeSpace(location);

	CCRect rect = getNodeRect(this, m_textField->getAnchorPoint());
	CCPoint parentPos = getParent() ? getParent()->getPosition() : CCPoint(0.0f, 0.0f);
	rect.origin = rect.origin + parentPos;
	if (rect.containsPoint(location))
	{
		if (!m_delegate || m_delegate->allowTextInput(this))
		{
			onClickTrackNode(true);
			return true;
		}
	}
	return false;
}

void CCTextInputNode::ccTouchMoved(CCTouch* touch, CCEvent* event) {}
void CCTextInputNode::ccTouchEnded(CCTouch* touch, CCEvent* event) {}
void CCTextInputNode::ccTouchCancelled(CCTouch* touch, CCEvent* event) {}

void CCTextInputNode::onClickTrackNode(bool selected)
{
	if (selected)
		m_textField->attachWithIME();
	else
		m_textField->detachWithIME();
}

void CCTextInputNode::keyboardWillShow(CCIMEKeyboardNotificationInfo& info)
{
	if (m_forceOffset || !m_textField || !m_selected)
		return;

	CCRect rect = getNodeRect(this, m_textField->getAnchorPoint());
	rect.origin.y -= 4.0f;
	if (!rect.intersectsRect(info.end))
		return;

	m_keyboardPresent = true;
	if (m_delegate)
		m_delegate->textInputShouldOffset(this, info.end.getMaxY() - rect.getMinY());
}

void CCTextInputNode::keyboardWillHide(CCIMEKeyboardNotificationInfo& info)
{
	if (m_forceOffset)
	{
		if (!m_selected || !m_textField)
			return;
		if (m_delegate)
			m_delegate->textInputReturn(this);
		m_selected = false;
		return;
	}

	if (!m_textField || !m_keyboardPresent)
		return;

	m_keyboardPresent = false;
	if (m_delegate)
		m_delegate->textInputReturn(this);
}

bool CCTextInputNode::onTextFieldInsertText(CCTextFieldTTF* sender, const char* text, int nLen)
{
	if (text && strlen(text) > 1)
	{
		std::string input = text;
		std::string filtered = "";
		std::string allowed = m_allowedChars;
		for (unsigned int i = 0; i < input.size(); i++)
		{
			char c = input[i];
			if (allowed.find(c) != std::string::npos)
				filtered += c;
		}

		if (filtered.size() != 0)
		{
			if (filtered.size() >= (unsigned int)m_charLimit)
				filtered = filtered.substr(0, m_charLimit - 1);

			setString(filtered.c_str());
			onClickTrackNode(false);
			return true;
		}
	}

	if (*text == '\n')
		return false;

	std::string allowed = m_allowedChars;
	if (allowed.find(text) == std::string::npos)
		return true;

	return sender->getCharCount() >= m_charLimit && m_charLimit > 0;
}

bool CCTextInputNode::onTextFieldAttachWithIME(CCTextFieldTTF* sender)
{
	if (m_blinkLabel)
		m_blinkLabel->setVisible(true);
	m_selected = true;
	PlatformToolbox::setKeyboardState(true);

	if (m_clearAtZero && strtod(m_textField->getString(), nullptr) <= 0.0)
		setString("");

	if (m_label)
	{
		if (std::string("") == std::string(m_textField->getString()))
			m_label->setString(" ");
		updateBlinkLabel();
	}

	if (m_delegate)
		m_delegate->textInputOpened(this);

	if (m_forceOffset)
	{
		CCSize winSize = CCDirector::sharedDirector()->getWinSize();
		CCRect rect = getNodeRect(this, m_textField->getAnchorPoint());
		rect.origin.y -= 4.0f;
		float minY = rect.getMinY();
		if (m_delegate)
			m_delegate->textInputShouldOffset(this, winSize.height * 0.5f - minY);
	}
	return false;
}

bool CCTextInputNode::onTextFieldDetachWithIME(CCTextFieldTTF* sender)
{
	if (m_blinkLabel)
		m_blinkLabel->setVisible(false);

	if (m_profanityFilter)
	{
		std::string text = sender->getString();
		std::transform(text.begin(), text.end(), text.begin(), ::tolower);
		// Win32 port: in the binary the lowered temporary is destroyed before `lower` is copied from its c_str()
		// (looks like an inlined helper returning a dangling c_str()); the intended copy is kept here.
		std::string lower = text.c_str();

		CCArray* leet = getLeetReplacements();
		CCArray* words = getProfanityWords();

		for (unsigned int i = 0; i < getLeetReplacements()->count(); i += 2)
		{
			const char* find = ((CCString*)leet->objectAtIndex(i))->getCString();
			if (lower.find(find) != std::string::npos)
				lower = replaceAll(lower.c_str(), find, ((CCString*)leet->objectAtIndex(i + 1))->getCString());
		}

		bool found = false;
		for (unsigned int i = 0; i < words->count(); i++)
		{
			const char* word = ((CCString*)words->objectAtIndex(i))->getCString();
			if (lower.find(word) != std::string::npos)
			{
				lower = replaceAll(lower.c_str(), word, "-");
				found = true;
			}
		}

		std::string result = found ? lower : "";
		if (std::string(result) != std::string(""))
			setString(result.c_str());
	}

	updateLabel(m_textField->getString());
	m_selected = false;
	PlatformToolbox::setKeyboardState(false);
	if (m_delegate)
		m_delegate->textInputClosed(this);
	return false;
}
