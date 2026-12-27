#include <stdio.h>

#include <vvnzrunner.h>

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
    static const char error_message[] = "vnzBridgeInit failed";
    VnzBridgeExecParam rpc = {
        456,
        20,
        22,
        0,
        VNZ_BRIDGE_EXEC_UARGS_MODE_NONE,
        0,
        0
    };
    int result;

    vitasdkplus_logger_init(&logger, print_log, 0);
    result = vnzBridgeInit("app0:vnzimg.bin");
    if (result < 0) {
        vitasdkplus_log_write(&logger, VITASDKPLUS_LOG_ERROR,
            error_message, sizeof(error_message) - 1u);
        return result;
    }

    result = vnzBridgeExec(&rpc);
    if (result >= 0) {
        printf("RPC 456 returned %d\n", result);
    }
    (void)vnzBridgeTerm();
    return result;
}
