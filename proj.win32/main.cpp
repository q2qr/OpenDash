#include "main.h"
#include "AppDelegate.h"
#include "CCEGLView.h"
#include "GameManager.h"
#include "UILayer.h"

USING_NS_CC;

// Win32 port (not RobTop code; 1.71 is touch-only):
// - closing the window never reaches applicationDidEnterBackground (Android saves there), so save on
//   WM_CLOSE: director->end() has only flagged the purge, so the engine is still alive here.
// - Space / Up arrow act like a touch on the play screen: the same pushButton/releaseButton UILayer's
//   touch handlers call, and only while UILayer is running (pausing calls PlayLayer::onExit, which
//   also takes UILayer's touches away).
static LRESULT win32Hook(UINT message, WPARAM wParam, LPARAM lParam, BOOL*)
{
    if (message == WM_CLOSE)
        static_cast<AppDelegate*>(CCApplication::sharedApplication())->trySaveGame();

    if ((message == WM_KEYDOWN || message == WM_KEYUP) && (wParam == VK_SPACE || wParam == VK_UP)) {
        bool repeat = message == WM_KEYDOWN && (lParam & (1 << 30));
        PlayLayer* playLayer = GameManager::sharedState()->getPlayLayer();
        if (!repeat && playLayer && playLayer->getUILayer() && playLayer->getUILayer()->isRunning()) {
            if (message == WM_KEYDOWN)
                playLayer->getPlayer()->pushButton(PlayerButton::Jump);
            else
                playLayer->getPlayer()->releaseButton(PlayerButton::Jump);
        }
    }
    return 0;
}

int APIENTRY _tWinMain(HINSTANCE hInstance,
                       HINSTANCE hPrevInstance,
                       LPTSTR    lpCmdLine,
                       int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // create the application instance
    AppDelegate app;
    CCEGLView* eglView = CCEGLView::sharedOpenGLView();
    eglView->setViewName("Geometry Dash");
    eglView->setFrameSize(1280, 720);
    eglView->setWndProc(win32Hook);
    return CCApplication::sharedApplication()->run();
}
