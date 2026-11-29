#include "main.h"
#include "AppDelegate.h"
#include "CCEGLView.h"
#include "GameManager.h"

USING_NS_CC;

// Win32 port (not RobTop code; the Android build has no keyboard or mouse wheel):
// - closing the window never reaches applicationDidEnterBackground (Android saves there), so save on
//   WM_CLOSE: director->end() has only flagged the purge, so the engine is still alive here.
// - 1.8's game code takes keys through CCKeyboardDispatcher using macOS virtual key codes (0x35 Escape,
//   0x31 Space, ...), so Windows keys are translated to those and dispatched with the modifier state;
//   UILayer::keyDown makes any key jump, so Space/Up need nothing special. Escape is left out: the
//   engine already turns it into the Android back button (keyBackClicked), and sending both would
//   run two handlers for one press (e.g. PauseLayer would quit and resume).
// - the mouse wheel goes to CCMouseDispatcher::dispatchScrollMSG (EditorUI/TableView::scrollWheel).
static int macKeyCode(WPARAM vk)
{
	static const char letters[] = { 0x00, 0x0b, 0x08, 0x02, 0x0e, 0x03, 0x05, 0x04, 0x22, 0x26, 0x28, 0x25, 0x2e,
		0x2d, 0x1f, 0x23, 0x0c, 0x0f, 0x01, 0x11, 0x20, 0x09, 0x0d, 0x07, 0x10, 0x06 }; // A..Z
	static const char digits[] = { 0x1d, 0x12, 0x13, 0x14, 0x15, 0x17, 0x16, 0x1a, 0x1c, 0x19 }; // 0..9
	if (vk >= 'A' && vk <= 'Z') return letters[vk - 'A'];
	if (vk >= '0' && vk <= '9') return digits[vk - '0'];
	switch (vk) {
	case VK_RETURN: return 0x24;
	case VK_TAB: return 0x30;
	case VK_SPACE: return 0x31;
	case VK_BACK: return 0x33;
	case VK_DELETE: return 0x75;
	case VK_HOME: return 0x73;
	case VK_END: return 0x77;
	case VK_PRIOR: return 0x74;
	case VK_NEXT: return 0x79;
	case VK_LEFT: return 0x7b;
	case VK_RIGHT: return 0x7c;
	case VK_DOWN: return 0x7d;
	case VK_UP: return 0x7e;
	case VK_OEM_MINUS: return 0x1b;
	case VK_OEM_PLUS: return 0x18;
	case VK_OEM_4: return 0x21;      // [
	case VK_OEM_6: return 0x1e;      // ]
	case VK_OEM_1: return 0x29;      // ;
	case VK_OEM_7: return 0x27;      // '
	case VK_OEM_5: return 0x2a;      // backslash
	case VK_OEM_COMMA: return 0x2b;
	case VK_OEM_PERIOD: return 0x2f;
	case VK_OEM_2: return 0x2c;      // /
	case VK_OEM_3: return 0x32;      // `
	default: return -1;
	}
}

static LRESULT win32Hook(UINT message, WPARAM wParam, LPARAM lParam, BOOL*)
{
	if (message == WM_CLOSE)
		static_cast<AppDelegate*>(CCApplication::sharedApplication())->trySaveGame();

	CCDirector* director = CCDirector::sharedDirector();
	if (message == WM_KEYDOWN || message == WM_KEYUP) {
		CCKeyboardDispatcher* keyboard = director->getKeyboardDispatcher();
		keyboard->updateModifierKeys(GetKeyState(VK_SHIFT) < 0, GetKeyState(VK_CONTROL) < 0, GetKeyState(VK_MENU) < 0,
			GetKeyState(VK_LWIN) < 0 || GetKeyState(VK_RWIN) < 0);
		int key = macKeyCode(wParam);
		if (key >= 0)
			keyboard->dispatchKeyboardMSG(key, message == WM_KEYDOWN);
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
    CCEGLView* eglView = CCEGLView::sharedOpenGLView();
    eglView->setViewName("Geometry Dash");
    eglView->setFrameSize(1280, 720);
    eglView->setWndProc(win32Hook);
    return CCApplication::sharedApplication()->run();
}
