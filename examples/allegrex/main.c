#include <pspdebug.h>
#include <pspkernel.h>

#include <vitasdkplus/log.h>

PSP_MODULE_INFO("VitaSDKPlusExample", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

static void debug_screen_log(
    void *context,
    VitaSDKPlusLogLevel level,
    const char *message,
    size_t message_size)
{
    (void)context;
    pspDebugScreenPrintf("[%s] %.*s\n",
        vitasdkplus_log_level_name(level), (int)message_size, message);
}

int main(void)
{
    VitaSDKPlusLogger logger;
    static const char message[] = "Allegrex application built with PSPSDK";

    pspDebugScreenInit();
    vitasdkplus_logger_init(&logger, debug_screen_log, 0);
    vitasdkplus_log_write(&logger, VITASDKPLUS_LOG_INFO,
        message, sizeof(message) - 1u);
    return 0;
}
