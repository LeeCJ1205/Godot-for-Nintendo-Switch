#include <switch.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

// The game NRO that this launcher starts. Place it next to this launcher in sdmc:/switch/
#define GAME_NRO "sdmc:/switch/TunShiTianDiHD2D.nro"

static void draw_screen(unsigned frame) {
    printf("\x1b[2J\x1b[H");  // clear + home
    printf("\x1b[31m");       // red
    printf("  ============================================  \n");
    printf("                                                \n");
    printf("      ##  ##  ##  ##  ##  ##  ##  ##  ##       \n");
    printf("                                                \n");
    printf("         T U N  S H I  T I A N  D I            \n");
    printf("              H D 2 D  Remake                  \n");
    printf("                                                \n");
    printf("      +--------------------------------+       \n");
    printf("      |                                |       \n");
    printf("      |      [ GAME  CARD ]            |       \n");
    printf("      |                                |       \n");
    printf("      |   * Three Kingdoms RPG         |       \n");
    printf("      |   * Save-fix engine v2         |       \n");
    printf("      |                                |       \n");
    printf("      +--------------------------------+       \n");
    printf("                                                \n");
    printf("            press  ( A )  to  START            \n");
    printf("            press  ( + )  to  exit             \n");
    printf("                                                \n");
    printf("  ============================================  \n");
    printf("\x1b[0m");
    (void)frame;
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;

    consoleInit(NULL);
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    PadState pad;
    padInitializeDefault(&pad);

    unsigned frame = 0;
    while (appletMainLoop()) {
        padUpdate(&pad);
        u64 kDown = padGetButtonsDown(&pad);
        u64 kHeld = padGetButtons(&pad);

        if (kDown & HidNpadButton_Plus) {
            break;  // exit to hbmenu
        }

        if (kDown & HidNpadButton_A) {
            // Verify the game NRO exists before handing off
            FILE *f = fopen(GAME_NRO, "rb");
            if (f) {
                fclose(f);
                printf("\x1b[2J\x1b[H");
                printf("\x1b[32mLaunching game...\x1b[0m\n");
                consoleUpdate(NULL);
                // Hand off execution to the game NRO
                envSetNextLoad(GAME_NRO, NULL);
                break;
            } else {
                printf("\x1b[2J\x1b[H");
                printf("\x1b[33mGame NRO not found:\n%s\n\x1b[0m", GAME_NRO);
                printf("Place TunShiTianDiHD2D.nro in sdmc:/switch/\n");
                consoleUpdate(NULL);
                svcSleepThread(2e9);
            }
        }

        draw_screen(frame++);
        consoleUpdate(NULL);
    }

    consoleExit(NULL);
    return 0;
}
