#include "GameToolbox.h"
#include "PlatformToolbox.h"
#include "FLAlertLayer.h"
#include "RT_COCOS/CCMenuItemToggler.h"
#include "GameObject.h"
#include "GameLevelManager.h"
#include "GUI/CCControlExtension/CCControlUtils.h"
#include <sstream>
USING_NS_CC_EXT;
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

// 2.011 @0x1eb320
CCMenuItemToggler* GameToolbox::createToggleButton(std::string text, SEL_MenuHandler selector, bool toggled, CCMenu* menu, CCPoint position, CCNode* target, CCNode* labelParent, float checkScale, float maxLabelScale, float maxLabelWidth, CCPoint labelOffset, const char* unused, bool labelAbove, int labelTag)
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
	if (labelTag != 0)
		label->setTag(labelTag);
	// 2.011: the label is placed in labelParent's space
	position = labelParent->convertToNodeSpace(position);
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
	return createToggleButton(text, selector, toggled, menu, position, target, labelParent, 0.7f, 0.5f, 80.0f, ccp(8.0f, 0.0f), "bigFont.fnt", false, 0);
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

// 2.011 @0x1ec480 (the split is a local copy of splitToCCArray)
ccHSVValue GameToolbox::hsvFromString(std::string str, const char* sep)
{
	if (str.length() == 0)
		return ccHSVValueDefault;

	CCArray* arr = splitToCCArray(str, sep);
	if (arr->count() <= 4)
		return ccHSVValueDefault;

	ccHSVValue hsv;
	hsv.h = arr->stringAtIndex(0)->floatValue();
	hsv.s = arr->stringAtIndex(1)->floatValue();
	hsv.v = arr->stringAtIndex(2)->floatValue();
	hsv.absoluteSaturation = arr->stringAtIndex(3)->boolValue();
	hsv.absoluteBrightness = arr->stringAtIndex(4)->boolValue();
	return hsv;
}

// 2.011 @0x1ed6b0: the binary formats with fmt::MemoryWriter; the bools are written as 0/1
std::string GameToolbox::stringFromHSV(ccHSVValue hsv, const char* sep)
{
	std::stringstream stream;
	stream << hsv.h << sep << hsv.s << sep << hsv.v << sep << (int)hsv.absoluteSaturation << sep << (int)hsv.absoluteBrightness;
	return stream.str();
}

// 2.011 @0x1ebfe0
ccColor3B GameToolbox::transformColor(const ccColor3B& color, ccHSVValue hsv)
{
	if (hsv.h == ccHSVValueDefault.h && hsv.s == ccHSVValueDefault.s && hsv.v == ccHSVValueDefault.v
		&& hsv.absoluteSaturation == ccHSVValueDefault.absoluteSaturation && hsv.absoluteBrightness == ccHSVValueDefault.absoluteBrightness)
		return color;

	RGBA rgba;
	rgba.r = color.r / 255.0f;
	rgba.g = color.g / 255.0f;
	rgba.b = color.b / 255.0f;
	rgba.a = 1.0;
	HSV current = CCControlUtils::HSVfromRGB(rgba);

	double h = current.h;
	if (hsv.h != 0.0f)
	{
		h = hsv.h + current.h;
		if (h < 0.0)
			h += 360.0;
		else if (h > 360.0)
			h = (int)h % 360;
	}

	double s = hsv.absoluteSaturation ? hsv.s + current.s : hsv.s * current.s;
	s = s < 1.0 ? MAX(s, 0.0001) : 1.0;
	double v = hsv.absoluteBrightness ? hsv.v + current.v : hsv.v * current.v;
	v = v < 1.0 ? MAX(v, 0.0001) : 1.0;

	HSV result;
	result.h = h;
	result.s = s;
	result.v = v;
	RGBA rgb = CCControlUtils::RGBfromHSV(result);
	return ccc3((GLubyte)(int)(rgb.r * 255.0), (GLubyte)(int)(rgb.g * 255.0), (GLubyte)(int)(rgb.b * 255.0));
}

// 2.011 @0x1ec330
ccColor3B GameToolbox::transformColor(const ccColor3B& color, float h, float s, float v)
{
	ccHSVValue hsv;
	hsv.h = h;
	hsv.s = s;
	hsv.v = v;
	hsv.absoluteSaturation = true;
	hsv.absoluteBrightness = true;
	return transformColor(color, hsv);
}

// 2.011 @0x1ec3b0
ccColor3B GameToolbox::multipliedColorValue(ccColor3B from, ccColor3B to, float t)
{
	t = t < 1.0f ? MAX(t, 0.0f) : 1.0f;
	return ccc3((GLubyte)(int)(from.r + (to.r - from.r) * t), (GLubyte)(int)(from.g + (to.g - from.g) * t), (GLubyte)(int)(from.b + (to.b - from.b) * t));
}

// 2.011 @0x1ec610 (moved from ObjectToolbox; the split is a local copy of splitToCCArray)
CCDictionary* GameToolbox::stringSetupToDict(std::string str, const char* sep)
{
	CCDictionary* dict = CCDictionary::create();
	CCArray* arr = splitToCCArray(str, sep);

	for (unsigned int i = 0; i < arr->count(); i += 2)
	{
		if (arr->count() < i + 2) return NULL;
		const char* key = static_cast<CCString*>(arr->objectAtIndex(i))->getCString();
		dict->setObject(arr->objectAtIndex(i + 1), std::string(key));
	}

	return dict;
}

// 2.011 @0x1ece80 (moved from ObjectToolbox; the find is inlined as strlen/memcmp)
std::map<std::string, std::string> GameToolbox::stringSetupToMap(std::string str, const char* sep)
{
	std::map<std::string, std::string> map;
	std::string key;
	bool isKey = true;
	size_t length = str.size();
	size_t start = 0;
	size_t pos = str.find(sep, 0);
	while (true) {
		std::string part = str.substr(start, pos - start);
		if (part.size() != 0 || length != start) {
			if (isKey) key = part;
			else map[key] = part;
			isKey = !isKey;
		}
		if (pos == std::string::npos)
			break;
		start = pos + 1;
		pos = str.find(sep, start);
	}
	return map;
}
