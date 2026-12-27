#include <stdio.h>

#include <psp2/compat.h>

#include <vitasdkplus/log.h>

static void print_log(
    void *context,
    VitaSDKPlusLogLevel level,
    const char *message,
    size_t message_size)
{
    (void)context;
    printf("[VitaSDK+][%s] %.*s\n",
        vitasdkplus_log_level_name(level), (int)message_size, message);
}

int main(void)
{
    VitaSDKPlusLogger logger;
    static const char start_message[] = "Starting the SceCompat session";
    static const char error_message[] = "sceCompatInitEx failed";
    int result;

    vitasdkplus_logger_init(&logger, print_log, 0);
    vitasdkplus_log_write(&logger, VITASDKPLUS_LOG_INFO,
        start_message, sizeof(start_message) - 1u);

    result = sceCompatInitEx(0);
    if (result < 0) {
        vitasdkplus_log_write(&logger, VITASDKPLUS_LOG_ERROR,
            error_message, sizeof(error_message) - 1u);
        return result;
    }

    result = sceCompatStart();
    if (result >= 0) {
        const int status = sceCompatGetStatus();
        printf("SceCompat status: 0x%08x\n", status);
        result = sceCompatStop();
    }

    (void)sceCompatUninit();
    return result;
}
