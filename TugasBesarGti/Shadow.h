#ifndef SHADOW_H
#define SHADOW_H

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

// Buat shadow matrix untuk proyeksi ke lantai (y=floorY)
// lightPos: posisi cahaya [x,y,z,w] (w=0 directional, w=1 point)
void makeShadowMatrix(float shadowMat[16], float groundPlane[4], float lightPos[4]);

// Setup state OpenGL sebelum render shadow
void beginShadow();

// Restore state OpenGL setelah render shadow
void endShadow();

// Shadow matrix untuk lantai y=0 dengan cahaya bulan
extern float g_shadowMatrix[16];

// Update shadow matrix (panggil tiap frame setelah light position diupdate)
void updateShadowMatrix(float floorY);

extern bool g_isShadowPass;
#endif
