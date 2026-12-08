#ifndef __GeometryDash__LoadingLayer__
#define __GeometryDash__LoadingLayer__

#include "cocos2d.h"
#include "TextArea.h"

/**

@brief  The scene shown while loading the game

*/
class LoadingLayer : public cocos2d::CCLayer
{
public:
    LoadingLayer();
    virtual ~LoadingLayer();
    static cocos2d::CCScene* scene(bool fromRefresh);
    static LoadingLayer* create(bool fromRefresh);
    /**
    @brief Randomly picks a loading message to be shown while the game is loading
    @returns A randomly picked loading message
    */
    const char* getLoadingString();
    bool init(bool fromRefresh);
    /**
    @brief Loads all of the game's assets.
    */
    void loadAssets();
    /**
    @brief Changes the LoadingLayer scene to the MenuLayer scene.
    */
    void loadingFinished();
    /**
    @brief Updates the width of the loading bar depending how much of the loading is complete.
    @param progress The percentage the bar will be filled to.
     */
    void updateProgress(int progress);
private:
	bool unk_0x10c; // 0x118 (1.93), only zeroed by the ctor
	bool unk_0x10d; // 0x119
    int m_loadStep; // 0x11c
    cocos2d::CCLabelBMFont* m_caption; // 0x120
    TextArea* m_textArea; // 0x124
    cocos2d::CCSprite* m_sliderBar; // 0x128
	float m_sliderGrooveXPos; // 0x12c
	float m_sliderGrooveHeight; // 0x130
	bool m_fromRefresh; // 0x134, set by init(bool): reloaded from GameManager::reloadAllStep5, not app start
};

#endif
