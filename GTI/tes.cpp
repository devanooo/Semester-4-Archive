#include <GLUT/glut.h>
#include <iostream>
using namespace std;

float u, v;

float m = 20;
float n = 30;

struct Point{
    float x;
    float y;
};

Point transform(Point p){

    Point r;

    float x1 = (u/m) * p.x;
    float y1 = (v/n) * p.y;

    r.x = x1;
    r.y = v - y1;

    return r;
}

void display(){

    glClear(GL_COLOR_BUFFER_BIT);

    Point A = {5,0};
    Point B = {10,0};
    Point C = {10,15};
    Point D = {5,15};

    Point P = {20,0};
    Point Q = {20,20};

    A = transform(A);
    B = transform(B);
    C = transform(C);
    D = transform(D);
    P = transform(P);
    Q = transform(Q);

    glLineWidth(3);

    glColor3f(1,0,0);
    glBegin(GL_LINE_LOOP);
        glVertex2f(A.x,A.y);
        glVertex2f(B.x,B.y);
        glVertex2f(C.x,C.y);
        glVertex2f(D.x,D.y);
    glEnd();

    glColor3f(0,0,1);
    glBegin(GL_LINES);
        glVertex2f(P.x,P.y);
        glVertex2f(Q.x,Q.y);
    glEnd();

    glFlush();
}

void init(){

    glClearColor(1,1,1,1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0,u,v,0);
}

int main(int argc,char** argv){

    cout<<"Masukkan ukuran layar (u v): ";
    cin>>u>>v;

    Point A = {5,0};
    Point B = {10,0};
    Point C = {10,15};
    Point D = {5,15};
    Point P = {20,0};
    Point Q = {20,20};


    Point A1 = transform(A);
    Point B1 = transform(B);
    Point C1 = transform(C);
    Point D1 = transform(D);
    Point P1 = transform(P);
    Point Q1 = transform(Q);

    cout<<"\n=== BEFORE -> AFTER ===\n";

    cout<<"A ("<<A.x<<","<<A.y<<") -> ("<<A1.x<<","<<A1.y<<")\n";
    cout<<"B ("<<B.x<<","<<B.y<<") -> ("<<B1.x<<","<<B1.y<<")\n";
    cout<<"C ("<<C.x<<","<<C.y<<") -> ("<<C1.x<<","<<C1.y<<")\n";
    cout<<"D ("<<D.x<<","<<D.y<<") -> ("<<D1.x<<","<<D1.y<<")\n";

    cout<<"\n";

    cout<<"P ("<<P.x<<","<<P.y<<") -> ("<<P1.x<<","<<P1.y<<")\n";
    cout<<"Q ("<<Q.x<<","<<Q.y<<") -> ("<<Q1.x<<","<<Q1.y<<")\n";

    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_SINGLE|GLUT_RGB);
    glutInitWindowSize(u,v);
    glutCreateWindow("Transformasi Koordinat");

    init();
    glutDisplayFunc(display);

    glutMainLoop();

}