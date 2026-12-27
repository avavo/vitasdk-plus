#include <stdint.h>

#include <vitasdkplus/log.h>

/* Compile this handler into a custom Venezia firmware RPC table. */
int32_t vitasdkplus_example_add_rpc(
    uint32_t arg1,
    uint32_t arg2,
    uint32_t arg3,
    uint32_t arg4)
{
    (void)arg3;
    (void)arg4;
    return (int32_t)(arg1 + arg2);
}
