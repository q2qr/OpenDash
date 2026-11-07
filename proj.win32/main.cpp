#include "main.h"
#include "AppDelegate.h"
#include "CCEGLView.h"

USING_NS_CC;

// Win32 port: closing the window never reaches applicationDidEnterBackground (Android saves there).
// Save on WM_CLOSE: director->end() has only flagged the purge, so the engine is still alive here.
static LRESULT saveOnClose(UINT message, WPARAM, LPARAM, BOOL*)
{
    if (message == WM_CLOSE)
        static_cast<AppDelegate*>(CCApplication::sharedApplication())->trySaveGame();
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
    eglView->setWndProc(saveOnClose);
    return CCApplication::sharedApplication()->run();
}
