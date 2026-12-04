#include <stdint.h>
#include "xsdk/gpu.h"
#include "xsdk/kernel.h"
#include "xsdk/log.h"
#include "xsdk/present.h"
#include "xsdk/splash.h"

int main(void)
{
    xsdk_log_write("FNAF360: native port bootstrap; press Back to exit");
    (void)xsdk_splash_show(1200);
    NTSTATUS status = xsdk_gpu_open();
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("FNAF360: xsdk_gpu_open failed: 0x%08X", (unsigned)status);
        return 1;
    }
    uint32_t width = 0, height = 0;
    status = xsdk_present_open(XSDK_DISPLAY_720P, 2, 1, &width, &height);
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("FNAF360: xsdk_present_open failed: 0x%08X", (unsigned)status);
        (void)xsdk_gpu_close();
        return 1;
    }
    xsdk_log_write("FNAF360: display %ux%u", (unsigned)width, (unsigned)height);
    for (;;) {
        INPUT_STATE input = {0};
        if (XamInputGetState(0, 0, &input) == ERROR_SUCCESS &&
            (input.gamepad.buttons & INPUT_GAMEPAD_BACK)) break;
        uint32_t address = 0;
        status = xsdk_present_begin(&address, 5000);
        if (!NT_SUCCESS(status)) {
            xsdk_log_write("FNAF360: present_begin failed: 0x%08X", (unsigned)status);
            break;
        }
        /* Placeholder frame. Actual FNaF scene renderer is not implemented yet. */
        xsdk_gpu_resolve(address, width, height, 0xFF080808);
        xsdk_present_end();
    }
    xsdk_present_close();
    (void)xsdk_gpu_close();
    xsdk_log_write("FNAF360: bootstrap ended");
    return 0;
}
