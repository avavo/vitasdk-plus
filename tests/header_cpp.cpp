#include <vitasdkplus/log.h>

static void discard_log(
    void *,
    VitaSDKPlusLogLevel,
    const char *,
    size_t)
{
}

int main()
{
    VitaSDKPlusLogger logger{};
    vitasdkplus_logger_init(&logger, discard_log, nullptr);
    vitasdkplus_log_write(&logger, VITASDKPLUS_LOG_INFO, "ok", 2);
    return 0;
}
