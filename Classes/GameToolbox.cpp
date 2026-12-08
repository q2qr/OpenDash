#include "GameToolbox.h"
#include "PlatformToolbox.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCMenuItemToggler.h"
#include "GameObject.h"
USING_NS_CC;

bool GameToolbox::isIOS(){
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
    return true;
#else
    return false;
#endif
}

bool GameToolbox::doWeHaveInternet(){
    bool available = PlatformToolbox::isNetworkAvailable();
    if (!available)
        FLAlertLayer::create(nullptr, "Error", std::string("No Internet Connection.").c_str(), "OK", nullptr)->show();
    return available;
}

// --- decompiled from GD 1.71 (x86 libcocos2dcpp.so) ---

void GameToolbox::alignItemsHorisontally(CCArray* array, float padding, CCPoint offset){
    if (!array || array->count() == 0)
        return;

    float width = -padding;
    CCObject* obj;
    CCARRAY_FOREACH(array, obj) {
        CCNode* node = (CCNode*)obj;
        width += node->getContentSize().width * node->getScaleX() + padding;
    }

    float x = -width * 0.5f;
    CCARRAY_FOREACH(array, obj) {
        CCNode* node = (CCNode*)obj;
        CCSize size = node->getContentSize();
        node->setPosition(ccp(node->getScaleX() * size.width * 0.5f + x, 0));
        node->setPosition(node->getPosition() + offset);
        x = node->getScaleX() * size.width + padding + x;
    }
}

void GameToolbox::alignItemsVertically(CCArray* array, float padding, CCPoint offset){
    if (!array || array->count() == 0)
        return;

    float height = -padding;
    CCObject* obj;
    CCARRAY_FOREACH(array, obj) {
        CCNode* node = (CCNode*)obj;
        height += node->getContentSize().height * node->getScaleY() + padding;
    }

    float y = -height * 0.5f;
    CCARRAY_FOREACH(array, obj) {
        CCNode* node = (CCNode*)obj;
        CCSize size = node->getContentSize();
        node->setPosition(ccp(0, node->getScaleY() * size.height * 0.5f + y));
        node->setPosition(node->getPosition() + offset);
        y = node->getScaleY() * size.height + padding + y;
    }
}

CCActionInterval* GameToolbox::getDropActionWDelay(float delay, float duration, float scale, CCNode* target, SEL_CallFunc selector){
    CCFiniteTimeAction* drop = CCSpawn::create(
        CCEaseExponentialIn::create(CCFadeIn::create(duration)),
        CCEaseExponentialIn::create(CCScaleTo::create(duration, scale)),
        NULL);
    CCDelayTime* wait = CCDelayTime::create(delay);
    if (target)
        return CCSequence::create(wait, drop, CCCallFunc::create(target, selector), NULL);
    return CCSequence::create(wait, drop, NULL);
}

CCActionInterval* GameToolbox::getDropActionWEnd(float delay, float duration, float scale, CCAction* endAction, float endDelay){
    CCActionInterval* drop = getDropActionWDelay(delay, duration, scale, NULL, NULL);
    return CCSequence::create(drop, CCDelayTime::create(endDelay), endAction, NULL);
}

void GameToolbox::preVisitWithClippingRect(CCNode* node, CCRect rect, CCNode* parent){
    if (!node->isVisible())
        return;

    bool ios = isIOS();
    if (!parent)
        parent = node->getParent();

    glEnable(GL_SCISSOR_TEST);
    float contentScale = CCDirector::sharedDirector()->getContentScaleFactor();
    float scale = CCDirector::sharedDirector()->getScreenScaleFactor();

    if (ios) {
        scale *= contentScale;
        CCPoint pt = parent->convertToWorldSpace(ccp(rect.origin.x, rect.origin.y));
        glScissor(
            (int)(pt.x * CCDirector::sharedDirector()->getContentScaleFactor()),
            (int)(pt.y * CCDirector::sharedDirector()->getContentScaleFactor()),
            (int)(rect.size.width * scale),
            (int)(rect.size.height * scale));
    } else {
        scale = CCDirector::sharedDirector()->getScreenScaleFactor();
        CCPoint pt = parent->convertToWorldSpace(ccp(rect.origin.x, rect.origin.y));
        glScissor(
            (int)(pt.x * scale),
            (int)(pt.y * scale),
            (int)(rect.size.width * scale),
            (int)(rect.size.height * scale));
    }
}

void GameToolbox::postClipVisit(){
    glDisable(GL_SCISSOR_TEST);
}

void GameToolbox::openRateURL(std::string a, std::string b){
    // The Android binary only builds this string and discards it (no open-URL call follows).
    std::string url = CCString::createWithFormat("http://www.robtopgames.com/download/%s%s", a.c_str(), b.c_str())->getCString();
}

std::string GameToolbox::getResponse(extension::CCHttpResponse* response){
    if (!response || !response->isSucceed())
        return "-1";
    std::vector<char>* data = response->getResponseData();
    std::string str(data->begin(), data->end());
    if (str.empty() || str == "-1")
        return "-1";
    return str;
}

// @0x177b10
float randRange(float min, float max)
{
	return CCRANDOM_0_1() * (max - min) + min;
}

// @0x177b60
int randInt(int min, int max)
{
	int result = (int)(floorf(CCRANDOM_0_1() * (float)(max + 1 - min)) + (float)min);
	return MIN(result, max);
}

