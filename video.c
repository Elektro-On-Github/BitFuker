#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <stdint.h>

#include "FXs/imgFX.h"
#include "help/help.h"

int video(char *argv[]) {

    char *input = argv[2];

    // char buf dove stanno i comandi
    char command[4096];

    // video in input: width, height ed fps automatici
    // ffprobe restituisce una frazione quando chiedi gli FPS.
    // fps_num = numeratore; fps_den = denominatore;
    int width, height;
    int fps_num, fps_den;

    // snprintf serve per formattare una stringa per poi ficcarla in un buffer
    // snprintf(buffer_destinazione, dimensione_buffer, "testo_con_%s_ecc...", argomenti da formattare)
    snprintf(command, sizeof(command), "ffprobe -v error -select_streams v:0 -show_entries stream=width,height,avg_frame_rate -of csv=p=0:s=x \"%s\"", input);

    // esegue il comando su command e poi legge l'output in modalita' lettura
    FILE *probe = popen(command, "r");

    // se probe e' NULL o probe non ha 4 risultati allora qualcosa non funziona e bang, ret 1!
    if (probe == NULL || fscanf(probe, "%dx%dx%d/%d", &width, &height, &fps_num, &fps_den) != 4) {
        // chiude la pipe e killa ffprobe
        // serche chiudere se il pointer e' diverso da NULL
        if (probe != NULL) {pclose(probe);}
        return 1;
    }

    // killa e chiude se funziona
    pclose(probe);

    // calcola gli fps in input
    // anche se sono interi il risultato sara' in double
    double input_fps = (double)fps_num / fps_den;

    printf("INPUT: %dx%d @ %.3f FPS\n", width, height, input_fps);

    // OUTPUT: parametri da passare via argv
    int out_width = 0;
    int out_height = 0;
    double out_fps = 0;

    // atoi(); per gli int
    // atof(); per i double
    if (argv[4] != NULL && strcmp(argv[4], "--out") == 0) {
        if (argv[5] != NULL) {out_width = atoi(argv[5]);}
        if (argv[6] != NULL) {out_height = atoi(argv[6]);}
        if (argv[7] != NULL) {out_fps = atof(argv[7]);}
    }

    // check
    if (out_width <= 0 || out_height <= 0 || out_fps <= 0) {
        out_width = width;
        out_height = height;
        out_fps = input_fps;
    }

    double MBpersecond = (double)out_width * out_height * out_fps * 3.0 / (1024.0 * 1024.0);
    printf("MB per second: %.1f\n", MBpersecond);
    printf("OUTPUT: %dx%d @ %.3f FPS\n", out_width, out_height, out_fps);
    
    // fb_src RGB24 con i param di out custom
    // size_t si usa per le dimensioni
    size_t dimFB = (size_t)out_width * out_height * 3;

    //alloca byte per quanti sono i byte su dimFB
    //Ho deciso di cambiare un po' la logica...
    //adesso ci sono 2 framebuffer di dimensioni uguali, un framebuffer di sorgente (contiene l'RGB24 pulito)
    //e un framebuffer di destinazione che contiene l'RGB24 della sorgente + l'effetto applicato.
    //Tutto cio' per fare parallelismo CPU/GPU senza fare collisioni di scrittura
    unsigned char *fb_src = malloc(dimFB);
    unsigned char *fb_dest = malloc(dimFB);

    // cosa potrebbe mai andare storto!?
    // la ram potrebbe finire oppure dimFB e' enorme
    if (!fb_src) {return 1;}
    if (!fb_dest) {return 1;}

    // ffmpeg: fa decode con param custom
    snprintf(command, sizeof(command), "ffmpeg -v error -threads 0 -hwaccel auto -i \"%s\" -an -vf \"scale=%d:%d,fps=%.2f\" -f rawvideo -pix_fmt rgb24 pipe:1", input, out_width, out_height, out_fps);
    // apre come comando
    FILE *decoder = popen(command, "r");
    // se decoder = NULL fanculo al fb_src :)
    if (!decoder) {free(fb_src); return 1;}

    // ffplay: riproduzione della roba raw in rgb24 con i parametri custom di prima
    snprintf(command, sizeof(command), "ffplay -v error -f rawvideo -pixel_format rgb24 -video_size %dx%d -framerate %.2f pipe:0", out_width, out_height, out_fps);

    // apre comando con scrittura, apre una pipe in scrittura verso stdin di ffplay
    FILE *player = popen(command, "w");

    // se player == NULL; killa ffmpeg; libera il fb_src; e poi ret 1
    if (!player) {
        pclose(decoder);
        free(fb_src);
        return 1;
    }

    void (*fx)(unsigned char *fb_src, unsigned char *fb_dest, int dimFB, int width) = NULL;
    
    //valore nofx
    int use_no_fxs = 0;
    
    //check fondamentare per il nofx
    if (strcmp(argv[3], "--nofx") == 0) {
        use_no_fxs = 1;
        fb_dest = fb_src;
    }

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
    else if (strcmp(argv[3], "--strange-burn") == 0) {fx = strange_burn;}
    else if (strcmp(argv[3], "--vline") == 0) {fx = vline;}
    else if (strcmp(argv[3], "--UnstableColorz") == 0) {fx = UnstableColorz;}
    else if (strcmp(argv[3], "--CircuitBending") == 0) {fx = CircuitBendingBeLike;}
    else if (strcmp(argv[3], "--CircuitBending2") == 0) {fx = CircuitBending2;}
    else if (strcmp(argv[3], "--NextXor") == 0) {fx = NextXor;}
    else if (strcmp(argv[3], "--NextXor2") == 0) {fx = NextXor2;}
    else if (strcmp(argv[3], "--CreepyDark") == 0) {fx = CreepyDark;}
    else if (strcmp(argv[3], "--ReverzeBuffer") == 0) {fx = ReverzeBuffer;}
    else if (strcmp(argv[3], "--RBGhosting") == 0) {fx = RedAndBlue;}
    else if (strcmp(argv[3], "--YBGhosting") == 0) {fx = YellowAndBlue;}
    else if (strcmp(argv[3], "--soft-ghost") == 0) {fx = soft_ghostfx;}
    else if (use_no_fxs == 0) {help();return 0;}

    //if (fx == NULL) {printf("fx pointer = NULL"); return 1;}
    // applica fx frame per frame
    // fread legge i byte della pipe di ffmpeg e li copia dentro il fb_src
    // fread(destinazione, dimensione_elemento, numero_elementi, sorgente)
    while (fread(fb_src, 1, dimFB, decoder) == dimFB) {

        if (use_no_fxs == 0) {
            fx(fb_src, fb_dest, dimFB, width);
        }

        if (fwrite(fb_dest, 1, dimFB, player) != dimFB) {break;}
    }

    // chiude tutto
    pclose(player);
    pclose(decoder);

    free(fb_src);

    if (use_no_fxs == 0) {
        free(fb_dest);
    }
    //free(fb_src);
    //free(fb_dest);

    return 0;
}