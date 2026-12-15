cmake_minimum_required(VERSION 3.16)

# For a CMake project that does not use libnima. In your CMakeLists.txt:
#
#   add_subdirectory(osal)
#   add_subdirectory(spif)
#   target_link_libraries(${CMAKE_PROJECT_NAME} nimaltd::spif)
#
# INTERFACE on purpose, the same kind of target libnima writes: spif.c is
# compiled as part of your own target, so it finds main.h and the HAL with your
# include paths and defines. The host tests are a project of their own, in test/.

add_library(spif_lib INTERFACE)
add_library(nimaltd::spif ALIAS spif_lib)

target_sources(spif_lib INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/src/spif.c)
target_include_directories(spif_lib INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_features(spif_lib INTERFACE c_std_11)

# spif waits and locks through osal. Add it to the build as well, with
# add_subdirectory(osal), before or after this one.
target_link_libraries(spif_lib INTERFACE nimaltd::osal)

# The LittleFS port, what libnima's littlefs option brings. Set SPIF_LITTLEFS on
# before add_subdirectory(spif), and add nimaltd/littlefs to the build as well,
# with add_subdirectory(littlefs): it brings lfs.h and the LFS_DEFINES every file
# using it is built with.
option(SPIF_LITTLEFS "Build the LittleFS port, src/spif_lfs.c, with nimaltd::littlefs" OFF)

if(SPIF_LITTLEFS)
    target_sources(spif_lib INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/src/spif_lfs.c)
    target_link_libraries(spif_lib INTERFACE nimaltd::littlefs)
endif()
