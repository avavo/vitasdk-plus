# Third-party projects

VitaSDK+ was reviewed against these upstream projects before implementation.
Their code is used through installed toolchains, headers, link stubs, or
documented APIs. No source files from these projects are copied into this
repository.

| Project | Use | License review |
| --- | --- | --- |
| [VitaSDK buildscripts](https://github.com/vitasdk/buildscripts) and [vita-headers](https://github.com/vitasdk/vita-headers) | ARM compiler and Vita system headers/stubs | `vita-headers` declares MIT; the buildscripts repository declares MIT |
| [PSPSDK](https://github.com/pspdev/pspsdk) and [PSPDEV](https://github.com/pspdev/pspdev) | Allegrex compiler, headers, libraries, and packaging tools | PSPSDK uses a BSD-compatible license; `tools/PrxEncrypter` has a separate GPL-3.0 license and is not used here |
| [VitaMips](https://github.com/TheOfficialFloW/VitaMips) | Reference for the custom Allegrex payload workflow | No repository license was found; no source or binary is copied or redistributed |
| [VVNZRunner](https://github.com/GrapheneCt/VVNZRunner) | MeP compiler bundle, Vita-side RPC API, and hardware behavior reference | The repository declares MIT; its toolchain bundle remains an external dependency |

All VitaSDK+ source and examples in this repository are distributed under the
MIT License in `LICENSE`. The licenses of external projects continue to apply
to their own source, headers, libraries, and binaries.
