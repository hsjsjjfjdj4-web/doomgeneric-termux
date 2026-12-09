#include "doomgeneric.h"
#include "doomkeys.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>

static int frame_counter = 0;

void DG_Init(void) {
    printf("DG_Init: Termux software output initialized (%dx%d)\n", DOOMGENERIC_RESX, DOOMGENERIC_RESY);
}

void DG_DrawFrame(void) {
    frame_counter++;
    if (frame_counter % 35 == 1) {
        FILE *f = fopen("frame_latest.ppm", "wb");
        if (f) {
            fprintf(f, "P6\n%d %d\n255\n", DOOMGENERIC_RESX, DOOMGENERIC_RESY);
            for (int i = 0; i < DOOMGENERIC_RESX * DOOMGENERIC_RESY; i++) {
                uint32_t px = DG_ScreenBuffer[i];
                unsigned char rgb[3];
                rgb[0] = (px >> 16) & 0xFF;
                rgb[1] = (px >> 8) & 0xFF;
                rgb[2] = px & 0xFF;
                fwrite(rgb, 1, 3, f);
            }
            fclose(f);
        }
    }
}

void DG_SleepMs(uint32_t ms) {
    usleep(ms * 1000);
}

uint32_t DG_GetTicksMs(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (uint32_t)(tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

int DG_GetKey(int* pressed, unsigned char* doomKey) {
    FILE *kf = fopen("/data/data/com.termux/files/home/doom_lab/doomgeneric/doomgeneric/key.cmd", "r");
    if (!kf) return 0;
    char cmd[32];
    if (fscanf(kf, "%31s", cmd) == 1) {
        fclose(kf);
        remove("/data/data/com.termux/files/home/doom_lab/doomgeneric/doomgeneric/key.cmd");
        *pressed = 1;
        if (strcmp(cmd, "enter") == 0) { *doomKey = KEY_ENTER; return 1; }
        if (strcmp(cmd, "up") == 0) { *doomKey = KEY_UPARROW; return 1; }
        if (strcmp(cmd, "down") == 0) { *doomKey = KEY_DOWNARROW; return 1; }
        if (strcmp(cmd, "left") == 0) { *doomKey = KEY_LEFTARROW; return 1; }
        if (strcmp(cmd, "right") == 0) { *doomKey = KEY_RIGHTARROW; return 1; }
        if (strcmp(cmd, "fire") == 0) { *doomKey = KEY_FIRE; return 1; }
        if (strcmp(cmd, "use") == 0) { *doomKey = KEY_USE; return 1; }
    } else {
        fclose(kf);
    }
    return 0;
}

void DG_SetWindowTitle(const char * title) {
    printf("Title: %s\n", title);
}

int main(int argc, char **argv) {
    doomgeneric_Create(argc, argv);
    while (1) {
        doomgeneric_Tick();
    }
    return 0;
}
