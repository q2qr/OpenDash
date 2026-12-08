#include "main.h"
#include "AppDelegate.h"
#include "CCEGLView.h"
#include "GameManager.h"

USING_NS_CC;

// Win32 port (not RobTop code; the Android build has no keyboard or mouse wheel):
// - closing the window never reaches applicationDidEnterBackground (Android saves there), so save on
//   WM_CLOSE: director->end() has only flagged the purge, so the engine is still alive here.
// - 1.93's CCKeyboardDispatcher takes Windows virtual-key codes (KEY_Escape = 0x1b, KEY_Left = 0x25, ...),
//   so keys are dispatched as they come, with the modifier state. Escape is left out: the engine already
//   turns it into the Android back button (keyBackClicked), and sending both would run two handlers for one
//   press (e.g. PauseLayer would quit and resume).
// - the mouse wheel goes to CCMouseDispatcher::dispatchScrollMSG (EditorUI/TableView::scrollWheel).
static LRESULT win32Hook(UINT message, WPARAM wParam, LPARAM lParam, BOOL*)
{
	if (message == WM_CLOSE)
		static_cast<AppDelegate*>(CCApplication::sharedApplication())->trySaveGame();

	CCDirector* director = CCDirector::sharedDirector();
	if (message == WM_KEYDOWN || message == WM_KEYUP) {
		CCKeyboardDispatcher* keyboard = director->getKeyboardDispatcher();
		keyboard->updateModifierKeys(GetKeyState(VK_SHIFT) < 0, GetKeyState(VK_CONTROL) < 0, GetKeyState(VK_MENU) < 0,
			GetKeyState(VK_LWIN) < 0 || GetKeyState(VK_RWIN) < 0);
		if (wParam != VK_ESCAPE)
			keyboard->dispatchKeyboardMSG((enumKeyCodes)wParam, message == WM_KEYDOWN);
	}
	else if (message == WM_MOUSEWHEEL) {
		// EditorUI::scrollWheel moves the editor view by the raw delta in points (shift+wheel zooms by its sign).
		// The Mac deltas it was written for aren't in the binary; 30 points per notch is this port's choice.
		director->getMouseDispatcher()->dispatchScrollMSG(GET_WHEEL_DELTA_WPARAM(wParam) / (float)WHEEL_DELTA * 30.0f, 0.0f);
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
    // the window sends WM_SIZE while it is created, and that reaches applicationWillEnterForeground and
    // GameManager::sharedState() before applicationDidFinishLaunching, so the assets folder is added first
    CCFileUtils::sharedFileUtils()->addSearchPath("Resources");
    CCEGLView* eglView = CCEGLView::sharedOpenGLView();
    eglView->setViewName("Geometry Dash");
    eglView->setFrameSize(1280, 720);
    eglView->setWndProc(win32Hook);
    return CCApplication::sharedApplication()->run();
}
