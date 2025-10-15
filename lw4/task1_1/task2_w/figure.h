#pragma once
#define _USE_MATH_DEFINES
#include <GL/glut.h>
#include <tchar.h>
#include <math.h>

class Figure
{
public:
	Figure(float size = 1)
	{
		m_size = size;
	};

	void Draw()
	{
		static const float vertices[12][3] =
		{
			{-0.4, -0.5, 0.4},
			{0.4, -0.5, 0.4},
			{0.4, -0.5, -0.4},
			{-0.4, -0.5, -0.4},


			{0, 0, 0.707},
			{0.707, 0, 0},
			{0, 0, -0.707},
			{-0.707, 0, 0},

			{-0.4, 0.5, 0.4},
			{0.4, 0.5, 0.4},
			{0.4, 0.5, -0.4},
			{-0.4, 0.5, -0.4},
		};

		static const unsigned char triangleFaces[8][3] =
		{
			{0, 1, 4},
			{1, 2, 5},
			{2, 3, 6},
			{3, 0, 7},
			{4, 9, 8},
			{5, 10, 9},
			{6, 11, 10},
			{7, 8, 11}
		};

		static const unsigned char squareFaces[6][4] =
		{
			{0, 3, 2, 1},
			{0, 4, 8, 7},
			{1, 5, 9, 4},
			{2, 6, 10, 5},
			{3, 7, 11, 6},
			{8, 9, 10, 11}
		};

		/*static const unsigned char lines[24][2] =
		{
			{0, 1},
			{1, 2},
			{2 , 3},
			{0, 4},
			{1, 4},
			{,},
			{,},
			{,},
			{,},
			{,},
			{,},
			{,},
			{,},
			{,},
			{,},
			{,},
			{,},
			{,},
			{,},
			{,},
			{,},
			{,},
			{,},
			{,},
		};*/

		static size_t const triangleFaceCount = sizeof(triangleFaces) / sizeof(*triangleFaces);
		static size_t const squareFaceCount = sizeof(squareFaces) / sizeof(*squareFaces);
		//static size_t const linesCount = sizeof(lines) / sizeof(*lines);

		glPushMatrix();
		glScalef(m_size * 0.5f, m_size * 0.5f, m_size * 0.5f);

		glBegin(GL_TRIANGLES);
		{
			for (size_t face = 0; face < triangleFaceCount; ++face)
			{
				glColor4ub(255, 0, 0, 255);
				for (size_t i = 0; i < 3; i++)
				{
					size_t vertexIndex = triangleFaces[face][i];
					glVertex3fv(vertices[vertexIndex]);
				}
			}
		}
		glEnd();

		glBegin(GL_QUADS);
		{
			for (size_t face = 0; face < squareFaceCount; ++face)
			{
				glColor4ub(0, 255, 0, 255);

				for (size_t i = 0; i < 4; i++)
				{
					size_t vertexIndex = squareFaces[face][i];
					glVertex3fv(vertices[vertexIndex]);
				}
			}
		}
		glEnd();

		//glBegin(GL_LINES);
		//{
		//	glColor4ub(0, 0, 0, 0);

		//	for (size_t i = 0; i < linesCount; ++i)
		//	{
		//		size_t vertexIndex1 = lines[i][0];
		//		size_t vertexIndex2 = lines[i][1];

		//		glVertex3fv(vertices[vertexIndex1]);
		//		glVertex3fv(vertices[vertexIndex2]);
		//	}
		//}
		//glEnd();

		glPopMatrix();
	};
private:
	float m_size;
};