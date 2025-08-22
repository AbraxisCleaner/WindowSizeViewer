#include <Windows.h>
#include <CommCtrl.h>

#define STB_SPRINTF_IMPLEMENTATION
#include "stb_sprintf.h" 

#pragma comment(linker,"\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

int _bClose = 0;
RECT _rcWnd = {0};
RECT _rcClient = {0};

LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
        case WM_CLOSE:
            {
                _bClose = 1;
                ShowWindow(hWnd, SW_HIDE);
                return 0;
            }

        case WM_SIZE:
            {
                GetWindowRect(hWnd, &_rcWnd);
                GetClientRect(hWnd, &_rcClient);
                InvalidateRect(hWnd, &_rcClient, 1);
                break;
            }

        case WM_PAINT:
            {
                char textBuffer[512];
                int textLength = stbsp_sprintf(textBuffer, "%d x %d", _rcWnd.right - _rcWnd.left, _rcWnd.bottom - _rcWnd.top);

                PAINTSTRUCT paint;
                HDC dc = BeginPaint(hWnd, &paint);

                SelectObject(dc, (HGDIOBJ)GetStockObject(DEFAULT_GUI_FONT));
                FillRect(dc, &paint.rcPaint, (HBRUSH)COLOR_WINDOW);
                DrawTextA(dc, textBuffer, textLength, &paint.rcPaint, DT_SINGLELINE | DT_CENTER | DT_VCENTER);

                EndPaint(hWnd, &paint);
                break;
            }
    }
    return DefWindowProcA(hWnd, uMsg, wParam, lParam);
}

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR pCmdLine, int nCmdShow)
{
    INITCOMMONCONTROLSEX icex = { sizeof(icex), ICC_STANDARD_CLASSES | ICC_WIN95_CLASSES };
    InitCommonControlsEx(&icex);

    HWND hWnd = CreateWindowExA(0, "STATIC", "Size Visualizer", WS_TILEDWINDOW, 0, 0, 512, 512, NULL, NULL, hInstance, NULL);
    SetWindowLongPtrA(hWnd, GWLP_WNDPROC, (LONG_PTR)WndProc);

    ShowWindow(hWnd, SW_SHOW);

MSG wndMsg;
while (!_bClose)
{
    while (PeekMessageA(&wndMsg, hWnd, 0, 0, PM_REMOVE))
    {
        TranslateMessage(&wndMsg);
        DispatchMessageA(&wndMsg);
    }
}

return NO_ERROR;
}
