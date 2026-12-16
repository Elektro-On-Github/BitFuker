#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb/stb_image_write.h>
#include <stb/stb_image.h>

//h_filez
#include "FXs/imgFX.h"
#include "help/help.h"
#include "SDLimg.h"

// argc = argument count
// argv = argument vector (argomenti passati al programma sotto forma di array di stringhe)
int img(char *argv[]) {
    srand(time(NULL));
    // vedi sempre qui se ti serve
    int width, height;

    // param di base
    char *IMGPath = argv[2];

    // crea un framebuffer che contiene i pixel raw di input.png
    // framebuffer è un pointer che contiene l'indirizzo di mem di inizio degli unsigned_char di 8 bit fino a 255 in dec
    // &width e &height sono dei refer alle variabili.
    // stbi_load("roba.png", address_of_width, address_of_height, numero_canali_esistenti, canali_in_out); usage:
    unsigned char *fb_src = stbi_load(IMGPath, &width, &height, NULL, 3);
    unsigned char *fb_dest = malloc(width * height * 3);

    //piccolo check al framebuffer per vedere se e' un pointer null
    if (!fb_src) {return 1;}
    if (!fb_dest) {return 1;}

    //calcolo dimensione del framebuffer
    int dimFB = width * height * 3;
    //printf("%d\n", dimFB);
    //printf("%d", width);

    void (*fx)(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) = NULL;

    //param
    if (strcmp(argv[3], "--horizontal-line") == 0) {fx = hline;}
    else if (strcmp(argv[3], "--xor") == 0) {fx = xorfx;}
    else if (strcmp(argv[3], "--burn") == 0) {fx = burn;}
    else if (strcmp(argv[3], "--bug") == 0) {fx = bug;}
    else if (strcmp(argv[3], "--nintendo-3ds") == 0) {fx = nintendo3ds_fx;}
    else if (strcmp(argv[3], "--hard-ghost") == 0) {fx = hard_ghostfx;}
    else if (strcmp(argv[3], "--granuly") == 0) {fx = granuly;}
    else if (strcmp(argv[3], "--blacknoise") == 0) {fx = blacknoise;}
    else if (strcmp(argv[3], "--huge-distortion") == 0) {fx = hugedistortion;}
    else if (strcmp(argv[3], "--CRT-glitch") == 0) {fx = CRTglitch;}
    else if (strcmp(argv[3], "--nofx") == 0) {fx = nofx;}
    else if (strcmp(argv[3], "--strange-burn") == 0) {fx = strange_burn;}
    else if (strcmp(argv[3], "--vline") == 0) {fx = vline;}
    else if (strcmp(argv[3], "--UnstableColorz") == 0) {fx = UnstableColorz;}
    else if (strcmp(argv[3], "--CircuitBending") == 0) {fx = CircuitBendingBeLike;}
    else if (strcmp(argv[3], "--CircuitBending2") == 0) {fx = CircuitBending2;}
    else if (strcmp(argv[3], "--NextXor") == 0) {fx = NextXor;}
    else if (strcmp(argv[3], "--NextXor2") == 0) {fx = NextXor2;}
    else if (strcmp(argv[3], "--CreepyDark") == 0) {fx = CreepyDark;}
    else if (strcmp(argv[3], "--ReverzeBuffer") == 0) {fx = ReverzeBuffer;}
    else if (strcmp(argv[3], "--AnalogMixVHS") == 0) {fx = AnalogMixVHS;}
    else if (strcmp(argv[3], "--AnalogDarkCRT") == 0) {fx = AnalogDarkCRT;}
    else if (strcmp(argv[3], "--AnalogStrangeStuff") == 0) {fx = AnalogStrangeStuff;}
    else if (strcmp(argv[3], "--AnalogStrangeStuff2") == 0) {fx = AnalogStrangeStuff2;}
    else if (strcmp(argv[3], "--RBGhosting") == 0) {fx = RedAndBlue;}
    else if (strcmp(argv[3], "--YBGhosting") == 0) {fx = YellowAndBlue;}
    else {help(); return 0;}
    if (fx == NULL) {printf("fx pointer = NULL"); return 1;}

    fx(fb_src, fb_dest, dimFB, width);

    if (argv[4] == NULL) {SDLimg(fb_src, height, width); return 0;}
    if (argv[5] == NULL) {argv[5] = "output.png";}
    if (strcmp(argv[4], "--out") == 0) {stbi_write_png(argv[5], width, height, 3, fb_src, width * 3); SDLimg(fb_src, height, width);}

    // qui c'e' un problemino.
    // se l'utente inserisce un path inesistente il programma lo accetta lo stesso
    // devo fixare sta roba

    return 0;
}