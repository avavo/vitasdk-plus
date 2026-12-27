#include <vitasdkplus/log.h>

void vitasdkplus_logger_init(
    VitaSDKPlusLogger *logger,
    VitaSDKPlusLogSink sink,
    void *context)
{
    if (logger == 0) {
        return;
    }

    logger->sink = sink;
    logger->context = context;
}

void vitasdkplus_log_write(
    const VitaSDKPlusLogger *logger,
    VitaSDKPlusLogLevel level,
    const char *message,
    size_t message_size)
{
    if (logger == 0 || logger->sink == 0 || message == 0) {
        return;
    }

    logger->sink(logger->context, level, message, message_size);
}

const char *vitasdkplus_log_level_name(VitaSDKPlusLogLevel level)
{
    switch (level) {
        case VITASDKPLUS_LOG_DEBUG:
            return "DEBUG";
        case VITASDKPLUS_LOG_INFO:
            return "INFO";
        case VITASDKPLUS_LOG_WARNING:
            return "WARNING";
        case VITASDKPLUS_LOG_ERROR:
            return "ERROR";
        default:
            return "UNKNOWN";
    }
}
