#include "CMyApplication.h"

CMyApplication::CMyApplication(const char* title)
    : CGLApplication(title)
{
}

CMyApplication::~CMyApplication(void)
{
}

void CMyApplication::OnInit()
{
    // Задаем цвет очистки буфера кадра
    glClearColor(1, 1, 0, 1);
}

void CMyApplication::OnDisplay(void)
{
    // Очищаем буфер цвета и буфер глубины
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    DrawPicture(m_pictureX, m_pictureY);
}

void CMyApplication::OnReshape(int width, int height)
{
    // Настраиваем порт просмотра
    glViewport(0, 0, width, height);

    // Делаем текущей матрицу проецирования и настраиваем ее параметры
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, height, 0, -1, 1);

    // Делаем текущей матрицей матрицу моделирования-вида
    glMatrixMode(GL_MODELVIEW);
}

// Рисуем закрашенный эллипс
void CMyApplication::FillEllipse(float xCenter, float yCenter, float rx, float ry, int points)
{
    const float step = 2 * M_PI / points;

    // Эллипс представлет в виде "веера" из треугольников
    glBegin(GL_TRIANGLE_FAN);

    // Начальная точка веера располагается в центре эллипса
    glVertex2d(xCenter, yCenter);

    // Остальные точки - равномерно по его границе
    for (float angle = 0; angle <= 2 * M_PI; angle += step)
    {
        float a = (fabsf(angle - 2 * M_PI) < 1e-5) ? 0 : angle;
        const float dx = rx * cosf(a);
        const float dy = ry * sinf(a);
        glVertex2f(dx + xCenter, dy + yCenter);
    }
    glEnd();
}

void CMyApplication::DrawArc(float xCenter, float yCenter, float radius, float startAngle, float endAngle)
{
    glBegin(GL_LINE_STRIP);
    for (float angle = startAngle; angle <= endAngle; angle++)
    {
        float radians = angle * M_PI / 180;
        float x = xCenter + radius * cosf(radians);
        float y = yCenter + radius * sinf(radians);
        glVertex2f(x, y);
    }
    glEnd();
}

void CMyApplication::DrawSpikes(float xCenter, float yCenter)
{
    glColor3f(0.45, 0.2, 0.6);
    glBegin(GL_TRIANGLES);
        glVertex2f(xCenter - 70, yCenter);
        glVertex2f(xCenter - 110, yCenter - 80);
        glVertex2f(xCenter - 30, yCenter - 60);

        glVertex2f(xCenter - 60, yCenter - 40);
        glVertex2f(xCenter - 60, yCenter - 120);
        glVertex2f(xCenter, yCenter - 70);

        glVertex2f(xCenter - 40, yCenter - 60);
        glVertex2f(xCenter, yCenter - 140);
        glVertex2f(xCenter + 40, yCenter - 60);

        glVertex2f(xCenter, yCenter - 70);
        glVertex2f(xCenter + 60, yCenter - 120);
        glVertex2f(xCenter + 60, yCenter - 40);

        glVertex2f(xCenter + 30, yCenter - 60);
        glVertex2f(xCenter + 110, yCenter - 80);
        glVertex2f(xCenter + 70, yCenter);
    glEnd();
};

void CMyApplication::DrawLegs(float xCenter, float yCenter)
{
    glColor3f(0.85, 0.3, 0.45);

    glBegin(GL_TRIANGLES);
        glVertex2f(xCenter - 10, yCenter + 50);
        glVertex2f(xCenter - 10, yCenter + 100);
        glVertex2f(xCenter - 50, yCenter + 100);

        glVertex2f(xCenter + 10, yCenter + 50);
        glVertex2f(xCenter + 10, yCenter + 100);
        glVertex2f(xCenter + 50, yCenter + 100);
    glEnd();
};

void CMyApplication::DrawArms(float xCenter, float yCenter)
{
    glColor3f(0.85, 0.3, 0.45);

    FillEllipse(xCenter - 90, yCenter + 10, 30, 15, 360);
    FillEllipse(xCenter + 90, yCenter + 10, 30, 15, 360);
};

void CMyApplication::DrawBody(float xCenter, float yCenter)
{
    glColor3f(0.35, 0.1, 0.5);
    FillEllipse(xCenter, yCenter, m_bodyRadius, m_bodyRadius, 360);
    glColor3f(0.85, 0.3, 0.45);
    FillEllipse(xCenter, yCenter, m_bodyRadius - 2, m_bodyRadius - 2, 360);
};

void CMyApplication::DrawFace(float xCenter, float yCenter)
{
    // Очки
    float eyeRadius = 15;
    float glassesDistance = 20;
    float glassesThickness = 10;

    glColor3f(0.35, 0.1, 0.5);
    glLineWidth(glassesThickness / 2);
    glBegin(GL_LINES);
        glVertex2f(xCenter - 25 - eyeRadius, yCenter - 20);
        glVertex2f(xCenter + 25 + eyeRadius, yCenter - 20);
    glEnd();

    FillEllipse(xCenter - 25, yCenter - 20, eyeRadius + glassesThickness / 2, eyeRadius + glassesThickness / 2, 360);
    FillEllipse(xCenter + 25, yCenter - 20, eyeRadius + glassesThickness / 2, eyeRadius + glassesThickness / 2, 360);

    // Глаза
    glColor3f(1.0, 1.0, 1.0);
    FillEllipse(xCenter - 25, yCenter - 20, eyeRadius, eyeRadius, 360);
    FillEllipse(xCenter + 25, yCenter - 20, eyeRadius, eyeRadius, 360);

    glColor3f(0.0, 0.0, 0.0);
    FillEllipse(xCenter - 25, yCenter - 20, eyeRadius / 2, eyeRadius / 2, 360);
    FillEllipse(xCenter + 25, yCenter - 20, eyeRadius / 2, eyeRadius / 2, 360);

    // Рот
    glColor3f(0.0, 0.0, 0.0);
    DrawArc(xCenter, yCenter + m_bodyRadius / 7, 30, 60, 120);


    // Нос
    glColor3f(0.45, 0.15, 0.55);

    glBegin(GL_TRIANGLES);
        glVertex2f(xCenter - 10, yCenter);
        glVertex2f(xCenter + 10, yCenter);
        glVertex2f(xCenter, yCenter + 20);
    glEnd();
};

void CMyApplication::DrawPicture(float xCenter, float yCenter)
{
    DrawSpikes(xCenter, yCenter);
    DrawLegs(xCenter, yCenter);
    DrawArms(xCenter, yCenter);
    DrawBody(xCenter, yCenter);
    DrawFace(xCenter, yCenter);
}

void CMyApplication::OnMouse(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {
        if (state == GLUT_DOWN)
        {
            float dx = x - m_pictureX;
            float dy = y - m_pictureY;
            float distance = sqrt(dx * dx + dy * dy);

            if (distance <= m_bodyRadius)
            {
                m_isDragging = true;
                m_dragOffsetX = x - m_pictureX;
                m_dragOffsetY = y - m_pictureY;
            }
            else
                m_isDragging = false;
        }
        else
            m_isDragging = false;
    }
}

void CMyApplication::OnMotion(int x, int y)
{
    if (m_isDragging)
    {
        m_pictureX = x - m_dragOffsetX;
        m_pictureY = y - m_dragOffsetY;
        glutPostRedisplay();
    }
}