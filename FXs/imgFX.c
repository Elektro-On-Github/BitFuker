#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <string.h>

// parallelizzare tutti gli effetti sostituendo fb_src con fb_dest solo quando serve
void hline(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    int height = dimFB / (width * 3);

    memcpy(fb_dest, fb_src, dimFB);

    for (int n = 0; n < 30; n++) {
        int y = rand() % height;

        for (int x = 0; x < width; x++) {
            int pos = (y * width + x) * 3;

            fb_dest[pos + 0] = rand() % 256;
            fb_dest[pos + 1] = rand() % 256;
            fb_dest[pos + 2] = rand() % 256;
        }
    }
}

void xorfx(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    int i;
    for (i = 0; i < dimFB; i++) {
        fb_dest[i] = fb_src[i] ^ 255; // ^ fa lo xor
    }
}

void saturate(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    int i;
    for (i = 0; i < dimFB; i++) {
        if (fb_src[i] * 2 > 255) {fb_dest[i] = 255;} // se supera il 255 con la molt * 5 moltiplica per 2
        else {fb_dest[i] = fb_src[i] * 2;}
    }
}

void bug(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    int i, x;
    for (i = 0; i < dimFB; i++) {
        x = i * 0.001;
        fb_dest[i] = fb_src[x] - fb_src[i];
    }
}


void nintendo3ds_fx(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    for (int i = 0; i < dimFB - 81; i = i + 2) {
        fb_dest[i + 10] = fb_src[i + 20];
        fb_dest[i + 20] = fb_src[i + 40];
        fb_dest[i + 40] = fb_src[i + 80];
    }
}

void soft_ghostfx(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    for (int i = 0; i < dimFB - 100; i = i + 2) {
        fb_dest[i + 1] = fb_src[i + 10];
        fb_dest[i + 2] = fb_src[i + 20];
        fb_dest[i + 3] = fb_src[i + 30];
        fb_dest[i + 4] = fb_src[i + 40];
        fb_dest[i + 5] = fb_src[i + 50];
        fb_dest[i + 6] = fb_src[i + 60];
        fb_dest[i + 7] = fb_src[i + 70];
        fb_dest[i + 8] = fb_src[i + 80];
        fb_dest[i + 9] = fb_src[i + 90];
    }
}

// da ottimizzare SUBITO
void hard_ghostfx(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    for (int i = 0; i < dimFB - 200; i = i + 2) {
        fb_dest[i + 2] = fb_src[i + 20];
        fb_dest[i + 4] = fb_src[i + 40];
        fb_dest[i + 6] = fb_src[i + 60];
        fb_dest[i + 8] = fb_src[i + 80];
        fb_dest[i + 10] = fb_src[i + 100];
        fb_dest[i + 12] = fb_src[i + 120];
        fb_dest[i + 14] = fb_src[i + 140];
        fb_dest[i + 16] = fb_src[i + 160];
        fb_dest[i + 18] = fb_src[i + 180];
    }
}

void granuly(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    memcpy(fb_dest, fb_src, dimFB);
    for (int i = 0; i < dimFB - 4; i = i + rand() % 46 + 1) {
        fb_src[i + 1] = rand() % 255;
        fb_src[i + 2] = rand() % 255;
        fb_src[i + 3] = rand() % 255;
    }
}

void blacknoise(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    memcpy(fb_dest, fb_src, dimFB);
    for (int i = 0; i < dimFB - 4; i = i + rand() % 12 + 1) {
        fb_dest[i + 1] = 0;
        fb_dest[i + 2] = 0;
        fb_dest[i + 3] = 0;
    }
}

void hugedistortion(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    int i;
    int kounter = 1;
    for (i = 0; i < (dimFB - (kounter + 1)); i++) {
        fb_dest[i] = fb_src[i+kounter] - fb_src[i+15];
    }
}

void CRTglitch(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    int i;
    int kounter = 42;
    for (i = 0; i < (dimFB - (kounter + 1)); i ++) {
        fb_dest[i] = fb_src[i] - fb_src[i+kounter];
    }
}


