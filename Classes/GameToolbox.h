#ifndef __GeometryDash__GameToolbox__
#define __GeometryDash__GameToolbox__

#include "cocos2d.h"
#include "cocos-ext.h"

class CCMenuItemToggler;

class GameToolbox: public cocos2d::CCLayer {
public:
    
    static bool isIOS();
    static bool doWeHaveInternet();
    static void alignItemsHorisontally(cocos2d::CCArray* array, float padding, cocos2d::CCPoint offset);
    static void alignItemsVertically(cocos2d::CCArray* array, float padding, cocos2d::CCPoint offset);
    static cocos2d::CCActionInterval* getDropActionWDelay(float delay, float duration, float scale, cocos2d::CCNode* target, cocos2d::SEL_CallFunc selector);
    static cocos2d::CCActionInterval* getDropActionWEnd(float delay, float duration, float scale, cocos2d::CCAction* endAction, float endDelay);
    static void preVisitWithClippingRect(cocos2d::CCNode* node, cocos2d::CCRect rect, cocos2d::CCNode* parent);
    static void postClipVisit();
    static void openRateURL(std::string a, std::string b);
    static std::string getResponse(cocos2d::extension::CCHttpResponse* response);
    static void openAppPage();
    static CCMenuItemToggler* createToggleButton(std::string text, cocos2d::SEL_MenuHandler selector, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint position, cocos2d::CCNode* target, cocos2d::CCNode* labelParent, float checkScale, float maxLabelScale, float maxLabelWidth, cocos2d::CCPoint labelOffset);
    static CCMenuItemToggler* createToggleButton(std::string text, cocos2d::SEL_MenuHandler selector, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint position, cocos2d::CCNode* target, cocos2d::CCNode* labelParent);
    static cocos2d::CCPoint getRelativeOffset(cocos2d::CCSprite* sprite, cocos2d::CCPoint offset);
};

// Global helpers @0x177b10-0x177be0. TODO: their original source file is unknown (they sit between
// LoadingCircle and normalize/getDistance in the binary); kept here as the closest toolbox file.
float randRange(float min, float max);
int randInt(int min, int max);
// the binary returns the result in eax, i.e. an int (the mangled name doesn't encode the return type)
int randRangeWeighted(float min, float max);

#endif
