# Hardware validation

GitHub Actions can verify that the library, headers, examples, and cross-target
objects compile with the upstream toolchains. Compilation does not validate
runtime behavior on a PS Vita.

The following checks require a physical Vita and compatible system software:

* Starting and stopping `sceCompat` and observing the expected PSP-emulator
  state.
* CDRAM allocation and cache handoff between the ARM application and MIPS.
* Running a custom Allegrex payload through the separately obtained VitaMips
  workflow. VitaSDK+ does not include the VitaMips launcher or its kernel code.
* Loading custom MeP firmware with VVNZRunner, confirming Venezia is idle,
  executing an RPC, mapping ARM memory, and restoring the stock firmware.
* Measuring performance, cache behavior, interrupt behavior, and any
  system-software-specific restrictions.

The `vitasdkplus_compat_example` only exercises the declared SceCompat
init/start/status/stop/uninit calls. The Venezia client sample requires a
custom image implementing RPC 456. The MeP handler example is a compile target
for integration into a custom firmware RPC table; it is not a complete
Venezia firmware image.
