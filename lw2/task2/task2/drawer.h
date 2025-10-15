#pragma once
#include <windows.h>
#include <windowsx.h>
#include <memory>
#include <vector>
#include <algorithm>
#include "framework.h"
#include "task2.h"
#include "CGdiplusInitializer.h"

class Drawer
{
public:
    void OnLButtonDown(HWND hwnd, BOOL fDoubleClick, int x, int y, UINT keyFlags)
    {
        g_isDrawing = true;
        g_lastMousePos = Gdiplus::Point(x, y);
        SetCapture(hwnd);
    }

    void OnLButtonUp(HWND hwnd, int x, int y, UINT keyFlags)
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
private:
    bool g_isDrawing = false;
    Gdiplus::Point g_lastMousePos;
};