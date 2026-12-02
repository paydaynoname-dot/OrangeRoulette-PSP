#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <psprtc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

PSP_MODULE_INFO("Orange Roulette", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define BTN_START PSP_CTRL_CROSS
#define BTN_BACK  PSP_CTRL_CIRCLE
#define BTN_RESET PSP_CTRL_SQUARE

static int running = 1;
static int round_no = 0;
static int points = 0;
static int last_result = -1;
static unsigned int rng_state = 0x4F52414Eu;
static int show_disclaimer = 1;

/* A fictional arcade randomizer only. No real-world weapon simulation. */
static unsigned int next_random(void) {
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}

static void play_round(void) {
    round_no++;
    /* Cosmetic luck outcome; independent of real-world mechanisms. */
    last_result = (int)(next_random() % 4u);
    if (last_result == 0) points += 2;
    else if (last_result == 1) points += 1;
}

static void draw(void) {
    pspDebugScreenSetXY(0, 0);
    pspDebugScreenSetTextColor(0xFFFFA500);
    pspDebugScreenPrintf("================================================\n");
    pspDebugScreenPrintf("                 ORANGE ROULETTE                 \n");
    pspDebugScreenPrintf("                    PSP PORT                     \n");
    pspDebugScreenPrintf("================================================\n\n");
    pspDebugScreenSetTextColor(0xFFFFFFFF);
    pspDebugScreenPrintf("  ROUND: %-8d       POINTS: %-8d\n\n", round_no, points);
    pspDebugScreenSetTextColor(0xFFFFFF00);
    pspDebugScreenPrintf("                  .-========-.                   \n");
    pspDebugScreenPrintf("                 /  ORANGE!   \\                  \n");
    pspDebugScreenPrintf("                 \\    ____   /                  \n");
    pspDebugScreenPrintf("                  '-========-'                   \n\n");
    pspDebugScreenSetTextColor(0xFFFFFFFF);
    if (last_result < 0) {
        pspDebugScreenPrintf("  Press X to start a round.\n");
    } else {
        static const char *messages[4] = {
            "JACKPOT! +2 points", "NICE! +1 point",
            "NO BONUS - try again", "CLOSE ONE - try again"
        };
        pspDebugScreenPrintf("  RESULT: %s\n", messages[last_result]);
        pspDebugScreenPrintf("  Press X for another round.\n");
    }
    pspDebugScreenPrintf("\n  CONTROLS\n");
    pspDebugScreenPrintf("    X       Play / spin\n");
    pspDebugScreenPrintf("    SQUARE  Reset score\n");
    pspDebugScreenPrintf("    CIRCLE  Exit game\n\n");
    pspDebugScreenSetTextColor(0xFFAAAAAA);
    pspDebugScreenPrintf("  FICTIONAL ARCADE GAME. All props and events are\n");
    pspDebugScreenPrintf("  imaginary; no real-world actions are represented.\n");
    pspDebugScreenPrintf("  This PSP starter build does not yet reproduce the\n");
    pspDebugScreenPrintf("  original SWF art, sound, animation or full rules.\n");
}

int main(int argc, char *argv[]) {
    SceCtrlData pad, old;
    memset(&old, 0, sizeof(old));
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_DIGITAL);
    pspDebugScreenInit();
    rng_state ^= (unsigned int)sceKernelGetSystemTimeLow();

    while (running) {
        sceCtrlReadBufferPositive(&pad, 1);
        unsigned int pressed = pad.Buttons & ~old.Buttons;
        old = pad;
        if (pressed & BTN_BACK) running = 0;
        if (pressed & BTN_START) play_round();
        if (pressed & BTN_RESET) { round_no = 0; points = 0; last_result = -1; }
        pspDebugScreenClear();
        draw();
        sceDisplayWaitVblankStart();
    }
    sceKernelExitGame();
    return 0;
}
