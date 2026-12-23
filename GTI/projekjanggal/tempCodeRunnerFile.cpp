
#include <GLUT/glut.h>
#include <math.h>
#include <stdlib.h>

// --- VARIABEL KONTROL NAVIGASI ---
float angleYaw = 0.0f;
float anglePitch = 0.0f;
float rotationSpeed = 0.05f;

// Variabel Posisi Kamera
float camX = 0.0f;
float camY = 1.7f;     // Tinggi mata manusia
float camZ = 15.0f;    // Mundur 15 unit agar gedung terlihat
float moveSpeed = 0.5f;

// --- KONFIGURASI LINGKUNGAN ---
float floorLevel = -2.0f;
float wallLimit = 80.0f;

// 1. KAMERA
void updateCameraView() {
    // Hitung arah pandang berdasarkan Yaw (kiri-kanan) dan Pitch (atas-bawah)
    float lookX = camX + sin(angleYaw);
    float lookY = (camY + floorLevel) + anglePitch;
    float lookZ = camZ - cos(angleYaw);

    gluLookAt(camX, camY + floorLevel, camZ,
              lookX, lookY, lookZ,
              0.0f, 1.0f, 0.0f);
}

// 2. FUNGSI DASAR GEOMETRI
void setColor(float r, float g, float b) {
    GLfloat mat[] = { r, g, b, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, mat);
}

void drawBlock(float x, float y, float z, float w, float h, float d, float r, float g, float b) {
    glPushMatrix();
        glTranslatef(x, y + h / 2.0f, z);
        setColor(r, g, b);
        glScalef(w, h, d);
        glutSolidCube(1.0f);
    glPopMatrix();
}

// Silinder vertikal (untuk pilar)
void drawCylinder(float x, float y, float z, float radius, float height, float r, float g, float b) {
    glPushMatrix();
        glTranslatef(x, y, z);
        setColor(r, g, b);
        GLUquadric* q = gluNewQuadric();
        gluCylinder(q, radius, radius, height, 12, 1);
        gluDeleteQuadric(q);
    glPopMatrix();
}

// WARNA UTAMA
#define CR  0.93f, 0.87f, 0.60f
#define ROOF_R  0.82f, 0.35f, 0.35f
#define GRN  0.10f, 0.50f, 0.20f
#define PIL  0.95f, 0.90f, 0.65f
#define WHT  0.95f, 0.95f, 0.95f
#define DOR  0.30f, 0.18f, 0.08f
#define WIN  0.45f, 0.28f, 0.12f
#define FLR  0.75f, 0.75f, 0.78f
#define OVH  0.70f, 0.25f, 0.10f

// 3. KOMPONEN GEDUNG
void drawPillar(float x, float z, float baseY, float height) {
    drawBlock(x, baseY, z, 0.55f, height, 0.55f, PIL);
}

void drawWindow(float x, float y, float z, float facing) {
    if (facing == 0) {
        drawBlock(x, y, z, 1.0f, 1.2f, 0.05f, WIN);
        drawBlock(x, y + 0.5f, z, 0.85f, 0.85f, 0.06f, 0.75f, 0.88f, 0.95f);
    } else {
        drawBlock(x, y, z, 0.05f, 1.2f, 1.0f, WIN);
        drawBlock(x, y + 0.5f, z, 0.06f, 0.85f, 0.85f, 0.75f, 0.88f, 0.95f);
    }
}

void drawDoor(float x, float y, float z) {
    drawBlock(x, y, z, 0.9f, 2.4f, 0.06f, DOR);
    drawBlock(x + 0.3f, y + 1.0f, z, 0.06f, 0.06f, 0.10f, 0.7f, 0.6f, 0.1f);
}

void drawOverhang(float x, float y, float z, float w, float d) {
    drawBlock(x, y, z, w, 0.18f, d, OVH);
    drawBlock(x, y - 0.12f, z + d * 0.45f, w, 0.06f, d * 0.1f, OVH);
}

