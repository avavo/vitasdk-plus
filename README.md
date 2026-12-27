# VitaSDK+

VitaSDK+ is a small, open-source integration SDK for software built across the
three programmable processors documented by the Vita homebrew projects:

| Target | Toolchain | Runtime interface |
| --- | --- | --- |
| ARM Cortex-A9 | VitaSDK (`arm-vita-eabi-*`) | VitaSDK headers and system stubs |
| MIPS Allegrex | PSPDEV / PSPSDK (`psp-*`) | PSPSDK; Vita execution uses the separate VitaMips project |
| Toshiba MeP / Venezia | MeP GCC 4.5.4 from VVNZRunner | VVNZRunner userland RPC and memory mapping API |

This repository provides CMake cross-toolchain files, a portable static logging
library with C and C++ compatible headers, compile examples, package exports,
and GitHub Actions jobs. It uses the upstream SDKs as external dependencies and
does not replace or write into an existing VitaSDK or PSPDEV installation.

## Scope and status

VitaSDK+ does not ship a new compiler. The CMake files select the compilers from
the upstream installations: VitaSDK for ARM, PSPDEV for Allegrex, and the MeP
toolchain included in a VVNZRunner checkout. The MeP binary bundle is currently
Windows-hosted. The cross-compiled MeP example is an object library intended to
be linked into a custom Venezia firmware image.

The SDK does not provide a single shared-memory or RPC abstraction across all
three processors. The hardware paths differ, so the examples use the upstream
interfaces directly:

* `sceCompat*` from VitaSDK for the PSP compatibility processor.
* `vnzBridge*` from VVNZRunner for Venezia RPC and mapped memory.
* PSPSDK for building Allegrex programs.

VitaMips has no license file or declared repository license. Its source is not
copied or redistributed here. The Allegrex sample builds with PSPSDK; using it
as a custom Vita payload requires the separately obtained VitaMips workflow and
its documented system setup. The VitaSDK+ compatibility example only starts
and stops the public SceCompat session API; it does not claim to load a custom
payload.

## Install the upstream toolchains

Keep each upstream installation in its own directory. The CMake files below
only need their compiler directories on `PATH` and the matching environment
variable set.

### VitaSDK for ARM

Follow the official [VitaSDK bootstrap instructions](https://github.com/vitasdk/vdpm#getting-started).
For a new local installation on Linux or macOS:

```sh
git clone https://github.com/vitasdk/vdpm.git
cd vdpm
./bootstrap-vitasdk.sh --install-dir "$HOME/vitasdk"
export VITASDK="$HOME/vitasdk"
export PATH="$VITASDK/bin:$PATH"
```

On Windows, use `bootstrap-vitasdk.ps1` and set `VITASDK` to that installation.
VitaSDK+ does not change the default VitaSDK install path.

### PSPDEV / PSPSDK for Allegrex

Install a PSPDEV release using the [official PSPDEV instructions](https://github.com/pspdev/pspdev#up-and-running),
then set `PSPDEV` and add its `bin` directory to `PATH`:

```sh
export PSPDEV="$HOME/pspdev"
export PATH="$PSPDEV/bin:$PATH"
```

The Allegrex GitHub Actions job uses the upstream `pspdev/pspdev:v20261203`
container.

### VVNZRunner MeP toolchain

On Windows, check out [VVNZRunner](https://github.com/GrapheneCt/VVNZRunner)
and add `Venezia/firmware/toolchain/mep/bin` to `PATH`. The CMake file can also
find it through `VITASDKPLUS_MEP_TOOLCHAIN_ROOT` or `VVNZRUNNER_ROOT`:

```powershell
$env:VVNZRUNNER_ROOT = (Resolve-Path .\VVNZRunner).Path
$env:VITASDKPLUS_MEP_TOOLCHAIN_ROOT = "$env:VVNZRUNNER_ROOT\Venezia\firmware\toolchain\mep"
$env:Path = "$env:VITASDKPLUS_MEP_TOOLCHAIN_ROOT\bin;$env:Path"
```

VVNZRunner documents the bundle as GCC 4.5.4 and binutils 2.27 for `mep-elf`.
The toolchain file detects VVNZRunner's `firmware_core/include` directory for
the target's exact-width integer types. Set `VITASDKPLUS_MEP_RUNTIME_INCLUDE_DIR`
if that directory is elsewhere in your checkout.
VitaSDK+ does not copy the binaries into its release artifacts.

## Build

Build the portable library and run its host test:

```sh
cmake -S . -B build-host -DVITASDKPLUS_BUILD_TESTS=ON
cmake --build build-host --parallel
ctest --test-dir build-host --output-on-failure
c++ -std=c++11 -Iinclude -fsyntax-only tests/header_cpp.cpp
```

Build the ARM static library and the SceCompat sample:

```sh
cmake -S . -B build-vita \
  -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/vita-arm.cmake \
  -DVITASDKPLUS_PLATFORM=vita-arm \
  -DVITASDKPLUS_BUILD_EXAMPLES=ON
cmake --build build-vita --parallel
cmake --install build-vita --prefix "$HOME/vitasdk-plus-arm"
```

Build the Allegrex static library and sample ELF:

```sh
cmake -S . -B build-allegrex \
  -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/allegrex.cmake \
  -DVITASDKPLUS_PLATFORM=allegrex \
  -DVITASDKPLUS_BUILD_EXAMPLES=ON
cmake --build build-allegrex --parallel
```

Build the MeP static library and RPC handler object from PowerShell:

```powershell
cmake -S . -B build-mep `
  -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/mep.cmake `
  -DVITASDKPLUS_PLATFORM=mep `
  -DVITASDKPLUS_BUILD_EXAMPLES=ON
cmake --build build-mep --config Release
```

Each build directory produces its own `libvitasdkplus.a`. Install into a
separate prefix to keep the original SDK installation untouched.

## Use the installed CMake package

```cmake
find_package(VitaSDKPlus CONFIG REQUIRED)
target_link_libraries(my_application PRIVATE VitaSDKPlus::Core)
```

To build the included Vita-side Venezia RPC example, set
`VITASDKPLUS_VVNZRUNNER_ROOT` to a local VVNZRunner checkout while configuring
this repository. CMake adds an imported `VitaSDKPlus::VVNZRunner` target for
that build and compiles `examples/vita/venezia_client.c`. The sample expects
`app0:vnzimg.bin` to be a custom firmware image that implements RPC 456. The
installed `VitaSDKPlus::Core` package does not bundle VVNZRunner. See
[the Venezia example notes](examples/venezia/README.md).

## Memory and hardware limits

The relevant upstream boundaries are collected in
[docs/memory-coherence.md](docs/memory-coherence.md). Hardware-only checks and
the exact scope of compile validation are listed in
[docs/hardware-validation.md](docs/hardware-validation.md).

## Upstream projects and licenses

See [THIRD_PARTY.md](THIRD_PARTY.md) for the source and license review. VitaSDK+
does not include upstream toolchain binaries or VitaMips source.
