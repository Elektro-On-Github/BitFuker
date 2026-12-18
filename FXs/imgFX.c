#include <stdlib.h>
#include <string.h>
#include <omp.h>

#include "../Utility/my_rnd.h"

// parallelizzare tutti gli effetti sostituendo fb_src con fb_dest solo quando serve
void hline(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    int height = dimFB / (width * 3);

    memcpy(fb_dest, fb_src, dimFB);

    for (int n = 0; n < 30; n++) {
        int y = my_rnd() % height;

        #pragma omp parallel for simd schedule(static)
        for (int x = 0; x < width; x++) {
            int pos = (y * width + x) * 3;

            fb_dest[pos + 0] = my_rnd() % 256;
            fb_dest[pos + 1] = my_rnd() % 256;
            fb_dest[pos + 2] = my_rnd() % 256;
        }
    }
}

void xorfx(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    int i;
    #pragma omp parallel for simd schedule(static)
    for (i = 0; i < dimFB; i++) {
        fb_dest[i] = fb_src[i] ^ 255; // ^ fa lo xor
    }
}

void burn(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    int i;
    #pragma omp parallel for simd schedule(static)
    for (i = 0; i < dimFB; i++) {
        if (fb_src[i] * 3 > 255) {fb_dest[i] = 255;} // se supera il 255 con moltiplica per 2
        else {fb_dest[i] = fb_src[i] * 2;}
    }
}

void bug(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    int i;
    #pragma omp parallel for simd schedule(static)
    for (i = 0; i < dimFB; i++) {
        int x = (i * 1) / 1000; // promemoria: modifca il divisore per effetti piu' fighi
        fb_dest[i] = fb_src[x] - fb_src[i];
    }
}


void nintendo3ds_fx(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    memcpy(fb_dest, fb_src, dimFB);
    #pragma omp parallel for simd schedule(static)
    for (int i = 0; i < dimFB - 3; i = i + 2) {
        fb_dest[i] = fb_src[i + 18];
    }
}

//da fixare
void YellowAndBlue(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    memcpy(fb_dest, fb_src, dimFB);

    #pragma omp parallel for simd schedule(static)
    for (int i = 0; i < dimFB - 3; i = i + 3) {
        fb_dest[i] = fb_src[i + 30];
        fb_dest[i+3] = fb_src[i];
    }
}

void RedAndBlue(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    memcpy(fb_dest, fb_src, dimFB);

    #pragma omp parallel for simd schedule(static)
    for (int i = 0; i < dimFB - 3; i = i + 3) {
        fb_dest[i] = fb_src[i + 30];
    }
}

void hard_ghostfx(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    memcpy(fb_dest, fb_src, dimFB);
    #pragma omp parallel for simd schedule(static)
    for (int i = 0; i < dimFB - 3; i = i + 2) {
        fb_dest[i] = fb_src[i + 30];
    }
}

void soft_ghostfx(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    memcpy(fb_dest, fb_src, dimFB);
    #pragma omp parallel for simd schedule(static)
    for (int i = 0; i < dimFB - 3; i = i + 2) {
        fb_dest[i] = fb_src[i + 12];
    }
}

void granuly(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    memcpy(fb_dest, fb_src, dimFB);
    #pragma omp parallel for simd schedule(static)
    for (int i = 0; i < dimFB - 4; i = i + my_rnd() % 46 + 1) {
        fb_dest[i + 1] = my_rnd() % 255;
        fb_dest[i + 2] = my_rnd() % 255;
        fb_dest[i + 3] = my_rnd() % 255;
    }
}

void blacknoise(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    memcpy(fb_dest, fb_src, dimFB);
    #pragma omp parallel for simd schedule(static)
    for (int i = 0; i < dimFB - 4; i = i + my_rnd() % 12 + 1) {
        fb_dest[i + 1] = 0;
        fb_dest[i + 2] = 0;
        fb_dest[i + 3] = 0;
    }
}

void hugedistortion(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    int i;
    int kounter = 1;
    #pragma omp parallel for simd schedule(static)
    for (i = 0; i < (dimFB - (kounter + 1)); i++) {
        fb_dest[i] = fb_src[i+kounter] - fb_src[i+15];
    }
}

void CRTglitch(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    int i;
    int kounter = 42;
    #pragma omp parallel for simd schedule(static)
    for (i = 0; i < (dimFB - (kounter + 1)); i ++) {
        fb_dest[i] = fb_src[i] - fb_src[i+kounter];
    }
}

void strange_burn(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    int i;
    int kounter = 1;
    #pragma omp parallel for simd schedule(static)
    for (i = 0; i < (dimFB - (kounter + 1)); i=i+1) {
        fb_dest[i+2] = fb_src[i+3] + fb_src[i+3];
    }
}

void vline(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    memcpy(fb_dest, fb_src, dimFB);
    int i;
    #pragma omp parallel for simd schedule(static)
    for (i = 0; i < dimFB - 2; i=i+8) {
        fb_dest[i] = 0;
        fb_dest[i+1] = 0;
        fb_dest[i+2] = 0;
    }
}

void UnstableColorz(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    #pragma omp parallel for simd schedule(static)
    for (int i = 0; i < dimFB - 9; i = i + 1) {
        fb_dest[i] = fb_src[i] + 250;
    }
}

void CircuitBendingBeLike(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    #pragma omp parallel for simd schedule(static)
    for (int i = 0; i < dimFB - 200; i = i + 1) {
        fb_dest[i] = fb_src[i] * fb_src[i];
    }
}

void CircuitBending2(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    #pragma omp parallel for simd schedule(static)
    for (int i = 0; i < dimFB; i=i+1) {
        fb_dest[i] = fb_src[i] ^ fb_src[dimFB - 1];
    }
}

void NextXor(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    #pragma omp parallel for simd schedule(static)
    for (int i = 0; i < dimFB -1; i++) {
        fb_dest[i] = fb_src[i] ^ fb_src[i+1];
    }
}

void NextXor2(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    #pragma omp parallel for simd schedule(static)
    for (int i = 0; i < dimFB - 9; i = i + 1) {
        fb_dest[i] = fb_src[i] ^ fb_src[i+2];
    }
}

void CreepyDark(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    #pragma omp parallel for simd schedule(static)
    for (int i = 0; i < dimFB; i = i + 1) {
        if (fb_src[i] < 150) {fb_dest[i] = 0; continue;}
        fb_dest[i] = fb_src[i] + my_rnd() % 10;
    }
}

void ReverzeBuffer(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    #pragma omp parallel for simd schedule(static)
    for (int i = 1; i < dimFB - 1; i = i + 1) {
        fb_dest[i] = fb_src[i] + fb_src[dimFB-i];
    }
}