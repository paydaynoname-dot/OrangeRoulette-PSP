
#include <pspuser.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

PSP_MODULE_INFO("OrangeRoulette", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

int main(void)
{
    pspDebugScreenInit();

    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_DIGITAL);

    int score = 0;
    SceCtrlData pad;

    while (1)
    {
        pspDebugScreenClear();
        pspDebugScreenSetXY(0, 0);

        printf("================================\n");
        printf("       ORANGE ROULETTE PSP\n");
        printf("================================\n\n");

        printf("Fictional arcade prototype\n");
        printf("No real weapons or real-world instructions.\n\n");

        printf("Score: %d\n\n", score);

        printf("[X] Play round\n");
        printf("[SQUARE] Reset score\n");
        printf("[START] Exit\n");

        sceCtrlReadBufferPositive(&pad, 1);

        if (pad.Buttons & PSP_CTRL_CROSS)
        {
            score += rand() % 10 + 1;

            while (pad.Buttons & PSP_CTRL_CROSS)
            {
                sceCtrlReadBufferPositive(&pad, 1);
                sceDisplayWaitVblankStart();
            }
        }

        if (pad.Buttons & PSP_CTRL_SQUARE)
        {
            score = 0;

            while (pad.Buttons & PSP_CTRL_SQUARE)
            {
                sceCtrlReadBufferPositive(&pad, 1);
                sceDisplayWaitVblankStart();
            }
        }

        if (pad.Buttons & PSP_CTRL_START)
        {
            break;
        }

        sceDisplayWaitVblankStart();
    }

    sceKernelExitGame();
    return 0;
}
