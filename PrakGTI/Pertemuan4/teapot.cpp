#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#include <GLUT/glut.h>

double rotAngle = 10;
double rotAngle1 = 10;

void init()
{
    glClearColor(0, 0, 0, 1);
    glEnable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(60, 1, 1, 1000);

    glMatrixMode(GL_MODELVIEW);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glLoadIdentity();

    gluLookAt(
        0.0, 2.0, 7.0,
        0.0, 0.0, 0.0,
        0.0, 0.0, 0.0);

    glPushMatrix();

    glRotated(rotAngle, 0, 1, 0);
    glRotated(rotAngle1, 1, 0, 0);

    glColor3f(1.0, 0.1, 0.1);

    glutSolidTeapot(1);

    glPopMatrix();

    glutSwapBuffers();
}

void keyboard(unsigned char k, int x, int y)
{
    switch (k)
    {
        case 'a':
            rotAngle += 5;
            break;

        case 'b':
            rotAngle -= 5;
            break;

        case 'y':
            rotAngle1 += 5;
            break;

        case 'l':
            rotAngle1 -= 5;
            break;

        case 'q':
            exit(0);
    }

    glutPostRedisplay();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_DEPTH | GLUT_RGB);

    glutInitWindowSize(800, 800);

    glutCreateWindow("GLUT Example");

    init();

    glutDisplayFunc(display);

    glutKeyboardFunc(keyboard);

    glutMainLoop();

    return 0;
}