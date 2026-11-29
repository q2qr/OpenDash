#include "GameToolbox.h"
#include "PlatformToolbox.h"
#include "RT_COCOS/CCMenuItemToggler.h"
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
    if (!available) {
        std::string caption = "No Internet Connection.";
        FLAlertLayer::create(nullptr, "Error", caption.c_str(), "OK", nullptr)->show();
    }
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

CCMenuItemToggler* GameToolbox::createToggleButton(std::string text, SEL_MenuHandler selector, bool toggled, CCMenu* menu, CCPoint position, CCNode* target, CCNode* labelParent, float checkScale, float maxLabelScale, float maxLabelWidth, CCPoint labelOffset)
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
	label->setAnchorPoint(ccp(0.0f, 0.5f));
	label->setPosition(position + ccp(onSprite->getContentSize().width * 0.5f * checkScale + labelOffset.x, labelOffset.y));

	if (label->getContentSize().width > maxLabelWidth)
		label->setScale(maxLabelWidth / label->getContentSize().width);
	if (label->getScale() <= maxLabelScale)
		maxLabelScale = label->getScale();
	label->setScale(maxLabelScale);

	return toggler;
}

CCMenuItemToggler* GameToolbox::createToggleButton(std::string text, SEL_MenuHandler selector, bool toggled, CCMenu* menu, CCPoint position, CCNode* target, CCNode* labelParent)
{
	return createToggleButton(text, selector, toggled, menu, position, target, labelParent, 0.7f, 0.5f, 80.0f, ccp(8.0f, 0.0f));
}

CCPoint GameToolbox::getRelativeOffset(CCSprite* sprite, CCPoint offset)
{
	// the binary compares against a file-static CCPoint(0, 0)
	if (offset.equals(CCPointZero))
		return offset;

	bool flipY = sprite->isFlipY();
	bool flipX = sprite->isFlipX();
	float rotation = sprite->getRotation();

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
