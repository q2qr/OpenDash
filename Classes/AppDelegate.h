#ifndef  _APP_DELEGATE_H_
#define  _APP_DELEGATE_H_

#include "cocos2d.h"

/**
@brief    The cocos2d Application.

*/
// 1.71 typeinfo: private cocos2d::CCApplication (offset 0), public cocos2d::CCSceneDelegate (offset 4).
// CCApplication is kept public because proj.win32/main.cpp static_casts CCApplication* to AppDelegate*.
class  AppDelegate : public cocos2d::CCApplication, public cocos2d::CCSceneDelegate
{
public:
    AppDelegate();
    virtual ~AppDelegate();

    /**
    @brief    Implement CCDirector and CCScene init code here.
    @return true    Initialize success, app continue.
    @return false   Initialize failed, app terminate.
    */
    virtual bool applicationDidFinishLaunching();

    /**
    @brief  The function be called when the application enter background
    @param  the pointer of the application
    */
    virtual void applicationDidEnterBackground();

    /**
    @brief  The function be called when the application enter foreground
    @param  the pointer of the application
    */
    virtual void applicationWillEnterForeground();
    
	virtual void applicationWillBecomeActive();
	virtual void applicationWillResignActive();
	virtual void trySaveGame();
	virtual void willSwitchToScene(cocos2d::CCScene* scene);

    void setupGLView();
    void platformShutdown();
    void resumeSound();
    void pauseGame();
    void checkSound();
    void loadingIsFinished();
    bool musicTest();

	void showLoadingCircle(bool, bool, bool);
	void hideLoadingCircle();
	void setIdleTimerDisabled(bool);
	float bgScale();

	bool m_glViewSetUp; // 0x8, set once by setupGLView
	CC_SYNTHESIZE(bool, m_paused, Paused); // 0x9
	CC_SYNTHESIZE(cocos2d::CCNode*, m_scenePointer, ScenePointer); // 0xc
	CC_SYNTHESIZE_READONLY(bool, m_loadingFinished, LoadingFinished); // 0x10
	CC_SYNTHESIZE(bool, m_managersLoaded, ManagersLoaded); // 0x11
	CC_SYNTHESIZE_READONLY(bool, m_isIOS, IsIOS); // 0x12
	CC_SYNTHESIZE_READONLY(bool, m_isLowMemoryDevice, IsLowMemoryDevice); // 0x13
	CC_SYNTHESIZE_READONLY(bool, m_enableFPSTricks, EnableFPSTricks); // 0x14, 2.011: set to (content scale == 2) in applicationDidFinishLaunching
    

	static AppDelegate* get();
    
};

#endif // _APP_DELEGATE_H_

