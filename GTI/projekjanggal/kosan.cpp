
#include <GLUT/glut.h>
#include <cmath>
#include <vector>
#include <cstdlib>

// ==========================================
// DATA STRUCTURE & GLOBAL STATE
// ==========================================
bool keys[256];

float playerX     = 33.0f;
float playerY     = 0.8f;
float playerZ     = 2.0f;
float playerSpeed = 0.12f;
float pRadius     = 0.25f;

const float FLOOR_HEIGHT = 5.0f;
const int   NUM_FLOORS   = 3;

struct BoundingBox {
    float xMin, xMax, zMin, zMax, yMin, yMax;
};
std::vector<BoundingBox> colliders;

// ==========================================
// MATERIALS
// ==========================================

// Set material property 
void setMaterial(float r, float g, float b, float a,
                 float specR = 0.2f, float specG = 0.2f, float specB = 0.2f,
                 float shininess = 16.0f) {
    GLfloat diff[]  = { r,     g,     b,     a };
    GLfloat amb[]   = { r*0.3f, g*0.3f, b*0.3f, a };
    GLfloat spec[]  = { specR, specG, specB, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,   diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,   amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR,  spec);
    glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, shininess);
    glColor4f(r, g, b, a); 
}

// --- HORROR PALETTE ---
// Concrete / dinding
void matConcrete() { 
	setMaterial(0.22f, 0.23f, 0.20f, 1.0f, 0.08f,0.10f,0.08f,  4.0f); 
}
// Lantai
void matFloor() { 
	setMaterial(0.18f, 0.17f, 0.16f, 1.0f, 0.12f,0.12f,0.10f,  8.0f); 
}
// Plafon
void matCeiling() { 
	setMaterial(0.12f, 0.12f, 0.11f, 1.0f, 0.05f,0.05f,0.05f,  2.0f); 
}
// Tiang / pilar
void matPillar() { 
	setMaterial(0.15f, 0.15f, 0.14f, 1.0f, 0.10f,0.10f,0.10f,  6.0f); 
}
// Tangga
void matStair() { 
	setMaterial(0.20f, 0.18f, 0.16f, 1.0f, 0.15f,0.12f,0.10f, 12.0f); 
}
// Pintu kayu
void matDoor() { 
	setMaterial(0.18f, 0.10f, 0.06f, 1.0f, 0.15f,0.08f,0.05f, 16.0f); 
}
// Handle pintu
void matHandle() { 
	setMaterial(0.35f, 0.22f, 0.10f, 1.0f, 0.30f,0.18f,0.08f, 32.0f); 
}
// Batang pohon
void matTrunk() { 
	setMaterial(0.14f, 0.10f, 0.07f, 1.0f, 0.05f,0.05f,0.05f,  2.0f); 
}
// Daun pohon
void matLeaf() { 
	setMaterial(0.10f, 0.16f, 0.08f, 1.0f, 0.05f,0.08f,0.05f,  2.0f); 
}
// Pemain
void matPlayer() { 
	setMaterial(0.55f, 0.05f, 0.05f, 1.0f, 0.40f,0.10f,0.10f, 48.0f); 
}
// Tanah
void matGround() {
	setMaterial(0.10f, 0.10f, 0.09f, 1.0f, 0.03f,0.03f,0.03f,  2.0f); 
}

// ==========================================
// SETUP LIGHTING
// ==========================================

