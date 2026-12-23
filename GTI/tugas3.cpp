#include <GLut/glut.h>
#include <iostream>
using namespace std;

int u, v;

struct Point {
    float x;
    float y;
};

Point transform(Point p){
    Point r;
    r.x = p.x;
    r.y = v - p.y;   // transformasi y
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

    // transformasi
    A = transform(A);
    B = transform(B);
    C = transform(C);
    D = transform(D);
    P = transform(P);
    Q = transform(Q);

    glLineWidth(3);

    // persegi panjang
    glColor3f(1,0,0);
    glBegin(GL_LINE_LOOP);
        glVertex2f(A.x, A.y);
        glVertex2f(B.x, B.y);
        glVertex2f(C.x, C.y);
        glVertex2f(D.x, D.y);
    glEnd();

    // garis
    glColor3f(0,0,1);
    glBegin(GL_LINES);
        glVertex2f(P.x, P.y);
        glVertex2f(Q.x, Q.y);
    glEnd();

    glFlush();
}

void init(){
    glClearColor(1,1,1,1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0, u, v, 0);
}

int main(int argc, char** argv){

    cout << "Masukkan ukuran layar (u v): ";
    cin >> u >> v;

    cout << "\n=== Perbedaan Koordinat ===\n";
    cout << "Rumus transformasi:\n";
    cout << "x' = x\n";
    cout << "y' = v - y\n\n";

    cout << "Persegi Panjang:\n";
    cout << "A (5,0)  -> (" << 5 << "," << v-0  << ")\n";
    cout << "B (10,0) -> (" << 10 << "," << v-0 << ")\n";
    cout << "C (10,15)-> (" << 10 << "," << v-15 << ")\n";
    cout << "D (5,15) -> (" << 5 << "," << v-15 << ")\n";

    cout << "\nGaris:\n";
    cout << "P (20,0)  -> (" << 20 << "," << v-0  << ")\n";
    cout << "Q (20,20) -> (" << 20 << "," << v-20 << ")\n";

    cout << "\nKoordinat kiri bawah (foto) berubah menjadi kiri atas (layar).\n";

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(u, v);
    glutCreateWindow("Transformasi Koordinat");

    init();
    glutDisplayFunc(display);

    glutMainLoop();

    return 0;
}