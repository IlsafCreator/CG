#include <windows.h>
#include <windowsx.h>
#include <memory>
#include <vector>
#include <algorithm>
#include "framework.h"
#include "task1.h"
#include "CGdiplusInitializer.h"
// wtl библиотеки
//без глобальных переменных
// без авто_птр
const TCHAR CLASS_NAME[] = _T("MainWndClass");
const TCHAR WINDOW_TITLE[] = _T("task1");

HINSTANCE g_hInstance = NULL;
std::auto_ptr<Gdiplus::Bitmap> g_pBitmap;
std::wstring g_imagePath;
// программа должна быть без предупреждений
void UpdateImage(HWND hwnd)
{
    if (g_imagePath.empty())
        return;

    Gdiplus::Image img(g_imagePath.c_str());

    if (img.GetLastStatus() != Gdiplus::Ok)
        return;

    RECT rcClient;
    GetClientRect(hwnd, &rcClient);

    double windowWidth = rcClient.right;
    double windowHeight = rcClient.bottom;

    double aspectRatio = (double)img.GetWidth() / img.GetHeight();

    int scaledWidth = windowWidth;
    int scaledHeight = windowHeight;
    if (windowWidth / windowHeight > aspectRatio)
    {
        scaledWidth = windowHeight * aspectRatio;
    }
    else
    {
        scaledHeight = windowWidth / aspectRatio;
    }

    int xPos = (windowWidth - scaledWidth) / 2;
    int yPos = (windowHeight - scaledHeight) / 2;

    g_pBitmap = std::auto_ptr<Gdiplus::Bitmap>(new Gdiplus::Bitmap(windowWidth, windowHeight, PixelFormat32bppARGB));

    Gdiplus::Graphics g(g_pBitmap.get());

    g.DrawImage(&img, xPos, yPos, scaledWidth, scaledHeight);
}

void OnPaint(HWND hwnd)
{
    PAINTSTRUCT ps;
    HDC dc = BeginPaint(hwnd, &ps);

    if (g_pBitmap.get() != NULL)
    {
        Gdiplus::Graphics g(dc);
        g.DrawImage(g_pBitmap.get(), 0, 0);
    }

    EndPaint(hwnd, &ps);
}

void InitFileNameStructure(
    HWND hwndOwner,
    OPENFILENAME* pOpenFileName,
    TCHAR* pFileName,
    DWORD maxFileName)
{
    ZeroMemory(pOpenFileName, sizeof(OPENFILENAME));

    pOpenFileName->lStructSize = sizeof(OPENFILENAME);
    pOpenFileName->hwndOwner = hwndOwner;
    pOpenFileName->hInstance = g_hInstance;
    pOpenFileName->nMaxFile = maxFileName;
    pOpenFileName->lpstrFile = pFileName;
    pOpenFileName->lpstrFilter =
        _T("Images (BMP, PNG, JPG, TIFF)\0*.bmp;*.png;*.jpg;*.tif\0")
        _T("All files\0*.*\0")
        _T("\0");
}

void OnOpenFile(HWND hwnd, UINT codeNotify)
{
    OPENFILENAME ofn;
    TCHAR fileName[MAX_PATH + 1] = _T("");
    InitFileNameStructure(hwnd, &ofn, fileName, MAX_PATH);

    if (GetOpenFileName(&ofn))
    {
        g_imagePath = ofn.lpstrFile;

        UpdateImage(hwnd);

        InvalidateRect(hwnd, NULL, TRUE);

        return;


        Gdiplus::Image img(ofn.lpstrFile);

        if (img.GetLastStatus() == Gdiplus::Ok)
        {
            RECT rcClient;
            GetClientRect(hwnd, &rcClient);

            double windowWidth = rcClient.right;
            double windowHeight = rcClient.bottom;

            double aspectRatio = (double)img.GetWidth() / img.GetHeight();

            int scaledWidth = windowWidth;
            int scaledHeight = windowHeight;
            if (windowWidth / windowHeight > aspectRatio)
            {
                scaledWidth = windowHeight * aspectRatio;
            }
            else
            {
                scaledHeight = windowWidth / aspectRatio;
            }

            int xPos = (windowWidth - scaledWidth) / 2;
            int yPos = (windowHeight - scaledHeight) / 2;

            
            g_pBitmap = std::auto_ptr<Gdiplus::Bitmap>(
                new Gdiplus::Bitmap(windowWidth, windowHeight, PixelFormat32bppARGB)
            );

            Gdiplus::Graphics g(g_pBitmap.get());

            g.DrawImage(&img, xPos, yPos, scaledWidth, scaledHeight);

            InvalidateRect(hwnd, NULL, TRUE);
        }
    }
}

