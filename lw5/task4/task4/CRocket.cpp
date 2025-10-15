#include "CRocket.h"
#include <cmath>

void CRocket::Draw(const glm::vec3& pos)
{
    m_position = pos;

    glPushMatrix();
    glTranslatef(m_position.x, m_position.y, m_position.z);

    DrawBody();
    DrawNozzles();
    DrawNose();

    glPopMatrix();
}

void CRocket::DrawBody()
{
    GLUquadric* quadric = gluNewQuadric();
    gluQuadricDrawStyle(quadric, GLU_FILL);
    gluQuadricTexture(quadric, GL_TRUE);
    //glColor3f(0.8, 0.8, 0.8);
    if (!m_bodyTexture)
    {
        CTextureLoader loader;
        m_bodyTexture.Attach(loader.LoadTexture2D(m_bodyTextureName));
    }
    glEnable(GL_TEXTURE_2D);
    m_bodyTexture.Bind();

    gluCylinder(quadric, m_radius, m_radius, m_height * 0.8, 32, 1);
    gluDeleteQuadric(quadric);
}

void CRocket::DrawNose()
{
    GLUquadric* quadric = gluNewQuadric();
    gluQuadricTexture(quadric, GL_TRUE);
    //glColor3f(1.0f, 0.0f, 0.0f);
    if (!m_noseTexture)
    {
        CTextureLoader loader;
        m_noseTexture.Attach(loader.LoadTexture2D(m_noseTextureName));
    }
    glEnable(GL_TEXTURE_2D);
    m_noseTexture.Bind();

    glTranslatef(0, 0, m_height * 0.8);
    gluCylinder(quadric, m_radius, 0.0, m_height * 0.2, 32, 1);
    gluDeleteQuadric(quadric);
}

void CRocket::DrawNozzles()
{
    GLUquadric* quadric = gluNewQuadric();
    gluQuadricTexture(quadric, GL_TRUE);
    //glColor3f(0.3, 0.3, 0.3);
    if (!m_nozzleTexture)
    {
        CTextureLoader loader;
        m_nozzleTexture.Attach(loader.LoadTexture2D(m_nozzleTextureName));
    }
    glEnable(GL_TEXTURE_2D);
    m_nozzleTexture.Bind();

    for (int i = 0; i < 4; i++)
    {
        glPushMatrix();

        glRotatef(i * 90.0, 0, 0, 1);
        glTranslatef(m_radius, 0, -m_nozzleLength * 0.1);

        gluCylinder(quadric,
            m_nozzleRadius,
            m_nozzleRadius * 0.7,
            m_nozzleLength * 0.6,
            16, 1);

        glTranslatef(0, 0, m_nozzleLength * 0.6);

        gluCylinder(quadric,
            m_nozzleRadius * 0.7,
            m_nozzleRadius * 0,
            m_nozzleLength * 0.4,
            16, 1);

        glPopMatrix();
    }
    gluDeleteQuadric(quadric);
}