# Venezia RPC example

`examples/vita/venezia_client.c` is an ARM-side caller using the actual
VVNZRunner userland API. It injects `app0:vnzimg.bin`, submits RPC 456 with two
scalar arguments, reads the RPC return value, and restores the stock
Venezia firmware.

The paired MeP function is in `examples/mep/rpc_add.c`. It must be registered
as RPC 456 in a custom firmware image. The function is compiled by the MeP
toolchain, but VitaSDK+ does not supply the surrounding RPC server, linker
layout, or firmware image.

The [VVNZRunner HelloDraw sample](https://github.com/GrapheneCt/VVNZRunner/tree/main/samples/HelloDraw)
is the upstream end-to-end reference for building a custom MeP firmware,
mapping memory, issuing RPCs, and running code on Venezia. Its README documents
the firmware base and build requirements.

To build the ARM caller, set `VITASDKPLUS_VVNZRUNNER_ROOT` to a checkout of
VVNZRunner and configure with the `vita-arm` toolchain file. The checkout must
contain `VVNZRunner/include/vvnzrunner.h` and
`VVNZRunner/libVVNZRunner_vitasdk/libVVNZRunner_stub.a`.

The application requires the VVNZRunner kernel plugin on the Vita. Firmware
replacement is exclusive, requires Venezia to be idle, and cold-boots the
processor. Call `vnzBridgeTerm()` to restore the original firmware.