void OnSize(HWND hwnd, UINT state, int width, int height)
{
    // не пересоздавать изображение
    UpdateImage(hwnd);
    InvalidateRect(hwnd, NULL, TRUE);
}

void OnDestroy(HWND /*hWnd*/)
{
    PostQuitMessage(0);
}

void OnExit(HWND hwnd, UINT codeNotify)
{
    DestroyWindow(hwnd);
}

void OnCommand(HWND hwnd, int id, HWND hwndCtl, UINT codeNotify)
{
    switch (id)
    {
    case ID_FILE_OPEN:
        OnOpenFile(hwnd, codeNotify);
        break;
    case ID_FILE_EXIT:
        OnExit(hwnd, codeNotify);
        break;
    }
}

LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT uMsg,
    WPARAM wParam,
    LPARAM lParam)
{
    switch (uMsg)
    {
        HANDLE_MSG(hwnd, WM_DESTROY, OnDestroy);
        HANDLE_MSG(hwnd, WM_PAINT, OnPaint);
        HANDLE_MSG(hwnd, WM_COMMAND, OnCommand);
        HANDLE_MSG(hwnd, WM_SIZE, OnSize);
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

bool RegisterWndClass(HINSTANCE hInstance)
{
    WNDCLASSEX wndClass =
    {
        sizeof(wndClass), //UINT cbSize;
        CS_HREDRAW | CS_VREDRAW, //UINT style;
        &WindowProc, //WNDPROC lpfnWndProc;
        0, //int cbClsExtra;
        0, //int cbWndExtra;
        hInstance, //HINSTANCE hInstance;
        NULL, //HICON hIcon;
        LoadCursor(NULL, IDC_ARROW), //HCURSOR hCursor;
        (HBRUSH)(COLOR_BTNFACE + 1), //HBRUSH hbrBackground;
        NULL, //LPCTSTR lpszMenuName;
        CLASS_NAME, //LPCTSTR lpszClassName;
        NULL, //HICON hIconSm;
    };
    return RegisterClassEx(&wndClass) != FALSE;
}

//

HWND CreateMainWindow(HINSTANCE hInstance)
{
    HMENU hMainMenu = LoadMenu(hInstance, MAKEINTRESOURCE(IDR_MAIN_MENU));

    HWND hMainWindow = CreateWindowEx(
        0,                              // расширенные стили окна
        CLASS_NAME,
        WINDOW_TITLE,
        WS_OVERLAPPEDWINDOW,            // стили окна
        CW_USEDEFAULT, CW_USEDEFAULT,   // координаты по-умолчанию
        CW_USEDEFAULT, CW_USEDEFAULT,   // размер по умолчанию
        NULL,                           // дескриптор родительского окна
        hMainMenu,                      // дескриптор меню
        hInstance,
        NULL);                          // доп. параметры окна

    return hMainWindow;
}

int MainLoop()
{
    MSG msg;
    BOOL res;
    while ((res = GetMessage(&msg, NULL, 0, 0)) != 0)
    {
        if (res == -1)
        {
            return 1;
        }
        else
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    return msg.wParam;
}

int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE,//hPrevInstance,
    LPSTR,//lpCmdLine,
    int nCmdShow)
{
    try
    {
        // Выполняем инициализацию GDI+
        CGdiplusInitializer initializer;
        // При выходе из блока try произойдет автоматическая деинициализация GDI+

        // Регистрируем класс главного окна
        if (!RegisterWndClass(hInstance))
        {
            return 1;
        }

        // Создаем главное окно приложения
        HWND hMainWindow = CreateMainWindow(hInstance);
        if (hMainWindow == NULL)
        {
            return 1;
        }

        // Показываем главное окно приложения
        ShowWindow(hMainWindow, nCmdShow);
        UpdateWindow(hMainWindow);

        // Запускаем цикл выборки сообщений, пока не получим
       // сигнал о завершении приложения
        int result = MainLoop();

        // Удаляем растр перед выходом
        g_pBitmap.release();

        return result;
    }
    catch (std::runtime_error&)
    {
        // ошибка инициализации gdi+
        return 2;
    }
}