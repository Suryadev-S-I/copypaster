#include <windows.h>
#include<stdio.h>
#include<ctype.h>
#include<assert.h>

#define UNUSED(x) (void)x

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam);
void pasteText(void);

int global_active_state = 0;
int global_running = 1;
//FILE *global_file;
char *global_text[10] = {"text1", "text2"};

static HHOOK hook;
HWND work_window;

int CALLBACK WinMain(HINSTANCE Instance, HINSTANCE PrevInstance, LPSTR CommandLine, int ShowCode)
{
    UNUSED(PrevInstance);
    UNUSED(CommandLine);
    UNUSED(ShowCode);
    //global_file = fopen("log.txt", "w");
    //assert(global_file != NULL);

    const char CLASS_NAME[]  = "Text";
    
    WNDCLASS wc = {0};
    wc.lpfnWndProc   = WindowProc;
    wc.hInstance     = Instance;
    wc.lpszClassName = CLASS_NAME;
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowExA(
        0,                              // Optional window styles.
        CLASS_NAME,                     // Window class
        "Text",    // Window text
        WS_OVERLAPPEDWINDOW,            // Window style

        // Size and position
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,

        NULL,       // Parent window    
        NULL,       // Menu
        Instance,  // Instance handle
        NULL        // Additional application data
        );

    if (hwnd == NULL)
    {
        return 0;
    }
    RegisterHotKey(hwnd, 1, MOD_NOREPEAT, 'W');
    ShowWindow(hwnd, SW_MINIMIZE);
    

    //hook = SetWindowsHookExA(WH_KEYBOARD_LL, KeyboardProc, NULL, 0);
    
    
    
    MSG msg;
    while(global_running)
    {
        GetMessage(&msg, hwnd, 0, 0);
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
        //if(isWin)
    }

    return 0;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    if(GetForegroundWindow() == hwnd)
    {
        global_active_state = 1;
    }else
    {
        global_active_state = 0;
    }

    switch (message)
    {
    case WM_DESTROY:
        PostQuitMessage(0);
        global_running = 0;
        return 0;

    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            // All painting occurs here, between BeginPaint and EndPaint.

            FillRect(hdc, &ps.rcPaint, (HBRUSH) (COLOR_WINDOW+1));

            EndPaint(hwnd, &ps);
        }
        return 0;
    break;
    
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
        {
            
            if(isdigit(wParam))
            {
                char s[2] = {(char)wParam, '\0'};
                int index;
                sscanf(s, "%d", &index);
                if(index == 0)
                {
                    index = 9;
                }else
                {
                    --index;
                }
                int len = lstrlenA(global_text[index]);
                size_t memsize = (sizeof *global_text) * (len + 1);
                HGLOBAL glob = GlobalAlloc(GMEM_MOVEABLE, memsize);
                
                if (glob != NULL)
                {
                    void* mem = GlobalLock(glob);
                    assert(mem);
                    if (mem != NULL)
                    {
                        memcpy(mem, global_text[index], memsize);
                        GlobalUnlock(glob);
                        HANDLE handle = NULL;
                        UNUSED(handle); 
                        if (OpenClipboard(hwnd))
                        {
                            EmptyClipboard();
                            handle = SetClipboardData(CF_TEXT, glob);
                            CloseClipboard();
                        }
                    }
                }

            }
            ShowWindow(hwnd, SW_MINIMIZE);
            global_active_state = 0;
            pasteText();
        }
        break;
    case WM_HOTKEY:
        //SetForegroundWindow(hwnd);
        if(GetForegroundWindow() != hwnd)
        {
            global_active_state = 0;
            work_window = GetForegroundWindow();
        }

        if(!global_active_state)
        {
            ShowWindow(hwnd, SW_NORMAL);
        }else
        {
            ShowWindow(hwnd, SW_MINIMIZE);
            global_active_state = 0;
        }
        break;
    }
    return DefWindowProcA(hwnd, message, wParam, lParam);
}

// LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam)
// {
//     KBDLLHOOKSTRUCT *keybd_struct = (KBDLLHOOKSTRUCT *)lParam;
//     if(wParam == WM_KEYDOWN)
//     {
//         if(keybd_struct->vkCode == 'O')
//         {
//             CallNextHookEx(NULL, nCode, WM_PASTE, )
//         }
//     }
// }

//https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-sendinput
void pasteText(void)
{
    INPUT inputs[4] = {0};

    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_CONTROL;

    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = 'V';

    inputs[2].type = INPUT_KEYBOARD;
    inputs[2].ki.wVk = 'V';
    inputs[2].ki.dwFlags = KEYEVENTF_KEYUP;

    inputs[3].type = INPUT_KEYBOARD;
    inputs[3].ki.wVk = VK_CONTROL;
    inputs[3].ki.dwFlags = KEYEVENTF_KEYUP;

    SendInput(ARRAYSIZE(inputs), inputs, sizeof(INPUT));
}