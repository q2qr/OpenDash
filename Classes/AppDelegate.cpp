#include "AdToolbox.h"
#include "AppDelegate.h"
#include "GameToolbox.h"
#include "LoadingLayer.h"
#include "PlatformToolbox.h"
#include "FMODAudioEngine.h"
#include "GameManager.h"
#include "GManager.h"
#include "LocalLevelManager.h"
#include "AchievementNotifier.h"
#include "ObjectDecoder.h"
#include "GJObjectDecoder.h"
USING_NS_CC;

// inlined into Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeInit (0x188b00); object size 0x18
AppDelegate::AppDelegate() : m_glViewSetUp(false), m_paused(false), m_scenePointer(NULL), m_loadingFinished(false),
	m_managersLoaded(false), m_isIOS(false), m_isLowMemoryDevice(false), m_enableFPSTricks(false) {
}

AppDelegate::~AppDelegate() 
{
}

AppDelegate* AppDelegate::get() { return static_cast<AppDelegate*>(sharedApplication()); }

void AppDelegate::setupGLView()
{
	if (m_glViewSetUp)
		return;
	m_glViewSetUp = true;

	GameManager::sharedState();
	LocalLevelManager::sharedState();
	CCDirector::sharedDirector()->setOpenGLView(CCEGLView::sharedOpenGLView());
	CCSize frameSize = CCEGLView::sharedOpenGLView()->getFrameSize();
	CCEGLView::sharedOpenGLView()->setFrameSize(frameSize.width, frameSize.height);
	m_isLowMemoryDevice = PlatformToolbox::isLowMemoryDevice();
	CCDirector::sharedDirector()->setupScreenScale(CCSize(480.0f, 320.0f), frameSize, (TextureQuality)m_isLowMemoryDevice);
}

void AppDelegate::platformShutdown() {}

bool AppDelegate::applicationDidFinishLaunching() {
    m_paused = false;
    CCDirector* pDirector = CCDirector::sharedDirector();

	CCFileUtils::sharedFileUtils()->setAndroidPath("/data/data/com.robtopx.geometryjump/");
	setupGLView();
	pDirector->setProjection(kCCDirectorProjection2D);
	CCContentManager::sharedManager();
	ObjectDecoder::sharedDecoder()->setDelegate(GJObjectDecoder::sharedDecoder());
	GameManager::sharedState();
	LocalLevelManager::sharedState();
	GameManager::sharedState()->loadVideoSettings();
	GameManager::sharedState()->startUpdate();
	// 2.011: true on a 2x content scale (TODO: the flag's real meaning/name is unknown)
	m_enableFPSTricks = pDirector->getContentScaleFactor() == 2.0f;

    CCTexture2D::setDefaultAlphaPixelFormat(kCCTexture2DPixelFormat_RGBA4444);
    CCTexture2D::PVRImagesHavePremultipliedAlpha(true);
    pDirector->setDepthTest(false);
	pDirector->setAnimationInterval(1.0 / 60.0);
	m_isIOS = false;
	AdToolbox::setupAds();

    CCScene *pScene = LoadingLayer::scene(false);
    CCDirector::sharedDirector()->getTouchDispatcher()->setTargetPrio(-500);
    pDirector->runWithScene(pScene);

    return true;
}

// This function will be called when the app is inactive. When comes a phone call,it's be invoked too
void AppDelegate::applicationDidEnterBackground() {
	FMODAudioEngine::sharedEngine()->stop();
	FMODAudioEngine::sharedEngine()->update(0.0f);
	pauseGame();
	trySaveGame();
    
	CCDirector::sharedDirector()->stopAnimation();
	CCDirector::sharedDirector()->pause();

	FMODAudioEngine::sharedEngine()->pauseAllEffects();

	if (m_loadingFinished) {
		FMODAudioEngine::sharedEngine()->pauseBackgroundMusic();
        PlatformToolbox::onNativePause();
        GameManager::sharedState()->applicationDidEnterBackground();
    }
	FMODAudioEngine::sharedEngine()->update(0.0f);
}

