#include <pspkernel.h>
#include <pspdebug.h>
#include <pspdisplay.h>
#include "ui.h"

PSP_MODULE_INFO("ESE TJA Downloader", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

int main(void)
{
    pspDebugScreenInit();
    pspDebugScreenSetBackColor(0x00101828);
    pspDebugScreenSetTextColor(0x00FFFFFF);
    ui_init();
    ui_run();
    sceKernelExitGame();
    return 0;
}
