cmake_minimum_required(VERSION 3.16)

project(VitaSDKPlus VERSION 0.1.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

set(VITASDKPLUS_PLATFORM "host" CACHE STRING "Target platform: host, vita-arm, allegrex, or mep")
set_property(CACHE VITASDKPLUS_PLATFORM PROPERTY STRINGS host vita-arm allegrex mep)
option(VITASDKPLUS_BUILD_EXAMPLES "Build the selected platform example" OFF)
option(VITASDKPLUS_BUILD_TESTS "Build the portable logger tests" OFF)
set(VITASDKPLUS_VVNZRUNNER_ROOT "" CACHE PATH "Optional checkout of GrapheneCt/VVNZRunner")

add_library(vitasdkplus_core STATIC src/log.c)
add_library(VitaSDKPlus::Core ALIAS vitasdkplus_core)
target_include_directories(vitasdkplus_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_compile_features(vitasdkplus_core PUBLIC c_std_99)
set_target_properties(vitasdkplus_core PROPERTIES
    OUTPUT_NAME vitasdkplus
    EXPORT_NAME Core
    C_STANDARD 99
    C_STANDARD_REQUIRED YES
    C_EXTENSIONS NO
)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    if(VITASDKPLUS_PLATFORM STREQUAL "mep")
        # VVNZRunner bundles GCC 4.5.4, which does not recognize -Wpedantic.
        target_compile_options(vitasdkplus_core PRIVATE -Wall)
    else()
        target_compile_options(vitasdkplus_core PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endif()

if(VITASDKPLUS_BUILD_EXAMPLES)
    if(VITASDKPLUS_PLATFORM STREQUAL "vita-arm")
        add_executable(vitasdkplus_compat_example examples/vita/compat.c)
        target_link_libraries(vitasdkplus_compat_example PRIVATE VitaSDKPlus::Core SceCompat_stub)

        if(VITASDKPLUS_VVNZRUNNER_ROOT)
            set(_vvnz_header "${VITASDKPLUS_VVNZRUNNER_ROOT}/VVNZRunner/include")
            set(_vvnz_library "${VITASDKPLUS_VVNZRUNNER_ROOT}/VVNZRunner/libVVNZRunner_vitasdk/libVVNZRunner_stub.a")
            if(NOT EXISTS "${_vvnz_header}/vvnzrunner.h" OR NOT EXISTS "${_vvnz_library}")
                message(FATAL_ERROR "VITASDKPLUS_VVNZRUNNER_ROOT must point to a VVNZRunner checkout with VitaSDK stubs")
            endif()
            add_library(VitaSDKPlus::VVNZRunner STATIC IMPORTED GLOBAL)
            set_target_properties(VitaSDKPlus::VVNZRunner PROPERTIES
                IMPORTED_LOCATION "${_vvnz_library}"
                INTERFACE_INCLUDE_DIRECTORIES "${_vvnz_header};${CMAKE_CURRENT_SOURCE_DIR}/include/vitasdkplus/compat"
            )
            add_executable(vitasdkplus_venezia_example examples/vita/venezia_client.c)
            target_link_libraries(vitasdkplus_venezia_example PRIVATE VitaSDKPlus::Core VitaSDKPlus::VVNZRunner)
        endif()
    elseif(VITASDKPLUS_PLATFORM STREQUAL "allegrex")
        find_program(VITASDKPLUS_PSP_CONFIG NAMES psp-config HINTS "$ENV{PSPDEV}/bin")
        if(NOT VITASDKPLUS_PSP_CONFIG)
            message(FATAL_ERROR "psp-config was not found in PSPDEV/bin or PATH")
        endif()
        execute_process(
            COMMAND "${VITASDKPLUS_PSP_CONFIG}" --pspsdk-path
            OUTPUT_VARIABLE VITASDKPLUS_PSPSDK_ROOT
            OUTPUT_STRIP_TRAILING_WHITESPACE
            RESULT_VARIABLE VITASDKPLUS_PSP_CONFIG_RESULT
        )
        if(NOT VITASDKPLUS_PSP_CONFIG_RESULT EQUAL 0 OR NOT EXISTS "${VITASDKPLUS_PSPSDK_ROOT}/include/pspdebug.h")
            message(FATAL_ERROR "psp-config did not return a usable PSPSDK path")
        endif()
        add_executable(vitasdkplus_allegrex_example examples/allegrex/main.c)
        target_include_directories(vitasdkplus_allegrex_example PRIVATE "${VITASDKPLUS_PSPSDK_ROOT}/include")
        target_link_directories(vitasdkplus_allegrex_example PRIVATE "${VITASDKPLUS_PSPSDK_ROOT}/lib")
        target_link_libraries(vitasdkplus_allegrex_example PRIVATE
            VitaSDKPlus::Core pspdebug pspdisplay pspge)
        set_target_properties(vitasdkplus_allegrex_example PROPERTIES SUFFIX ".elf")
    elseif(VITASDKPLUS_PLATFORM STREQUAL "mep")
        if(NOT VITASDKPLUS_MEP_RUNTIME_INCLUDE_DIR OR
           NOT EXISTS "${VITASDKPLUS_MEP_RUNTIME_INCLUDE_DIR}/stdint.h")
            message(FATAL_ERROR
                "MeP examples require VVNZRunner's firmware_core/include directory "
                "(set VITASDKPLUS_MEP_RUNTIME_INCLUDE_DIR).")
        endif()
        add_library(vitasdkplus_mep_example OBJECT examples/mep/rpc_add.c)
        target_include_directories(vitasdkplus_mep_example PRIVATE
            "${VITASDKPLUS_MEP_RUNTIME_INCLUDE_DIR}")
        target_link_libraries(vitasdkplus_mep_example PRIVATE VitaSDKPlus::Core)
    else()
        message(FATAL_ERROR "VITASDKPLUS_BUILD_EXAMPLES requires a target toolchain and VITASDKPLUS_PLATFORM")
    endif()
endif()

if(VITASDKPLUS_BUILD_TESTS)
    include(CTest)
    add_executable(vitasdkplus_log_test tests/log_test.c)
    target_link_libraries(vitasdkplus_log_test PRIVATE VitaSDKPlus::Core)
    add_test(NAME vitasdkplus.log COMMAND vitasdkplus_log_test)
endif()

install(TARGETS vitasdkplus_core
    EXPORT VitaSDKPlusTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT VitaSDKPlusTargets
    FILE VitaSDKPlusTargets.cmake
    NAMESPACE VitaSDKPlus::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/VitaSDKPlus
)
configure_package_config_file(
    cmake/VitaSDKPlusConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/VitaSDKPlusConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/VitaSDKPlus
)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/VitaSDKPlusConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)
install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/VitaSDKPlusConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/VitaSDKPlusConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/VitaSDKPlus
)
