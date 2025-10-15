#include <windows.h>
#include <windowsx.h>
#include <memory>
#include <vector>
#include <algorithm>
#include "framework.h"
#include "task2.h"
#include "CGdiplusInitializer.h"
// wtl библиотеки
const TCHAR CLASS_NAME[] = _T("MainWndClass");
const TCHAR WINDOW_TITLE[] = _T("task2");

HINSTANCE g_hInstance = NULL;
std::auto_ptr<Gdiplus::Bitmap> g_pBitmap;
std::wstring g_imagePath;

bool g_isDrawing = false;
Gdiplus::Point g_lastMousePos;

void OnButtonDown(HWND hwnd, BOOL fDoubleClick, int x, int y, UINT keyFlags)
{
    g_isDrawing = true;
    g_lastMousePos = Gdiplus::Point(x, y);
    SetCapture(hwnd);
}

void OnButtonUp(HWND hwnd, int x, int y, UINT keyFlags)
{
    g_isDrawing = false;
    ReleaseCapture();
}

void OnMouseMove(HWND hwnd, int x, int y, UINT keyFlags)
{
    if (g_isDrawing)
    {
        Gdiplus::Graphics g(g_pBitmap.get());

        Gdiplus::Pen pen(Gdiplus::Color::Red, 3.0f);

        g.DrawLine(&pen, g_lastMousePos.X, g_lastMousePos.Y, x, y);

        g_lastMousePos = Gdiplus::Point(x, y);
        InvalidateRect(hwnd, NULL, FALSE);
    }
}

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

std::wstring WStringToLower(std::wstring const& str)
{
    std::wstring result(str);

    std::transform(result.begin(), result.end(), result.begin(), [](wchar_t ch) { return static_cast<wchar_t>(tolower(ch)); });

    return result;
}

CLSID GetEncoderCLSID(std::wstring const& fileExtension)
{
    // Приводим разрешение к виду "*.разрешение"
    std::wstring extensionMask = L"*." + WStringToLower(fileExtension) + L";";

    // Запрашиваем у GDI+ количество кодировщиков изображений
    // и размер блока данных для хранения их описания
    UINT numEncoders;
    UINT encodersSize;
    Gdiplus::GetImageEncodersSize(&numEncoders, &encodersSize);

    // Выделяем буфер для хранения информации о кодировщиках
    std::vector<BYTE> encodersBuffer(encodersSize);

    // Запрашиваем у GDI+ информацию обо всех кодировщиков
    Gdiplus::ImageCodecInfo* pInstalledCodecs =
        reinterpret_cast<Gdiplus::ImageCodecInfo*>(&encodersBuffer[0]);
    Gdiplus::GetImageEncoders(numEncoders, encodersSize, pInstalledCodecs);

    // ищем подходящий кодировщик изображений
    for (unsigned i = 0; i < numEncoders; ++i)
    {
        Gdiplus::ImageCodecInfo& codec = pInstalledCodecs[i];

        // получаем расширения файлов, поддерживаемых данным кодировщиком
        // в формате: *.jpg;*.jpe;*.jpeg;
        std::wstring extensions = WStringToLower(codec.FilenameExtension) + L";";

        // Если в списке расширений содержится маска расширения файла
        // то кодек считается найденным
        if (extensions.find(extensionMask) != std::wstring::npos)
        {
            return codec.Clsid;
        }
    }

    // не нашли подходящий кодировщик, возвращаем нулевой идентификатор
    return CLSID_NULL;
}

std::wstring GetFileExtension(std::wstring const& fileName)
{
    size_t dotPos = fileName.find_last_of(L'.');
    if (dotPos != std::wstring::npos)
    {
        return fileName.substr(dotPos + 1);
    }
    else
    {
        return std::wstring();
    }
}

void SaveBitmap(std::auto_ptr<Gdiplus::Bitmap>& bitmap, std::wstring const& fileName, int quality = 0)
{
    // получаем расширение выходного файла
    std::wstring fileExtension = GetFileExtension(fileName);

    // Получаем идентификатор по расширению файла
    CLSID codecId = GetEncoderCLSID(fileExtension);

    // Если вернули CLSID_NULL (кодек не найден), то выходим
    if (IsEqualCLSID(codecId, CLSID_NULL))
    {
        return;
    }

    // заполняем параметры кодировщика
    Gdiplus::EncoderParameters params;
    params.Count = 1;// у нас только один параметр (степень компрессии 0-100)

    // заполняем характеристики параметра качество сжатия
    Gdiplus::EncoderParameter& param0 = params.Parameter[0];

    LONG qualityParam = quality;

    param0.Guid = Gdiplus::EncoderCompression; // идентификатор параметра "компрессия"
    param0.NumberOfValues = 1; // в массиве параметров содержится одно значение
    param0.Type = Gdiplus::EncoderParameterValueTypeLong; // тип значений LONG
    param0.Value = &qualityParam; // адрес массива параметров

    // сохраняем изображение с использованием подобранного кодировщика
    // и параметра Quality (на практике используется только в JPEG-е)
    bitmap->Save(fileName.c_str(), &codecId, &params);
}

void OnSaveFile(HWND hwnd, UINT codeNotify)
{
    if (!g_pBitmap.get())
    {
        return;
    }

    OPENFILENAME ofn;
    TCHAR fileName[MAX_PATH + 1] = _T("");
    InitFileNameStructure(hwnd, &ofn, fileName, MAX_PATH);

    if (GetSaveFileName(&ofn))
    {
        SaveBitmap(g_pBitmap, fileName, 75);
    }
}

void OnSize(HWND hwnd, UINT state, int width, int height)
{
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
    case ID_FILE_SAVEAS:
        OnSaveFile(hwnd, codeNotify);
        break;
    case ID_FILE_EXIT:
        OnExit(hwnd, codeNotify);
        break;
    case ID_FILE_NEW:
        //OnNewFile(hwnd, codeNotify);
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
        HANDLE_MSG(hwnd, WM_LBUTTONDOWN, OnButtonDown);
        HANDLE_MSG(hwnd, WM_LBUTTONUP, OnButtonUp);
        HANDLE_MSG(hwnd, WM_MOUSEMOVE, OnMouseMove);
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