// questa func non fa un cazzo.
// se non vuoi applicare effetti usala
void nofx(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    // UN CAZZO DI NIENTE
}

void strange_burn(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    int i;
    int kounter = 1;
    for (i = 0; i < (dimFB - (kounter + 1)); i=i+1) {
        fb_dest[i+2] = fb_src[i+3] + fb_src[i+3];
    }
}

void vline(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    memcpy(fb_dest, fb_src, dimFB);
    int i;
    for (i = 0; i < dimFB; i=i+8) {
        fb_dest[i] = 0;
        fb_dest[i+1] = 0;
        fb_dest[i+2] = 0;
    }
}

void UnstableColorz(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    for (int i = 0; i < dimFB - 9; i = i + 1) {
        fb_dest[i] = fb_src[i] + 250;
    }
}

void CircuitBendingBeLike(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    for (int i = 0; i < dimFB - 200; i = i + 1) {
        fb_dest[i] = fb_src[i] * fb_src[i];
    }
}

void CircuitBending2(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    for (int i = 0; i < dimFB; i = i + 2) {
        if (fb_src[24] == 0) {fb_src[24] = 220;}
        fb_dest[i] = fb_src[i] * fb_src[24];
    }
}

void NextXor(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    for (int i = 0; i < dimFB; i++) {
        fb_dest[i] = fb_src[i] ^ fb_src[i+1];
    }
}

void NextXor2(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    for (int i = 0; i < dimFB - 9; i = i + 1) {
        fb_dest[i] = fb_src[i] ^ fb_src[i+2];
    }
}

void CreepyDark(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    for (int i = 0; i < dimFB; i = i + 1) {
        if (fb_src[i] < 150) {fb_dest[i] = 0;}
        fb_dest[i] = fb_src[i] + rand() % 10;
    }
}

void ReverzeBuffer(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    for (int i = 0; i < dimFB - 9; i = i + 1) {
        fb_dest[i] = fb_src[i] + fb_src[dimFB-i];
    }
}

void AnalogMixVHS(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    hline(fb_src, fb_dest, dimFB, width);
    //xorfx(fb_src, fb_dest, dimFB, width);
    //saturate(fb_src, fb_dest, dimFB, width);
    bug(fb_src, fb_dest, dimFB, width);
    //nintendo3ds_fx(fb_src, fb_dest, dimFB, width);
    //soft_ghostfx(fb_src, fb_dest, dimFB, width);
    hard_ghostfx(fb_src, fb_dest, dimFB, width);
    //granuly(fb_src, fb_dest, dimFB, width);
    //blacknoise(fb_src, fb_dest, dimFB, width);
    hugedistortion(fb_src, fb_dest, dimFB, width);
    CRTglitch(fb_src, fb_dest, dimFB, width);
    //nofx(fb_src, fb_dest, dimFB, width);
    strange_burn(fb_src, fb_dest, dimFB, width);
    vline(fb_src, fb_dest, dimFB, width);
    //UnstableColorz(fb_src, fb_dest, dimFB, width);
    //CircuitBendingBeLike(fb_src, fb_dest, dimFB, width);
    //CircuitBending2(fb_src, fb_dest, dimFB, width);
    //NextXor(fb_src, fb_dest, dimFB, width);
    //NextXor2(fb_src, fb_dest, dimFB, width);
    CreepyDark(fb_src, fb_dest, dimFB, width);
    //ReverzeBuffer(fb_src, fb_dest, dimFB, width);
}

