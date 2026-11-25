#include "GameToolbox.h"
#include "PlatformToolbox.h"
#include "FLAlertLayer.h"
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
    std::string url = CCString::createWithFormat("http://www.robtopgames.com/download/%s%s", a.c_str(), b.c_str())->getCString();
    CCApplication::sharedApplication()->openURL(url.c_str());
}

std::string GameToolbox::getResponse(extension::CCHttpResponse* response){
    if (!response)
        return "-1";
    char const* tag = response->getHttpRequest()->getTag();
    if (tag[0] != 0)
        CCLog("%s completed", tag);
    int statusCode = response->getResponseCode();
    char statusString[64] = {0};
    sprintf(statusString, "HTTP Status Code: %d, tag = %s", statusCode, tag);
    CCLog("response code: %d", statusCode);
    if (!response->isSucceed()) {
        CCLog("response failed");
        CCLog("error buffer: %s", response->getErrorBuffer());
        return "-1";
    }
    std::vector<char>* data = response->getResponseData();
    std::string str(data->begin(), data->end());
    if (str.empty() || str == "-1") {
        CCLog("%s", str.c_str());
        return "-1";
    }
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