void setupLighting() {
    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);

    // --- Cahaya 0: Bulan  ---
    GLfloat moon_pos[]  = { 0.4f, 1.0f, 0.3f, 0.0f };
    GLfloat moon_diff[] = { 0.28f, 0.32f, 0.42f, 1.0f }; // biru pucat, lebih terang
    GLfloat moon_spec[] = { 0.18f, 0.20f, 0.28f, 1.0f };
    GLfloat moon_amb[]  = { 0.0f,  0.0f,  0.0f,  1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, moon_pos);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  moon_diff);
    glLightfv(GL_LIGHT0, GL_SPECULAR, moon_spec);
    glLightfv(GL_LIGHT0, GL_AMBIENT,  moon_amb);
    glEnable(GL_LIGHT0);

    // --- Cahaya 1: Pantulan Ground  ---
    GLfloat gnd_pos[]  = { 0.0f, -1.0f, 0.0f, 0.0f };
    GLfloat gnd_diff[] = { 0.12f, 0.05f, 0.04f, 1.0f };
    GLfloat gnd_spec[] = { 0.0f,  0.0f,  0.0f,  1.0f };
    GLfloat gnd_amb[]  = { 0.0f,  0.0f,  0.0f,  1.0f };
    glLightfv(GL_LIGHT1, GL_POSITION, gnd_pos);
    glLightfv(GL_LIGHT1, GL_DIFFUSE,  gnd_diff);
    glLightfv(GL_LIGHT1, GL_SPECULAR, gnd_spec);
    glLightfv(GL_LIGHT1, GL_AMBIENT,  gnd_amb);
    glEnable(GL_LIGHT1);

    // --- Global ambient ---
    GLfloat global_amb[] = { 0.10f, 0.10f, 0.13f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, global_amb);
    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);

    // --- Cahaya 2 ... : Lampu flickering di koridor ---
    GLenum ptLights[] = { GL_LIGHT2, GL_LIGHT3, GL_LIGHT4 };
    for (int f = 0; f < NUM_FLOORS; f++) {
        float fy = f * FLOOR_HEIGHT + 3.5f;
        GLfloat pt_pos[]  = { 28.0f, fy, 6.5f, 1.0f };
        GLfloat pt_diff[] = { 0.75f, 0.68f, 0.35f, 1.0f }; // kuning lebih terang
        GLfloat pt_spec[] = { 0.30f, 0.25f, 0.10f, 1.0f };
        GLfloat pt_amb[]  = { 0.0f,  0.0f,  0.0f,  1.0f };
        glLightfv(ptLights[f], GL_POSITION, pt_pos);
        glLightfv(ptLights[f], GL_DIFFUSE,  pt_diff);
        glLightfv(ptLights[f], GL_SPECULAR, pt_spec);
        glLightfv(ptLights[f], GL_AMBIENT,  pt_amb);
        glLightf (ptLights[f], GL_CONSTANT_ATTENUATION,  0.7f);
        glLightf (ptLights[f], GL_LINEAR_ATTENUATION,    0.08f);
        glLightf (ptLights[f], GL_QUADRATIC_ATTENUATION, 0.010f);
        glEnable (ptLights[f]);
    }
}

// Setel ulang posisi light yang world-space setiap frame (setelah glLoadIdentity)
void updateLightPositions() {
    GLfloat moon_pos[] = { 0.4f, 1.0f, 0.3f, 0.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, moon_pos);
    GLfloat gnd_pos[] = { 0.0f, -1.0f, 0.0f, 0.0f };
    glLightfv(GL_LIGHT1, GL_POSITION, gnd_pos);

    GLenum ptLights[] = { GL_LIGHT2, GL_LIGHT3, GL_LIGHT4 };
    for (int f = 0; f < NUM_FLOORS; f++) {
        float fy = f * FLOOR_HEIGHT + 3.5f;
        GLfloat pt_pos[] = { 28.0f, fy, 6.5f, 1.0f };
        glLightfv(ptLights[f], GL_POSITION, pt_pos);
    }
}

float flickerTimer = 0.0f;
float flickerIntensity = 1.0f;



void registerCollider(float x, float z, float w, float d,
                      float yMin = -1000.0f, float yMax = 1000.0f) {
    BoundingBox b;
    b.xMin = x;      b.xMax = x + w;
    b.zMin = z - d;  b.zMax = z;
    b.yMin = yMin;   b.yMax = yMax;
    colliders.push_back(b);
}

