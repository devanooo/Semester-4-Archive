#include <GL/glut.h>
#include <cstdio>
#include <cstring>
#include <vector>
#include "Texture.h"
#include "World.h"   // NUM_FLOORS, FLOOR_HEIGHT

// ==========================================
// TEXTURE LOADER – BMP 24-bit uncompressed
// ==========================================

GLuint loadBMP(const char* filename) {
    FILE* f = fopen(filename, "rb");
    if (!f) {
        printf("[Texture] Gagal membuka: %s\n", filename);
        return 0;
    }

    // --- Baca header BMP (54 byte) ---
    unsigned char header[54];
    if (fread(header, 1, 54, f) != 54) {
        printf("[Texture] Header BMP tidak valid: %s\n", filename);
        fclose(f); return 0;
    }
    if (header[0] != 'B' || header[1] != 'M') {
        printf("[Texture] Bukan file BMP: %s\n", filename);
        fclose(f); return 0;
    }

    // Ambil info dari header
    unsigned int dataOffset  = *(unsigned int*)&header[10];
    unsigned int width       = *(unsigned int*)&header[18];
    unsigned int height      = *(unsigned int*)&header[22];
    unsigned short bpp       = *(unsigned short*)&header[28];

    if (bpp != 24) {
        printf("[Texture] Hanya mendukung BMP 24-bit: %s (bpp=%d)\n", filename, bpp);
        fclose(f); return 0;
    }

    // Hitung ukuran data (tiap baris di-pad ke kelipatan 4 byte)
    unsigned int rowSize    = ((width * 3 + 3) / 4) * 4;
    unsigned int dataSize   = rowSize * height;

    unsigned char* rawData = new unsigned char[dataSize];
    fseek(f, dataOffset, SEEK_SET);
    fread(rawData, 1, dataSize, f);
    fclose(f);

    // BMP menyimpan warna sebagai BGR, konversi ke RGB
    // dan buang padding per baris
    unsigned char* rgbData = new unsigned char[width * height * 3];
    for (unsigned int row = 0; row < height; row++) {
        for (unsigned int col = 0; col < width; col++) {
            unsigned int srcIdx = row * rowSize + col * 3;
            unsigned int dstIdx = row * width * 3 + col * 3;
            rgbData[dstIdx + 0] = rawData[srcIdx + 2]; // R
            rgbData[dstIdx + 1] = rawData[srcIdx + 1]; // G
            rgbData[dstIdx + 2] = rawData[srcIdx + 0]; // B
        }
    }
    delete[] rawData;

    // Upload ke GPU
    GLuint texID;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_2D, texID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,     GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,     GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB,
                 width, height, 0,
                 GL_RGB, GL_UNSIGNED_BYTE, rgbData);
    delete[] rgbData;

    printf("[Texture] Loaded: %s (id=%u, %ux%u)\n", filename, texID, width, height);
    return texID;
}

// ==========================================
// DAFTAR TEXTURE POSTER
// ==========================================

// 4 poster yang diulang untuk tiap lantai
static GLuint g_posterTex[4] = { 0, 0, 0, 0 };

static const char* POSTER_FILES[] = {
    "poster1.bmp",    // poster ruangan 1
    "poster2.bmp",    // poster ruangan 2
    "poster3.bmp",    // poster ruangan 3
    "poster4.bmp"     // poster ruangan 4
};
static const int NUM_POSTERS = 4;

void initPosters() {
    for (int i = 0; i < NUM_POSTERS; i++) {
        g_posterTex[i] = loadBMP(POSTER_FILES[i]);
    }
}

void cleanupTextures() {
    glDeleteTextures(NUM_POSTERS, g_posterTex);
}

// ==========================================
// POSTER RENDERER
// ==========================================

void drawPoster(float x, float y, float z,
                float w, float h,
                char axis, GLuint texID) {
    if (texID == 0) return; // texture gagal load, skip

    // Aktifkan texturing
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texID);

    // Poster tidak butuh lighting penuh agar warna asli terlihat
    // Gunakan GL_MODULATE agar pencahayaan scene tetap mempengaruhi
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    // Override material: putih agar warna texture tidak terdistorsi
    GLfloat white[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,  white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,  white);
    GLfloat noSpec[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, noSpec);

    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

    glBegin(GL_QUADS);
    if (axis == 'Z') {
        // Poster menempel tembok arah Z (menghadap +Z)
        // Quad di bidang XY
        glTexCoord2f(0, 0); glVertex3f(x,     y,     z);
        glTexCoord2f(1, 0); glVertex3f(x + w, y,     z);
        glTexCoord2f(1, 1); glVertex3f(x + w, y + h, z);
        glTexCoord2f(0, 1); glVertex3f(x,     y + h, z);
    } else if (axis == 'z') {
        // Poster menempel tembok arah -Z (menghadap -Z, dibalik)
        glTexCoord2f(0, 0); glVertex3f(x,     y,     z);
        glTexCoord2f(0, 1); glVertex3f(x,     y + h, z);
        glTexCoord2f(1, 1); glVertex3f(x + w, y + h, z);
        glTexCoord2f(1, 0); glVertex3f(x + w, y,     z);
    } else {
        // Poster menempel tembok arah X (menghadap +X atau -X)
        // Quad di bidang ZY
        glTexCoord2f(0, 0); glVertex3f(x, y,     z);
        glTexCoord2f(1, 0); glVertex3f(x, y,     z - w);
        glTexCoord2f(1, 1); glVertex3f(x, y + h, z - w);
        glTexCoord2f(0, 1); glVertex3f(x, y + h, z);
    }
    glEnd();

    glDisable(GL_TEXTURE_2D);
}

// ==========================================
// LAYOUT POSTER PER RUANGAN (4 POSTER PER LANTAI)
// ==========================================

// Poster dipasang di dinding depan (luar) setiap ruangan
// Room 0: x=0..8,  Room 1: x=8..16,  Room 2: x=16..24
// Room 3: x=40..48 (skip area tangga x=32..40)

void drawRoomPosters(int f, int roomIndex) {
    float fy = f * FLOOR_HEIGHT;
    float py = fy + 1.8f;           // ketinggian poster
    
    float pw = 1.5f;                // lebar poster
    float ph = 2.0f;                // tinggi poster
    float pz = 0.25f;               // sedikit di depan dinding
    
    // 4 texture diulang untuk tiap lantai
    GLuint texID = g_posterTex[roomIndex % NUM_POSTERS];
    if (texID == 0) return;  // skip jika texture gagal load
    
    // Posisi X tengah ruangan
    float roomX;
    if (roomIndex < 3) {
        roomX = roomIndex * 8.0f + 4.0f;   // 4, 12, 20
    } else {
        roomX = 40.0f + 4.0f;              // 44
    }
    
    // Gambar poster di tengah dinding depan ruangan
    float px = roomX - pw / 2.0f;  // pojok kiri poster
    
    // Poster menghadap +Z (ke arah koridor/depan gedung)
    drawPoster(px, py, pz, pw, ph, 'Z', texID);
}

void drawFloorPosters(int f) {
    // Gambar 4 poster untuk lantai ini
    for (int room = 0; room < 4; room++) {
        drawRoomPosters(f, room);
    }
}

void drawAllPosters() {
    for (int f = 0; f < NUM_FLOORS; f++) {
        drawFloorPosters(f);
    }
}