// @0x177be0
int randRangeWeighted(float min, float max)
{
	int start = (int)min;
	int total = 0;
	for (int i = start; (float)i <= max; i++)
		total += i;

	float random = CCRANDOM_0_1();
	float weight = 1.0f / (float)total;
	float sum = 0.0f;
	for (int i = start; (float)i <= max; i++)
	{
		sum += ((min + max) - (float)i) * weight;
		if (sum >= random)
			return i;
	}
	return start;
}

void GameToolbox::openAppPage()
{
	PlatformToolbox::openAppPage();
}

CCMenuItemToggler* GameToolbox::createToggleButton(std::string text, SEL_MenuHandler selector, bool toggled, CCMenu* menu, CCPoint position, CCNode* target, CCNode* labelParent, float checkScale, float maxLabelScale, float maxLabelWidth, CCPoint labelOffset, const char* unused, bool labelAbove)
{
	if (!labelParent)
		labelParent = target;

	CCSprite* onSprite = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* offSprite = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	onSprite->setScale(checkScale);
	offSprite->setScale(checkScale);

	CCMenuItemToggler* toggler = CCMenuItemToggler::create(offSprite, onSprite, target, selector);
	toggler->toggle(toggled);
	menu->addChild(toggler);
	toggler->setPosition(menu->convertToNodeSpace(position));
	toggler->setSizeMult(1.5f);

	CCLabelBMFont* label = CCLabelBMFont::create(text.c_str(), "bigFont.fnt");
	labelParent->addChild(label);
	if (labelAbove) {
		label->setAnchorPoint(ccp(0.5f, 0.0f));
		label->setPosition(position + ccp(labelOffset.x, onSprite->getContentSize().height * 0.5f * checkScale + labelOffset.y));
	}
	else {
		label->setAnchorPoint(ccp(0.0f, 0.5f));
		label->setPosition(position + ccp(onSprite->getContentSize().width * 0.5f * checkScale + labelOffset.x, labelOffset.y));
	}
	label->limitLabelWidth(maxLabelWidth, maxLabelScale, 0.0f);

	return toggler;
}

CCMenuItemToggler* GameToolbox::createToggleButton(std::string text, SEL_MenuHandler selector, bool toggled, CCMenu* menu, CCPoint position, CCNode* target, CCNode* labelParent)
{
	return createToggleButton(text, selector, toggled, menu, position, target, labelParent, 0.7f, 0.5f, 80.0f, ccp(8.0f, 0.0f), "bigFont.fnt", false);
}

CCPoint GameToolbox::getRelativeOffset(GameObject* object, CCPoint offset)
{
	// the binary compares against a file-static CCPoint(0, 0)
	if (offset.equals(CCPointZero))
		return offset;

	bool flipY = object->isFlipY();
	bool flipX = object->isFlipX();
	float rotation = object->getRotation();

	if (fabsf(rotation) == 90.0f || fabsf(rotation) == 270.0f) {
		float x = offset.x;
		offset.x = offset.y;
		offset.y = x;
	}
	if (rotation < 0.0f)
		rotation += 360.0f;

	if (flipX) {
		if (flipY) {
			if (rotation == 0.0f || rotation == 90.0f) offset.x = -offset.x;
			if (rotation == 0.0f || rotation == 270.0f) offset.y = -offset.y;
		}
		else {
			if (rotation == 0.0f || rotation == 270.0f) offset.x = -offset.x;
			if (rotation == 270.0f || rotation == 180.0f) offset.y = -offset.y;
		}
	}
	else {
		if (flipY) {
			if (rotation == 90.0f || rotation == 180.0f) offset.x = -offset.x;
			if (rotation == 0.0f || rotation == 90.0f) offset.y = -offset.y;
		}
		else {
			if (rotation == 90.0f || rotation == 180.0f) offset.y = -offset.y;
			if (rotation == 180.0f || rotation == 270.0f) offset.x = -offset.x;
		}
	}
	return offset;
}

// 1.93
void GameToolbox::addBackButton(CCLayer* layer, CCMenuItem* button)
{
	CCSprite* sprite = CCSprite::createWithSpriteFrameName("controllerBtn_B_001.png");
	layer->addChild(sprite);
	CCPoint pos = layer->convertToNodeSpace(button->getParent()->convertToWorldSpace(button->getPosition()));
	sprite->setPosition(pos + ccp(28.0f, 10.0f));
	sprite->setScale(0.7f);
}

// 1.93
void GameToolbox::addRThumbScrollButton(CCLayer* layer)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* thumb = CCSprite::createWithSpriteFrameName("controllerBtn_RThumb_001.png");
	layer->addChild(thumb);
	thumb->setPosition(ccp(CCDirector::sharedDirector()->getScreenRight() - 24.0f, winSize.height * 0.5f + 80.0f));

	CCSprite* up = CCSprite::createWithSpriteFrameName("edit_upBtn_001.png");
	layer->addChild(up);
	up->setPosition(thumb->getPosition() + ccp(0.0f, 22.0f));
	up->setScale(0.7f);

	CCSprite* down = CCSprite::createWithSpriteFrameName("edit_downBtn_001.png");
	layer->addChild(down);
	down->setPosition(thumb->getPosition() + ccp(0.0f, -22.0f));
	down->setScale(0.7f);
}

// 1.93: every key of `from` ends up in `into` holding the larger of the two int values
void GameToolbox::mergeDictsSaveLargestInt(CCDictionary* into, CCDictionary* from)
{
	CCArray* keys = from->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		const char* key = keys->stringAtIndex(i)->getCString();
		int fromValue = from->valueForKey(key)->intValue();
		int intoValue = into->valueForKey(key)->intValue();
		if (intoValue < fromValue)
			intoValue = fromValue;
		into->setObject(CCString::createWithFormat("%i", intoValue), key);
	}
}
