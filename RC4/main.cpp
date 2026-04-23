#include <windows.h>
#include "Encrypt.h"
#include <string.h>

#define IDC_INPUT 101
#define IDC_KEY 102
#define IDC_OUTPUT 103
#define IDC_BTN_ENCRYPT 104
#define IDC_BTN_DECRYPT 105

HWND hInput, hKey, hOutput;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    if (uMsg == WM_DESTROY)
    {
        PostQuitMessage(0);
        return 0;
    }
    if (uMsg == WM_COMMAND)
    {
        if (LOWORD(wParam) == IDC_BTN_ENCRYPT || LOWORD(wParam) == IDC_BTN_DECRYPT)
        {
            int inLen = GetWindowTextLengthA(hInput);
            int keyLen = GetWindowTextLengthA(hKey);
            if (inLen > 0 && keyLen > 0)
            {
                char *input = new char[inLen + 1];
                char *key = new char[keyLen + 1];
                GetWindowTextA(hInput, input, inLen + 1);
                GetWindowTextA(hKey, key, keyLen + 1);

                if (LOWORD(wParam) == IDC_BTN_ENCRYPT)
                {
                    char *encrypted = Encrypt(input, key);
                    if (encrypted)
                    {
                        SetWindowTextA(hOutput, encrypted);
                        delete[] encrypted;
                    }
                    else
                    {
                        MessageBoxA(hwnd, "加密失败！", "错误", MB_OK | MB_ICONERROR);
                    }
                }
                else if (LOWORD(wParam) == IDC_BTN_DECRYPT)
                {
                    char *decrypted = Decrypt(input, key);
                    if (decrypted)
                    {
                        SetWindowTextA(hOutput, decrypted);
                        delete[] decrypted;
                    }
                    else
                    {
                        MessageBoxA(hwnd, "解密失败，确保输入的是有效的16进制密文！", "错误", MB_OK | MB_ICONERROR);
                    }
                }
                delete[] input;
                delete[] key;
            }
            else
            {
                MessageBoxA(hwnd, "输入和密钥不能为空！", "提示", MB_OK | MB_ICONWARNING);
            }
        }
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    const char CLASS_NAME[] = "RC4 Window Class";
    WNDCLASS wc = {0};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClass(&wc);
    HWND hwnd = CreateWindowEx(
        0, CLASS_NAME, "RC4 加解密工具", WS_OVERLAPPEDWINDOW ^ WS_THICKFRAME ^ WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 480, 400,
        NULL, NULL, hInstance, NULL);
    if (!hwnd)
        return 0;

    CreateWindow("STATIC", "1. 请输入要加密的明文 / 要解密的密文:", WS_VISIBLE | WS_CHILD, 20, 20, 300, 20, hwnd, NULL, hInstance, NULL);
    hInput = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE | ES_AUTOVSCROLL, 20, 45, 420, 80, hwnd, (HMENU)IDC_INPUT, hInstance, NULL);

    CreateWindow("STATIC", "2. 请输入密钥 (Password):", WS_VISIBLE | WS_CHILD, 20, 140, 200, 20, hwnd, NULL, hInstance, NULL);
    hKey = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER, 20, 165, 420, 25, hwnd, (HMENU)IDC_KEY, hInstance, NULL);

    CreateWindow("BUTTON", "↓ 加密 ↓", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 110, 205, 100, 35, hwnd, (HMENU)IDC_BTN_ENCRYPT, hInstance, NULL);
    CreateWindow("BUTTON", "↓ 解密 ↓", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 250, 205, 100, 35, hwnd, (HMENU)IDC_BTN_DECRYPT, hInstance, NULL);

    CreateWindow("STATIC", "3. 操作结果:", WS_VISIBLE | WS_CHILD, 20, 255, 150, 20, hwnd, NULL, hInstance, NULL);
    hOutput = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY, 20, 280, 420, 60, hwnd, (HMENU)IDC_OUTPUT, hInstance, NULL);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
