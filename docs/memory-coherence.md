# Memory and cache notes

VitaSDK+ does not treat all processor memory as one coherent address space.
Use the platform APIs and constraints below for the path being used.

## ARM and Allegrex through SceCompat

The VitaSDK `psp2/compat.h` header declares `SceCompatCdram`, which contains
cached and uncached ARM pointers, and `sceCompatCache()` with invalidate and
writeback modes. Use those values and operations for CDRAM handoff. Do not
pass a cached pointer to the MIPS side as if it were a PSP virtual address.

VitaMips documents a 64 MiB CDRAM allocation for its current `sceCompat`
workflow. The public `sceCompatAllocCdramWithHole()` call does not accept an
arbitrary allocation size. The sample does not reserve that memory or claim
that it can reduce the allocation.

The public SceCompat declarations expose compatibility start/stop, CDRAM
allocation, and cache operations. They do not define a general MIPS RPC
protocol. VitaMips's custom-payload mechanism is a separate workflow and is
not embedded here.

## ARM and Venezia MeP through VVNZRunner

VVNZRunner documents a 128 KiB shared SPRAM window. Its RPC slots, descriptor,
payload area, and DMA communication heap are owned by the wrapper; firmware
must not repurpose those ranges.

* SPRAM payload mode is limited to `0x500` bytes.
* DMA payload mode is limited to `0x10000` bytes.
* Custom RPC IDs must be below `0x1F0`; IDs `0x1F0` and above are reserved by
  VVNZRunner.
* `vnzBridgeMapMemory()` requires both address and size to be 256-byte aligned.
  Unmap with the same address, size, and access mode after MeP has finished.
  For writable mappings, VVNZRunner invalidates ARM data cache and L2 while
  unmapping.
* Venezia's firmware image is loaded into a 4 MiB memblock at physical
  `0x40800000`. It must be non-empty and no larger than `0x400000` bytes.
* Firmware replacement cold-boots Venezia. The original session state is not
  preserved. The processor must be idle before `vnzBridgeInit()`.

For buffers that exceed SPRAM payload size, map an ARM buffer through
`vnzBridgeMapMemory()` or use the documented DMA mode. The returned Venezia
address is for the MeP firmware and must not be dereferenced by ARM code.

## Cross-processor protocol

No generic ring buffer is supplied. The available memory, cache, and RPC
contracts are different for SceCompat and Venezia; a common protocol would
need to define and validate processor-specific cache maintenance and ownership.