void AnalogDarkCRT(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    hline(fb_src, fb_dest, dimFB, width);
    //xorfx(fb_src, fb_dest, dimFB, width);
    //saturate(fb_src, fb_dest, dimFB, width);
    bug(fb_src, fb_dest, dimFB, width);
    //nintendo3ds_fx(fb_src, fb_dest, dimFB, width);
    //soft_ghostfx(fb_src, fb_dest, dimFB, width);
    //hard_ghostfx(fb_src, fb_dest, dimFB, width);
    //granuly(fb_src, fb_dest, dimFB, width);
    //blacknoise(fb_src, fb_dest, dimFB, width);
    hugedistortion(fb_src, fb_dest, dimFB, width);
    CRTglitch(fb_src, fb_dest, dimFB, width);
    //nofx(fb_src, fb_dest, dimFB, width);
    //strange_burn(fb_src, fb_dest, dimFB, width);
    vline(fb_src, fb_dest, dimFB, width);
    //UnstableColorz(fb_src, fb_dest, dimFB, width);
    CircuitBendingBeLike(fb_src, fb_dest, dimFB, width);
    //CircuitBending2(fb_src, fb_dest, dimFB, width);
    //NextXor(fb_src, fb_dest, dimFB, width);
    //NextXor2(fb_src, fb_dest, dimFB, width);
    //CreepyDark(fb_src, fb_dest, dimFB, width);
    //ReverzeBuffer(fb_src, fb_dest, dimFB, width);
} 

void AnalogStrangeStuff(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    hline(fb_src, fb_dest, dimFB, width);
    //xorfx(fb_src, fb_dest, dimFB, width);
    //saturate(fb_src, fb_dest, dimFB, width);
    bug(fb_src, fb_dest, dimFB, width);
    //nintendo3ds_fx(fb_src, fb_dest, dimFB, width);
    //soft_ghostfx(fb_src, fb_dest, dimFB, width);
    //hard_ghostfx(fb_src, fb_dest, dimFB, width);
    //granuly(fb_src, fb_dest, dimFB, width);
    //blacknoise(fb_src, fb_dest, dimFB, width);
    hugedistortion(fb_src, fb_dest, dimFB, width);
    //CRTglitch(fb_src, fb_dest, dimFB, width);
    //nofx(fb_src, fb_dest, dimFB, width);
    //strange_burn(fb_src, fb_dest, dimFB, width);
    vline(fb_src, fb_dest, dimFB, width);
    //UnstableColorz(fb_src, fb_dest, dimFB, width);
    //CircuitBendingBeLike(fb_src, fb_dest, dimFB, width);
    CircuitBending2(fb_src, fb_dest, dimFB, width);
    //NextXor(fb_src, fb_dest, dimFB, width);
    NextXor2(fb_src, fb_dest, dimFB, width);
    //CreepyDark(fb_src, fb_dest, dimFB, width);
    //ReverzeBuffer(fb_src, fb_dest, dimFB, width);
}

void AnalogStrangeStuff2(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) {
    //hline(fb_src, fb_dest, dimFB, width);
    //xorfx(fb_src, fb_dest, dimFB, width);
    saturate(fb_src, fb_dest, dimFB, width);
    bug(fb_src, fb_dest, dimFB, width);
    //nintendo3ds_fx(fb_src, fb_dest, dimFB, width);
    //soft_ghostfx(fb_src, fb_dest, dimFB, width);
    //hard_ghostfx(fb_src, fb_dest, dimFB, width);
    //granuly(fb_src, fb_dest, dimFB, width);
    //blacknoise(fb_src, fb_dest, dimFB, width);
    //hugedistortion(fb_src, fb_dest, dimFB, width);
    //CRTglitch(fb_src, fb_dest, dimFB, width);
    //nofx(fb_src, fb_dest, dimFB, width);
    //strange_burn(fb_src, fb_dest, dimFB, width);
    //vline(fb_src, fb_dest, dimFB, width);
    UnstableColorz(fb_src, fb_dest, dimFB, width);
    //CircuitBendingBeLike(fb_src, fb_dest, dimFB, width);
    //CircuitBending2(fb_src, fb_dest, dimFB, width);
    //NextXor(fb_src, fb_dest, dimFB, width);
    NextXor2(fb_src, fb_dest, dimFB, width);
    //CreepyDark(fb_src, fb_dest, dimFB, width);
    //ReverzeBuffer(fb_src, fb_dest, dimFB, width);
}