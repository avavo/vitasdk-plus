#ifndef VITASDKPLUS_LOG_H
#define VITASDKPLUS_LOG_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum VitaSDKPlusLogLevel {
    VITASDKPLUS_LOG_DEBUG = 0,
    VITASDKPLUS_LOG_INFO = 1,
    VITASDKPLUS_LOG_WARNING = 2,
    VITASDKPLUS_LOG_ERROR = 3
} VitaSDKPlusLogLevel;

typedef void (*VitaSDKPlusLogSink)(
    void *context,
    VitaSDKPlusLogLevel level,
    const char *message,
    size_t message_size);

typedef struct VitaSDKPlusLogger {
    VitaSDKPlusLogSink sink;
    void *context;
} VitaSDKPlusLogger;

void vitasdkplus_logger_init(
    VitaSDKPlusLogger *logger,
    VitaSDKPlusLogSink sink,
    void *context);

void vitasdkplus_log_write(
    const VitaSDKPlusLogger *logger,
    VitaSDKPlusLogLevel level,
    const char *message,
    size_t message_size);

const char *vitasdkplus_log_level_name(VitaSDKPlusLogLevel level);

#ifdef __cplusplus
}
#endif

#endif
