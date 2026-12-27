set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR mep)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(VITASDKPLUS_PLATFORM "mep" CACHE STRING "Toshiba MeP target" FORCE)

if(NOT VITASDKPLUS_MEP_TOOLCHAIN_ROOT)
    if(DEFINED ENV{VITASDKPLUS_MEP_TOOLCHAIN_ROOT})
        set(VITASDKPLUS_MEP_TOOLCHAIN_ROOT "$ENV{VITASDKPLUS_MEP_TOOLCHAIN_ROOT}")
    elseif(DEFINED ENV{VVNZRUNNER_ROOT})
        set(VITASDKPLUS_MEP_TOOLCHAIN_ROOT "$ENV{VVNZRUNNER_ROOT}/Venezia/firmware/toolchain/mep")
    endif()
endif()

set(VITASDKPLUS_MEP_RUNTIME_INCLUDE_DIR "" CACHE PATH
    "VVNZRunner firmware_core/include directory for MeP system headers")
if(NOT VITASDKPLUS_MEP_RUNTIME_INCLUDE_DIR AND VITASDKPLUS_MEP_TOOLCHAIN_ROOT)
    get_filename_component(_vitasdkplus_mep_toolchain_parent
        "${VITASDKPLUS_MEP_TOOLCHAIN_ROOT}" DIRECTORY)
    get_filename_component(_vitasdkplus_mep_firmware_root
        "${_vitasdkplus_mep_toolchain_parent}" DIRECTORY)
    set(_vitasdkplus_mep_runtime_include
        "${_vitasdkplus_mep_firmware_root}/firmware_core/include")
    if(EXISTS "${_vitasdkplus_mep_runtime_include}/stdint.h")
        set(VITASDKPLUS_MEP_RUNTIME_INCLUDE_DIR
            "${_vitasdkplus_mep_runtime_include}" CACHE PATH
            "VVNZRunner firmware_core/include directory for MeP system headers" FORCE)
    endif()
endif()

find_program(VITASDKPLUS_MEP_CC NAMES mep-elf-gcc mep-elf-gcc.exe
    HINTS "${VITASDKPLUS_MEP_TOOLCHAIN_ROOT}/bin")
find_program(VITASDKPLUS_MEP_AR NAMES mep-elf-ar mep-elf-ar.exe
    HINTS "${VITASDKPLUS_MEP_TOOLCHAIN_ROOT}/bin")
find_program(VITASDKPLUS_MEP_RANLIB NAMES mep-elf-ranlib mep-elf-ranlib.exe
    HINTS "${VITASDKPLUS_MEP_TOOLCHAIN_ROOT}/bin")
if(NOT VITASDKPLUS_MEP_CC OR NOT VITASDKPLUS_MEP_AR)
    message(FATAL_ERROR "MeP tools not found. Set VITASDKPLUS_MEP_TOOLCHAIN_ROOT to VVNZRunner/Venezia/firmware/toolchain/mep.")
endif()

set(CMAKE_C_COMPILER "${VITASDKPLUS_MEP_CC}" CACHE FILEPATH "MeP C compiler")
set(CMAKE_AR "${VITASDKPLUS_MEP_AR}" CACHE FILEPATH "MeP archiver")
if(VITASDKPLUS_MEP_RANLIB)
    set(CMAKE_RANLIB "${VITASDKPLUS_MEP_RANLIB}" CACHE FILEPATH "MeP ranlib")
endif()