void handleStairs() {
    bool inX1   = (playerX >= 32.0f && playerX <= 34.0f);
    bool inX2   = (playerX >  34.0f && playerX <= 36.0f);
    bool inXall = (playerX >= 32.0f && playerX <= 36.0f);
    bool inZs   = (playerZ <= -1.0f && playerZ >= -4.6f);
    bool inZb   = (playerZ <  -4.6f && playerZ >= -6.6f);

    bool  inStair = false;
    float targetY = playerY;

    for (int f = 0; f < NUM_FLOORS; f++) {
        float base   = f * FLOOR_HEIGHT;
        float yStart = base + 0.8f;
        float yBord  = base + 3.2f;
        float yEnd   = base + FLOOR_HEIGHT + 0.8f;

        if (inX1 && inZs &&
            playerY >= yStart - 0.4f && playerY <= yBord + 0.4f) {
            float t = (-1.0f - playerZ) / 3.6f;
            targetY = yStart + t * (yBord - yStart);
            inStair = true; break;
        }
        if (inXall && inZb &&
            playerY >= yBord - 0.4f && playerY <= yBord + 0.4f) {
            targetY = yBord;
            inStair = true; break;
        }
        if (f < NUM_FLOORS - 1 &&
            inX2 && inZs &&
            playerY >= yBord - 0.4f && playerY <= yEnd + 0.4f) {
            float t = (playerZ - (-4.6f)) / 3.6f;
            targetY = yBord + t * (yEnd - yBord);
            inStair = true; break;
        }
    }

    if (inStair) {
        playerY = targetY;
    } else {
        if (playerZ > -1.0f) {
            float bestY = 0.8f;
            for (int f = NUM_FLOORS - 1; f >= 0; f--) {
                float fy = f * FLOOR_HEIGHT + 0.8f;
                if (playerY >= fy - 0.3f) { bestY = fy; break; }
            }
            playerY = bestY;
        }
    }
}

void buildPhysicalWorld() {
    colliders.clear();
    for (int f = 0; f < NUM_FLOORS; f++) {
        float yBot = f * FLOOR_HEIGHT;
        float yTop = yBot + FLOOR_HEIGHT;

        registerCollider(0.0f,  3.9f, 56.0f, 0.2f, yBot, yTop);
        registerCollider(0.0f, -9.8f, 56.0f, 0.2f, yBot, yTop);

        for (int i = 0; i < 4; i++) {
            float sx = i * 8.0f;
            registerCollider(sx, 0.0f, 0.2f, 10.0f, yBot, yTop);
            if (i % 2 == 0) {
                registerCollider(sx,        0.0f, 1.0f, 0.2f, yBot, yTop);
                registerCollider(sx + 3.0f, 0.0f, 5.0f, 0.2f, yBot, yTop);
            } else {
                registerCollider(sx,        0.0f, 5.0f, 0.2f, yBot, yTop);
                registerCollider(sx + 7.0f, 0.0f, 1.0f, 0.2f, yBot, yTop);
            }
        }

        for (int i = 5; i <= 6; i++) {
            float sx = (i - 1) * 8.0f + 8.0f;
            registerCollider(sx, 0.0f, 0.2f, 10.0f, yBot, yTop);
            if (i == 5) {
                registerCollider(sx,        0.0f, 1.0f, 0.2f, yBot, yTop);
                registerCollider(sx + 3.0f, 0.0f, 5.0f, 0.2f, yBot, yTop);
            } else {
                registerCollider(sx,        0.0f, 5.0f, 0.2f, yBot, yTop);
                registerCollider(sx + 7.0f, 0.0f, 1.0f, 0.2f, yBot, yTop);
            }
        }
    }
}

bool checkCollision(float nextX, float nextZ) {
    for (size_t i = 0; i < colliders.size(); i++) {
        const BoundingBox& b = colliders[i];
        if (playerY + 1.6f < b.yMin || playerY > b.yMax) continue;
        if (nextX + pRadius > b.xMin && nextX - pRadius < b.xMax &&
            nextZ + pRadius > b.zMin && nextZ - pRadius < b.zMax)
            return true;
    }
    return false;
}

// ==========================================
// RENDERING HELPERS
// ==========================================

// drawBlock 
void drawBlock(float w, float h, float d) {
    glPushMatrix();
        glTranslatef(w / 2.0f, h / 2.0f, -d / 2.0f);
        glScalef(w, h, d);
        glutSolidCube(1.0);
    glPopMatrix();
}

// Wireframe outline 
void drawBlockOutline(float w, float h, float d, float alpha = 1.0f) {
    glDisable(GL_LIGHTING);
    glColor4f(0, 0, 0, alpha * 0.35f);
    glPushMatrix();
        glTranslatef(w / 2.0f, h / 2.0f, -d / 2.0f);
        glScalef(w, h, d);
        glutWireCube(1.002);
    glPopMatrix();
    glEnable(GL_LIGHTING);
}