// 4. SATU LANTAI PENUH (3 Pintu per Lantai)
void drawFloor(float baseY, float bldW, float bldD, bool hasFrontArch) {
    float flH = 3.8f; 

    drawBlock(0, baseY, -bldD / 2.0f, bldW, flH, 0.25f, CR);
    drawBlock(-bldW / 2.0f, baseY, 0, 0.25f, flH, bldD, CR);
    drawBlock( bldW / 2.0f, baseY, 0, 0.25f, flH, bldD, CR);
    drawBlock(0, baseY, bldD / 2.0f, bldW, flH, 0.20f, CR);

    // TIGA PINTU PER LANTAI
    float doorPositions[3] = { -bldW / 3.0f, 0.0f, bldW / 3.0f };
    for (int i = 0; i < 3; i++) {
        drawDoor(doorPositions[i], baseY, bldD / 2.0f + 0.25f);
    }

    drawBlock(0, baseY + flH, 0, bldW + 0.3f, 0.2f, bldD + 0.3f, FLR);
    drawOverhang(0, baseY + flH - 0.4f, bldD / 2.0f + 1.0f, bldW + 1.0f, 1.8f);
    if (hasFrontArch) {
        drawBlock(0, baseY + flH - 0.5f, bldD / 2.0f + 0.15f, bldW, 0.5f, 0.3f, GRN);
    }
}

// 5. ATAP UTAMA 
void drawRoof(float baseY, float bldW, float bldD) {
    float roofH = 3.5f;
    int steps = 10;
    for (int i = 0; i < steps; i++) {
        float t = (float)i / steps;
        float w = bldW + 2.0f - t * (bldW + 2.0f - 0.5f);
        float d = bldD + 2.0f - t * (bldD + 2.0f - 0.5f);
        float y = baseY + t * roofH;
        float thick = roofH / steps + 0.05f;
        drawBlock(0, y, 0, w, thick, d, ROOF_R);
    }
    drawBlock(0, baseY + roofH, 0, 0.4f, 0.3f, bldD * 0.5f, WHT);
}

void drawTowerRoof(float x, float baseY, float z, float sz) {
    int steps = 8;
    for (int i = 0; i < steps; i++) {
        float t = (float)i / steps;
        float w = sz - t * (sz - 0.2f);
        float y = baseY + t * 2.0f;
        drawBlock(x, y, z, w, 0.25f, w, ROOF_R);
    }
}

// 6. MENARA KIRI 
void drawLeftTower(float baseY) {
    float tw = 6.0f, td = 8.0f;
    float tx = -13.0f, tz = 0.0f;
    float flH = 3.8f;
    for (int fl = 0; fl < 3; fl++) {
        float fy = baseY + fl * flH;
        drawBlock(tx, fy, tz, tw, flH, 0.25f, CR);
        drawBlock(tx, fy, tz - td / 2.0f, tw, flH, 0.25f, CR);
        drawBlock(tx - tw / 2.0f, fy, tz - td / 4.0f, 0.25f, flH, td / 2.0f, CR);
        drawBlock(tx + tw / 2.0f, fy, tz - td / 4.0f, 0.25f, flH, td / 2.0f, CR);
        drawBlock(tx, fy + flH, tz - td / 4.0f, tw + 0.3f, 0.2f, td / 2.0f + 0.3f, FLR);
        drawPillar(tx - tw / 2.0f + 0.3f, tz, fy, flH + 0.1f);
        drawPillar(tx + tw / 2.0f - 0.3f, tz, fy, flH + 0.1f);
        drawOverhang(tx, fy + flH - 0.4f, tz + 0.9f, tw + 0.5f, 1.5f);
        drawWindow(tx, fy + 1.0f, tz + 0.01f, 0);
    }
    drawTowerRoof(tx, baseY + 3 * flH, tz - td / 4.0f, tw + 1.5f);
}