void AppDelegate::applicationWillBecomeActive()
{
	GameManager::sharedState()->applicationWillEnterForeground();
}

void AppDelegate::applicationWillResignActive()
{
	pauseGame();
}

void AppDelegate::willSwitchToScene(CCScene* scene)
{
	AchievementNotifier::sharedState()->willSwitchToScene(scene);
}

bool AppDelegate::musicTest(){
	CCScene* runScene = CCDirector::sharedDirector()->getRunningScene();
	if (!runScene)
		return false;

	if (runScene->getObjType() == CCObjectType::PlayLayer) {
		if (PLAY_LAYER) {
			if (get()->getPaused())
				return true;

			if (PLAY_LAYER->getShowingEndLayer())
				return true;
		}
	}

	return runScene->getObjType() == CCObjectType::LevelEditorLayer;
}

void AppDelegate::checkSound()
{
    if (musicTest()) {
        FMODAudioEngine::sharedEngine()->pauseBackgroundMusic();
    }
}

void AppDelegate::resumeSound(){
    if (!musicTest())
		FMODAudioEngine::sharedEngine()->resumeBackgroundMusic();
	
	FMODAudioEngine::sharedEngine()->resumeAllEffects();
}

// i have a feeling rob wasn't the best programmer when he first wrote this code...
// this function will be called when the app is active again
void AppDelegate::applicationWillEnterForeground() {
    CCDirector::sharedDirector()->stopAnimation();
	CCDirector::sharedDirector()->resume();
	CCDirector::sharedDirector()->startAnimation();
	FMODAudioEngine::sharedEngine()->start();
	FMODAudioEngine::sharedEngine()->update(0.0f);

	if (PlatformToolbox::shouldResumeSound())
		resumeSound();

	PlatformToolbox::onNativeResume();
	PlatformToolbox::onToggleKeyboard();

	CCDirector::sharedDirector()->getActionManager()->removeActionByTag(1, GameManager::sharedState());
	CCDelayTime* delay = CCDelayTime::create(0.0f);

	CCCallFunc* callFunc = CCCallFunc::create(GameManager::sharedState(), callfunc_selector(GameManager::applicationWillEnterForeground));
	CCSequence* sequence = CCSequence::create(delay, callFunc, nullptr);
	sequence->setTag(1);

	CCDirector::sharedDirector()->getActionManager()->addAction(sequence, GameManager::sharedState(), false);
	FMODAudioEngine::sharedEngine()->update(0.0f);
}

void AppDelegate::pauseGame(){
	CCScene* runScene = CCDirector::sharedDirector()->getRunningScene();
	if (runScene && runScene->getObjType() == CCObjectType::PlayLayer) {
		if (PLAY_LAYER) {
			if (!PLAY_LAYER->getShowingEndLayer()) {
				if (!get()->getPaused()) {
					PLAY_LAYER->pauseGame(true);
				}
			}
		}
	}
	FMODAudioEngine::sharedEngine()->update(0.0f);
}

void AppDelegate::trySaveGame(){
	if (m_loadingFinished) {
		GameManager::sharedState()->save();
		LocalLevelManager::sharedState()->save();
	}
	PlatformToolbox::gameDidSave();
}

void AppDelegate::loadingIsFinished()
{
	m_loadingFinished = true;
	PlatformToolbox::reportLoadingFinished();
}


void AppDelegate::showLoadingCircle(bool, bool, bool) {}
void AppDelegate::hideLoadingCircle() {}
void AppDelegate::setIdleTimerDisabled(bool) {}
float AppDelegate::bgScale()
{
	float scale = CCDirector::sharedDirector()->getScreenScaleFactorMax();
	if (m_enableFPSTricks || GameManager::sharedState()->getPerformanceMode())
		scale *= CCDirector::sharedDirector()->getContentScaleFactor();
	return scale;
}
