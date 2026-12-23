#include <GLUT/glut.h>
#include <math.h>

float posisiSepeda = -1.0f;   
float rotasiRoda = 10.0f;     

//roda
void gambarLingkaran(float radius)
{
    glBegin(GL_LINE_LOOP);
    for(int i = 0; i < 100; i++)
    {
        float sudut = 2 * M_PI * i / 100;
        float x = radius * cos(sudut);
        float y = radius * sin(sudut);
        glVertex2f(x, y);
    }
    glEnd();
}

//rodaberputar, jari-jari
void gambarRoda()
{
    glPushMatrix();

    glRotatef(rotasiRoda, 0.0f, 0.0f, 1.0f);
    gambarLingkaran(0.2);

    // jari-jari roda
    glBegin(GL_LINES);
        glVertex2f(-0.2,0);
        glVertex2f(0.2,0);

        glVertex2f(0,-0.2);
        glVertex2f(0,0.2);
    glEnd();

    glPopMatrix();
}


void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glPushMatrix();

    //translasi sepeda
    glTranslatef(posisiSepeda, 0.0f, 0.0f);

    //roda blkg
    glPushMatrix();
        glTranslatef(-0.4, -0.2, 0);
        gambarRoda();
    glPopMatrix();

    //roda depan
    glPushMatrix();
        glTranslatef(0.4, -0.2, 0);
        gambarRoda();
    glPopMatrix();

    //rangka sepeda (segitiga)
    glBegin(GL_LINES);
        glVertex2f(-0.4,-0.2);
        glVertex2f(0,0.2);

        glVertex2f(0,0.2);
        glVertex2f(0.4,-0.2);

        glVertex2f(-0.4,-0.2);
        glVertex2f(0.4,-0.2);
    glEnd();

    glPopMatrix();

    glutSwapBuffers();
}


void update()
{
    posisiSepeda += 0.0012f;   //geser sepeda maju
    rotasiRoda -= 2.0f;        //roda muter

    if(posisiSepeda > 1.2f)
        posisiSepeda = -1.2f;

    glutPostRedisplay();
}

void init()
{
    glClearColor(1,1,1,1);
    glColor3f(0,0,0);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800,600);
    glutCreateWindow("Animasi Sepeda");

    init();

    glutDisplayFunc(display);
    glutIdleFunc(update);

    glutMainLoop();

    return 0;
}