// 7. POHON LOW-POLY
void drawLowPolyTree(float x, float z) {
    float trunkH = 1.8f;
    glPushMatrix();
        glTranslatef(x, floorLevel, z);
        glShadeModel(GL_SMOOTH);
        drawBlock(0, 0, 0, 0.35f, trunkH, 0.35f, 0.25f, 0.15f, 0.05f);
        glShadeModel(GL_FLAT);
        glPushMatrix();
            glTranslatef(0.0f, trunkH + 0.8f, 0.0f);
            setColor(0.05f, 0.42f, 0.10f);
            glScalef(1.4f, 1.4f, 1.4f);
            glutSolidIcosahedron();
        glPopMatrix();
    glPopMatrix();
    glShadeModel(GL_SMOOTH);
}

// 8. GEDUNG UTAMA
void drawBuilding() {
    float bldW = 22.0f;
    float bldD = 12.0f;
    float flH  = 3.8f;
    glPushMatrix();
        glTranslatef(0.0f, floorLevel, -18.0f);
        drawBlock(0, -0.02f, bldD / 2.0f + 1.0f, bldW + 2.0f, 0.25f, 4.0f, FLR);
        for (int fl = 0; fl < 3; fl++) {
            bool arch = (fl == 2);
            drawFloor(fl * flH, bldW, bldD, arch);
        }
        drawRoof(3 * flH, bldW, bldD);
    glPopMatrix();
    glPushMatrix();
        glTranslatef(0.0f, floorLevel, -18.0f);
        drawLeftTower(0.0f);
    glPopMatrix();
}

// 9. INIT & DISPLAY
void init() {
    glClearColor(0.55f, 0.82f, 0.99f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);
    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);
    GLfloat sun[] = { 1.5f, 2.0f, 1.0f, 0.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, sun);
    GLfloat diffuse[] = { 1.0f, 0.98f, 0.92f, 1.0f };
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    GLfloat ambient[] = { 0.55f, 0.55f, 0.55f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambient);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    updateCameraView();
    GLfloat mat_grass[] = { 0.15f, 0.50f, 0.15f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, mat_grass);
    glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(-wallLimit, floorLevel,  wallLimit);
        glVertex3f( wallLimit, floorLevel,  wallLimit);
        glVertex3f( wallLimit, floorLevel, -wallLimit);
        glVertex3f(-wallLimit, floorLevel, -wallLimit);
    glEnd();
    drawBlock(0, floorLevel + 0.01f, 5.0f, 12.0f, 0.05f, 20.0f, 0.3f, 0.3f, 0.32f);
    drawBuilding();
    drawLowPolyTree(-18.0f, -10.0f);
    drawLowPolyTree( 20.0f, -10.0f);
    drawLowPolyTree( 0.0f, -40.0f);
    glutSwapBuffers();
}

// 10. INPUT KEYBOARD
void keyboard(unsigned char key, int x, int y) {
    float limit = 1.2f;
    float forwardX = sin(angleYaw) * moveSpeed;
    float forwardZ = cos(angleYaw) * moveSpeed;
    float sideX = cos(angleYaw) * moveSpeed;
    float sideZ = sin(angleYaw) * moveSpeed;

    switch (key) {
        // MAJU MUNDUR KIRI KANAN
        case 'w': case 'W': camX += forwardX; camZ -= forwardZ; break;
        case 's': case 'S': camX -= forwardX; camZ += forwardZ; break;
        case 'a': case 'A': camX -= sideX;    camZ -= sideZ;    break;
        case 'd': case 'D': camX += sideX;    camZ += sideZ;    break;
        
        // ROTASI
        case 'q': case 'Q': angleYaw -= rotationSpeed; break;
        case 'e': case 'E': angleYaw += rotationSpeed; break;
        case 'r': case 'R': if (anglePitch < limit) anglePitch += rotationSpeed; break;
        case 'f': case 'F': if (anglePitch > -limit) anglePitch -= rotationSpeed; break;

        case 27: exit(0); break;
    }
    glutPostRedisplay();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0f, (float)w / h, 0.1f, 400.0f);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1280, 720);
    glutCreateWindow("Tugas GTI - Navigasi");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}