// Gambar ground plane berkotak
void drawGround() {
    matGround();
    // Panel tanah besar
    glPushMatrix();
        glTranslatef(-10.0f, 0.0f, -30.0f);
        drawBlock(80.0f, 0.05f, 60.0f);
    glPopMatrix();

    // Garis grid tipis 
    glDisable(GL_LIGHTING);
    glBegin(GL_LINES);
    glColor3f(0.35f, 0.35f, 0.38f);
    for (int i = -10; i <= 70; i++) {
        glVertex3f((float)i, 0.06f, -30); glVertex3f((float)i, 0.06f, 30);
        glVertex3f(-10, 0.06f, (float)i); glVertex3f(70, 0.06f, (float)i);
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

// ==========================================
// POHON
// ==========================================

// Gambar pohon (1 pohon)
void drawTree(float x, float z, float trunkH = 2.5f, float crownR = 1.4f) {
    glPushMatrix();
    glTranslatef(x, 0, z);

    // Batang
    matTrunk();
    glPushMatrix();
        glTranslatef(0, 0, 0);
        glScalef(0.22f, trunkH, 0.22f);
        glTranslatef(0, 0.5f, 0);
        glutSolidCube(1.0);
    glPopMatrix();

    // Daun
    matLeaf();
    for (int layer = 0; layer < 3; layer++) {
        float ly = trunkH * 0.6f + layer * (crownR * 0.55f);
        float lr = crownR * (1.0f - layer * 0.22f);
        glPushMatrix();
            glTranslatef(0, ly, 0);
            glutSolidSphere(lr, 10, 8);
        glPopMatrix();
    }

    glPopMatrix();
}

// Deretan pohon
void drawTrees() {
    // Pohon berjejer tiap 8 unit X di sisi depan koridor
    float treeZ_front =  10.0f;  // baris depan
    float treeZ_back  =   8.0f;  // baris belakang 

    for (int i = 0; i < 8; i++) {
        float tx = 2.0f + i * 7.0f;
        // Hindari area tangga (X=32..36) dan pintu utama
        bool nearStair = (tx > 30.0f && tx < 38.0f);
        float h    = 2.2f + 0.4f * (i % 3);
        float cr   = 1.2f + 0.25f * (i % 2);
        if (!nearStair) {
            drawTree(tx, treeZ_front, h, cr);
        }
        // Baris kedua, digeser sedikit
        float tx2 = 4.0f + i * 7.0f;
        bool nearStair2 = (tx2 > 30.5f && tx2 < 37.5f);
        if (!nearStair2) {
            drawTree(tx2, treeZ_back, h * 0.85f, cr * 0.9f);
        }
    }

    // Pohon sisi kiri dan kanan bangunan
    for (int i = 0; i < 4; i++) {
        float tz = -3.0f - i * 2.5f;
        drawTree(-3.0f, tz, 2.5f + i * 0.3f, 1.3f);
        drawTree(58.0f, tz, 2.5f + i * 0.2f, 1.2f);
    }
}

// ==========================================
// MODULE BANGUNAN
// ==========================================

void drawCorridorInterior(float width, float depth) {
    matFloor();   drawBlock(width, 0.05f, depth);
    glPushMatrix();
        glTranslatef(0, 4.0f, 0);
        matFloor();   drawBlock(width, 0.05f, depth);
        glTranslatef(0, 0.05f, 0);
        matConcrete(); drawBlock(width, 0.95f, depth);
    glPopMatrix();
}

void drawCorridorFront(float width, float floorY) {
    bool  on    = (playerY >= floorY && playerY < floorY + 4.0f);
    float alpha = on ? 0.35f : 1.0f;

    if (alpha < 1.0f) {
        glDepthMask(GL_FALSE);
        glDisable(GL_LIGHTING);
    }

    // Balok depan bawah
    glPushMatrix();
        glTranslatef(0.0f, 0.0f, -0.1f);
        if (alpha < 1.0f) glColor4f(0.6f, 0.6f, 0.6f, alpha);
        else { matConcrete(); }
        drawBlock(width, 1.0f, 0.2f);
    glPopMatrix();

    const float SEGMENT  = 8.0f;
    const float PILLAR_W = 0.4f;
    int jumlahSegmen = (int)(width / SEGMENT);

    // Tiang kiri
    glPushMatrix();
        if (alpha < 1.0f) glColor4f(0.5f, 0.5f, 0.5f, alpha);
        else matPillar();
        drawBlock(PILLAR_W, 4.0f, 0.4f);
    glPopMatrix();

    // Tiang tengah
    for (int i = 1; i < jumlahSegmen; i++) {
        float x = i * SEGMENT - (PILLAR_W / 2.0f);
        glPushMatrix();
            glTranslatef(x, 0.0f, 0.0f);
            if (alpha < 1.0f) glColor4f(0.5f, 0.5f, 0.5f, alpha);
            else matPillar();
            drawBlock(PILLAR_W, 4.0f, 0.4f);
        glPopMatrix();
    }

    // Tiang kanan
    glPushMatrix();
        glTranslatef(width - PILLAR_W, 0.0f, 0.0f);
        if (alpha < 1.0f) glColor4f(0.5f, 0.5f, 0.5f, alpha);
        else matPillar();
        drawBlock(PILLAR_W, 4.0f, 0.4f);
    glPopMatrix();

    if (alpha < 1.0f) {
        glEnable(GL_LIGHTING);
        glDepthMask(GL_TRUE);
    }
}

void drawRoomInterior(float width, float depth) {
    matFloor();   drawBlock(width, 0.05f, depth);
    glPushMatrix();
        glTranslatef(0, 0, -depth);
        matConcrete(); drawBlock(width, 4.0f, 0.2f);
    glPopMatrix();
    matPillar();
    drawBlock(0.2f, 4.0f, depth);
    glPushMatrix();
        glTranslatef(width - 0.2f, 0, 0);
        drawBlock(0.2f, 4.0f, depth);
    glPopMatrix();
    glPushMatrix();
        glTranslatef(0, 4.0f, 0);
        matFloor();    drawBlock(width, 0.05f, depth);
        glTranslatef(0, 0.05f, 0);
        matConcrete(); drawBlock(width, 0.95f, depth);
    glPopMatrix();
}

void drawStairArea(float width, float depth, bool isLastFloor) {
    if (isLastFloor) {
    	glPushMatrix();
            glTranslatef(4, 0, 0);
        	matFloor();    drawBlock(width, 0.05f, depth);
        glPopMatrix();
        matPillar();   drawBlock(0.2f, 4.0f, depth);
        glPushMatrix();
            glTranslatef(width - 0.2f, 0, 0);
            drawBlock(0.2f, 4.0f, depth);
        glPopMatrix();
        glPushMatrix();
            glTranslatef(0, 0, -depth);
            matConcrete(); drawBlock(width, 4.0f, 0.2f);
        glPopMatrix();
        glPushMatrix();
            glTranslatef(0, 4.0f, 0);
            matFloor();    drawBlock(width, 0.05f, depth);
            glTranslatef(0, 0.05f, 0);
            matConcrete(); drawBlock(width, 0.95f, depth);
        glPopMatrix();
        
        matFloor(); drawBlock(4.0f, 0.05f, 1.0f);
        
        glPushMatrix();
	        glTranslatef(0, -10.0f, 0);
	        matFloor(); drawBlock(width, 0.05f, depth);
        glPopMatrix();
        return;
    }

	glPushMatrix();
            glTranslatef(4, 0, 0);
        	matFloor();    drawBlock(width, 0.05f, depth);
        glPopMatrix();
    

    glPushMatrix();
        glTranslatef(0, 0, -depth);
        matConcrete(); drawBlock(width, FLOOR_HEIGHT, 0.2f);
    glPopMatrix();

    // Flight naik
    for (int i = 0; i < 12; i++) {
        glPushMatrix();
            glTranslatef(0.0f, (float)i * 0.2f, -1.0f - (float)i * 0.3f);
            matStair(); drawBlock(2.0f, 0.2f, 0.3f);
        glPopMatrix();
    }

    // Bordes
    glPushMatrix();
        glTranslatef(0.0f, 2.4f, -4.6f);
        matStair(); drawBlock(4.0f, 0.2f, 2.0f);
    glPopMatrix();

    // Sisi kanan (X=0..4)
    matFloor(); drawBlock(4.0f, 0.05f, 1.0f);

    glPushMatrix();
        glTranslatef(0.0f, FLOOR_HEIGHT, -6.0f);
        matFloor(); drawBlock(4.0f, 0.05f, depth - 6.0f);
    glPopMatrix();
}

void drawStairDown() {
    for (int i = 0; i < 12; i++) {
        glPushMatrix();
            glTranslatef(2.0f, -(float)(i + 1) * 0.2f, -1.0f - (float)i * 0.3f);
            matStair(); drawBlock(2.0f, 0.2f, 0.3f);
        glPopMatrix();
    }
}

void drawDoubleDoor(float alpha) {
    if (alpha < 1.0f) {
        glDisable(GL_LIGHTING);
        glPushMatrix();
            glTranslatef(0.02f, 0, -0.05f);
            glColor4f(0.45f, 0.28f, 0.15f, alpha);
            drawBlock(1.0f, 2.5f, 0.1f);
            glTranslatef(0.85f, 1.0f, 0.02f);
            glColor4f(0.8f, 0.8f, 0.78f, alpha);
            drawBlock(0.05f, 0.4f, 0.05f);
        glPopMatrix();
        glPushMatrix();
            glTranslatef(1.03f, 0, -0.05f);
            glColor4f(0.45f, 0.28f, 0.15f, alpha);
            drawBlock(1.0f, 2.5f, 0.1f);
            glTranslatef(0.1f, 1.0f, 0.02f);
            glColor4f(0.8f, 0.8f, 0.78f, alpha);
            drawBlock(0.05f, 0.4f, 0.05f);
        glPopMatrix();
        glEnable(GL_LIGHTING);
    } else {
        glPushMatrix();
            glTranslatef(0.02f, 0, -0.05f);
            matDoor();   drawBlock(1.0f, 2.5f, 0.1f);
            glTranslatef(0.85f, 1.0f, 0.02f);
            matHandle(); drawBlock(0.05f, 0.4f, 0.05f);
        glPopMatrix();
        glPushMatrix();
            glTranslatef(1.03f, 0, -0.05f);
            matDoor();   drawBlock(1.0f, 2.5f, 0.1f);
            glTranslatef(0.1f, 1.0f, 0.02f);
            matHandle(); drawBlock(0.05f, 0.4f, 0.05f);
        glPopMatrix();
    }
}

void drawFrontWall(float width, float depth, float startX, bool isFlipped,
                   float floorY) {
    bool  insideZ   = (playerZ < 0.5f);
    bool  insideX   = (playerX >= startX && playerX <= startX + width);
    bool  sameFloor = (playerY >= floorY && playerY < floorY + FLOOR_HEIGHT);
    float alpha     = (insideZ && insideX && sameFloor) ? 0.35f : 1.0f;

    if (alpha < 1.0f) {
        glDepthMask(GL_FALSE);
        glDisable(GL_LIGHTING);
    }

    float doorX = isFlipped ? 5.0f : 1.0f;

    if (alpha < 1.0f) {
        glColor4f(0.7f, 0.7f, 0.65f, alpha);
        drawBlock(doorX, 4.0f, 0.2f);
        glPushMatrix();
            glTranslatef(doorX + 2.0f, 0, 0);
            drawBlock(width - (doorX + 2.0f), 4.0f, 0.2f);
        glPopMatrix();
        glPushMatrix();
            glTranslatef(doorX, 2.5f, 0);
            drawBlock(2.0f, 1.5f, 0.2f);
        glPopMatrix();
    } else {
        matConcrete(); drawBlock(doorX, 4.0f, 0.2f);
        glPushMatrix();
            glTranslatef(doorX + 2.0f, 0, 0);
            matConcrete(); drawBlock(width - (doorX + 2.0f), 4.0f, 0.2f);
        glPopMatrix();
        glPushMatrix();
            glTranslatef(doorX, 2.5f, 0);
            matConcrete(); drawBlock(2.0f, 1.5f, 0.2f);
        glPopMatrix();
    }

    if (alpha < 1.0f) {
        glEnable(GL_LIGHTING);
        glDepthMask(GL_TRUE);
    }

    glPushMatrix();
        glTranslatef(doorX, 0, 0);
        drawDoubleDoor(alpha);
    glPopMatrix();
}

void drawOneLantai(float offsetY, bool isLastFloor, bool hasStairDown) {
    glPushMatrix();
    glTranslatef(0, offsetY, 0);

        glPushMatrix();
            glTranslatef(0, 0, 4);
            drawCorridorInterior(56, 4);
        glPopMatrix();

        glPushMatrix();
            for (int i = 0; i < 4; i++) {
                drawRoomInterior(8, 10);
                glTranslatef(8, 0, 0);
            }
            drawStairArea(8, 10, isLastFloor);
            if (hasStairDown) {
                drawStairDown();
            }
            glTranslatef(8, 0, 0);
            for (int i = 0; i < 2; i++) {
                drawRoomInterior(8, 10);
                glTranslatef(8, 0, 0);
            }
        glPopMatrix();

    glPopMatrix();
}

void drawRuangGedung() {
    for (int f = 0; f < NUM_FLOORS; f++) {
        bool isLastFloor  = (f == NUM_FLOORS - 1);
        bool hasStairDown = (f > 0);
        drawOneLantai(f * FLOOR_HEIGHT, isLastFloor, hasStairDown);
    }
}

// ==========================================
// CORE
// ==========================================

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(playerX, playerY + 1.2f, playerZ + 12.0f,
              playerX, playerY + 0.5f, playerZ,
              0.0f, 1.0f, 0.0f);

    // Update flicker lampu darurat
    flickerTimer += 0.05f;
    // Kombinasi beberapa sinus frekuensi berbeda ? efek flicker tidak beraturan
    flickerIntensity = 0.75f
        + 0.15f * sinf(flickerTimer * 7.3f)
        + 0.08f * sinf(flickerTimer * 23.1f)
        + 0.04f * sinf(flickerTimer * 57.9f);
    if (flickerIntensity < 0.0f) flickerIntensity = 0.0f;

    // Update posisi light setiap frame 
    updateLightPositions();

    // Terapkan flicker ke lampu koridor
    GLenum ptLights[] = { GL_LIGHT2, GL_LIGHT3, GL_LIGHT4 };
    for (int f = 0; f < NUM_FLOORS; f++) {
        GLfloat pt_diff[] = {
            0.75f * flickerIntensity,
            0.68f * flickerIntensity,
            0.35f * flickerIntensity, 1.0f
        };
        glLightfv(ptLights[f], GL_DIFFUSE, pt_diff);
    }

    drawGround();
    drawTrees();
    drawRuangGedung();

    // Elemen transparan per lantai (front walls & corridor front)
    for (int f = 0; f < NUM_FLOORS; f++) {
        float fy = f * FLOOR_HEIGHT;
        glPushMatrix();
            glTranslatef(0, fy, 4);
            drawCorridorFront(56, fy);
        glPopMatrix();
        glPushMatrix();
            glTranslatef(0, fy, 0);
            drawFrontWall(8, 10,  0, false, fy); glTranslatef(8, 0, 0);
            drawFrontWall(8, 10,  8, true,  fy); glTranslatef(8, 0, 0);
            drawFrontWall(8, 10, 16, false, fy); glTranslatef(8, 0, 0);
            drawFrontWall(8, 10, 24, true,  fy); glTranslatef(16, 0, 0);
            drawFrontWall(8, 10, 40, false, fy); glTranslatef(8, 0, 0);
            drawFrontWall(8, 10, 48, false, fy);
        glPopMatrix();
    }

    // Player 
    glPushMatrix();
        glTranslatef(playerX, playerY, playerZ);
        matPlayer();
        glScalef(0.6f, 1.6f, 0.3f);
        glutSolidCube(1);
    glPopMatrix();

    glutSwapBuffers();
}

void handleInput() {
    float mx = 0, mz = 0;
    if (keys['w'] || keys['W']) mz -= 1;
    if (keys['s'] || keys['S']) mz += 1;
    if (keys['a'] || keys['A']) mx -= 1;
    if (keys['d'] || keys['D']) mx += 1;
    if (std::abs(mx) + std::abs(mz) > 0) {
        float mag = sqrt(mx * mx + mz * mz);
        float sx  = (mx / mag) * playerSpeed;
        float sz  = (mz / mag) * playerSpeed;
        if (!checkCollision(playerX + sx, playerZ)) playerX += sx;
        if (!checkCollision(playerX, playerZ + sz)) playerZ += sz;
    }
    handleStairs();
}

void update(int v) {
    handleInput();
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void init() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glClearColor(0.04f, 0.04f, 0.10f, 1.0f); 

    setupLighting();
    buildPhysicalWorld();
}

void keyPressed(unsigned char k, int x, int y) { keys[k] = true; }
void keyUp(unsigned char k, int x, int y)      { keys[k] = false; }

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(55.0, (float)w / h, 0.1, 200.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1280, 720);
    glutCreateWindow("HORROR GAME - GTI");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyPressed);
    glutKeyboardUpFunc(keyUp);
    glutTimerFunc(16, update, 0);
    glutMainLoop();
    return 0;
}
