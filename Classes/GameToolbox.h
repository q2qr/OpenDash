#ifndef __GeometryDash__GameToolbox__
#define __GeometryDash__GameToolbox__

#include "cocos2d.h"
#include "cocos-ext.h"

class CCMenuItemToggler;
class GameObject;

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
    // 1.93: two new trailing params; the const char* is never read by the 1.93 body (TODO: its meaning is unknown)
    // 2.011: trailing int = tag for the label (set when non-zero)
    static CCMenuItemToggler* createToggleButton(std::string text, cocos2d::SEL_MenuHandler selector, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint position, cocos2d::CCNode* target, cocos2d::CCNode* labelParent, float checkScale, float maxLabelScale, float maxLabelWidth, cocos2d::CCPoint labelOffset, const char* unused, bool labelAbove, int labelTag);
    static CCMenuItemToggler* createToggleButton(std::string text, cocos2d::SEL_MenuHandler selector, bool toggled, cocos2d::CCMenu* menu, cocos2d::CCPoint position, cocos2d::CCNode* target, cocos2d::CCNode* labelParent);
    static cocos2d::CCPoint getRelativeOffset(GameObject* object, cocos2d::CCPoint offset);
    // 1.93
    static void addBackButton(cocos2d::CCLayer* layer, cocos2d::CCMenuItem* button);
    static void addRThumbScrollButton(cocos2d::CCLayer* layer);
    static void mergeDictsSaveLargestInt(cocos2d::CCDictionary* into, cocos2d::CCDictionary* from);
    // 2.011
    static cocos2d::ccHSVValue hsvFromString(std::string str, const char* sep);
    static std::string stringFromHSV(cocos2d::ccHSVValue hsv, const char* sep);
    static cocos2d::ccColor3B transformColor(const cocos2d::ccColor3B& color, cocos2d::ccHSVValue hsv);
    static cocos2d::ccColor3B transformColor(const cocos2d::ccColor3B& color, float h, float s, float v);
    static cocos2d::ccColor3B multipliedColorValue(cocos2d::ccColor3B from, cocos2d::ccColor3B to, float t);
    // 2.011: moved here from ObjectToolbox
    static cocos2d::CCDictionary* stringSetupToDict(std::string str, const char* sep);
    static std::map<std::string, std::string> stringSetupToMap(std::string str, const char* sep);
};

// Global helpers @0x177b10-0x177be0. TODO: their original source file is unknown (they sit between
// LoadingCircle and normalize/getDistance in the binary); kept here as the closest toolbox file.
float randRange(float min, float max);
int randInt(int min, int max);
// the binary returns the result in eax, i.e. an int (the mangled name doesn't encode the return type)
int randRangeWeighted(float min, float max);

#endif
