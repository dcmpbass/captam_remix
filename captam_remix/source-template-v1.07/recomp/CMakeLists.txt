# v1.04 — Build the locally regenerated title with the installed ReXGlue SDK, the file read fix and optional ultrawide hooks.
cmake_minimum_required(VERSION 3.25)
project(capam LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(rexglue 0.13.0 REQUIRED CONFIG)

rexglue_project(capam OUTPUT_DIR generated/default)
add_executable(capam src/main.cpp src/shutdown_guard.cpp src/capwide_host_v1_00.cpp src/xctd_order_v1_01.cpp)
rexglue_setup_target(capam)
# The ultrawide host hook reads the window size through SDL3.
target_link_libraries(capam PRIVATE SDL3::SDL3-shared)

option(CAPAM_SWAPIN "Enable the reviewed integer overrides" OFF)
option(CAPAM_SWAPIN_FLOAT "Enable the reviewed floating-point overrides" OFF)
set(CAPAM_SWAPIN_FILE "" CACHE FILEPATH "Reviewed integer override source")
set(CAPAM_SWAPIN_FLOAT_FILE "" CACHE FILEPATH "Reviewed floating-point override source")
if(CAPAM_SWAPIN_FLOAT AND NOT CAPAM_SWAPIN)
    message(FATAL_ERROR "CAPAM_SWAPIN_FLOAT requires CAPAM_SWAPIN")
endif()
if(CAPAM_SWAPIN)
    target_sources(capam_recompiled PRIVATE "${CAPAM_SWAPIN_FILE}")
endif()
if(CAPAM_SWAPIN_FLOAT)
    target_sources(capam_recompiled PRIVATE "${CAPAM_SWAPIN_FLOAT_FILE}")
endif()
