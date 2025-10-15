#pragma once
#include "CGLApplication.h"

class CMyApplication : public CGLApplication
{
public:
    CMyApplication(const char* title);
    ~CMyApplication(void);
protected:
    // Перегружаем необходимые виртуальные методы родительского класса
    virtual void OnInit();
    virtual void OnDisplay(void);
    virtual void OnReshape(int width, int height);

    void OnMouse(int button, int state, int x, int y);//
    void OnMotion(int x, int y);//

public:
    void DrawPicture(float xCenter, float yCenter);
    void FillEllipse(float xCenter, float yCenter, float rx, float ry, int points = 360);
    void DrawArc(float xCenter, float yCenter, float radius, float startAngle, float endAngle);

private:
    float m_bodyRadius = 80;//
    bool m_isDragging = false;//
    float m_dragOffsetX;//
    float m_dragOffsetY;//
    float m_pictureX = 150;//
    float m_pictureY = 150;//

    void DrawSpikes(float xCenter, float yCenter);
    void DrawLegs(float xCenter, float yCenter);
    void DrawArms(float xCenter, float yCenter);
    void DrawBody(float xCenter, float yCenter);
    void DrawFace(float xCenter, float yCenter);
};