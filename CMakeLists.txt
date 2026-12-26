# metal_slug_3 - ReXGlue Recompiled Project
#
# SDK boilerplate lives in generated/rexglue.cmake.

cmake_minimum_required(VERSION 3.25)
project(metal_slug_3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(generated/rexglue.cmake)

# Sources
set(METALSLUG3_SOURCES
    src/main.cpp
    src/game_menu.cpp
    src/crash_handler.cpp
    src/package_setup.cpp
    src/usbcam_stubs.cpp
)

if(WIN32)
    add_executable(metal_slug_3 WIN32 ${METALSLUG3_SOURCES})
else()
    add_executable(metal_slug_3 ${METALSLUG3_SOURCES})
endif()

rexglue_setup_target(metal_slug_3 GPU_PLUGINS xenos)

# Linker map: turns crash-report offsets (metal_slug_3.exe+0x...) into
# recompiled function names.
if(WIN32)
    target_link_options(metal_slug_3 PRIVATE "LINKER:/MAP:${CMAKE_BINARY_DIR}/metal_slug_3.map")
endif()
