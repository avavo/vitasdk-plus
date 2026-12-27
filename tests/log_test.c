#include <assert.h>
#include <string.h>

#include <vitasdkplus/log.h>

typedef struct LogCapture {
    VitaSDKPlusLogLevel level;
    size_t size;
    char message[32];
} LogCapture;

static void capture_log(
    void *context,
    VitaSDKPlusLogLevel level,
    const char *message,
    size_t message_size)
{
    LogCapture *capture = (LogCapture *)context;
    assert(message_size < sizeof(capture->message));
    capture->level = level;
    capture->size = message_size;
    memcpy(capture->message, message, message_size);
    capture->message[message_size] = '\0';
}

int main(void)
{
    VitaSDKPlusLogger logger;
    LogCapture capture = { VITASDKPLUS_LOG_DEBUG, 0, { 0 } };

    vitasdkplus_logger_init(&logger, capture_log, &capture);
    vitasdkplus_log_write(&logger, VITASDKPLUS_LOG_WARNING, "ready", 5);
    assert(capture.level == VITASDKPLUS_LOG_WARNING);
    assert(capture.size == 5);
    assert(strcmp(capture.message, "ready") == 0);
    assert(strcmp(vitasdkplus_log_level_name(VITASDKPLUS_LOG_ERROR), "ERROR") == 0);

    vitasdkplus_logger_init(&logger, 0, 0);
    vitasdkplus_log_write(&logger, VITASDKPLUS_LOG_INFO, "ignored", 7);
    return 0;
}
