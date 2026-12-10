cmake_minimum_required(VERSION 3.10)
project(blackshades CXX)

# The tree is gnu++98: `register` at Source/Maths.h:8 and Source/Quaternions.h:74
# is an error under the default gnu++17 (risk r15). This carries forward the
# retired Makefile's -std=gnu++98 flag (risk r5).
set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_EXTENSIONS ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE "RelWithDebInfo" CACHE STRING
      "Build type: Release, RelWithDebInfo, Debug or MinSizeRel" FORCE)
endif()

find_package(PkgConfig REQUIRED)
pkg_check_modules(DEPS REQUIRED IMPORTED_TARGET
  sdl2 SDL2_image openal vorbisfile vorbis gl)

# Explicit source list mirroring the post-strip SRCS set (Phase 1):
# TGALoader.cpp dropped; AGL_DSp.cpp / Alerts.cpp / Files.cpp never included.
add_executable(blackshades
  Source/Camera.cpp
  Source/Decals.cpp
  Source/Fog.cpp
  Source/Frustum.cpp
  Source/GameDraw.cpp
  Source/GameInitDispose.cpp
  Source/GameLoop.cpp
  Source/GameTick.cpp
  Source/Globals.cpp
  Source/MacInput.cpp
  Source/Main.cpp
  Source/Maths.cpp
  Source/Models.cpp
  Source/Person.cpp
  Source/Quaternions.cpp
  Source/Serialize.cpp
  Source/Skeleton.cpp
  Source/Sprites.cpp
  Source/Support.cpp
  Source/Text.cpp
  Source/Timer.cpp
  Source/Textures.cpp
)

target_include_directories(blackshades PRIVATE Source)
target_compile_options(blackshades PRIVATE -Wall
  "-include" "${CMAKE_CURRENT_SOURCE_DIR}/Source/Support.h")
target_link_libraries(blackshades PRIVATE PkgConfig::DEPS)
# --- Release packaging (Phase 7) ---------------------------------------------
# Version comes from the top-level VERSION file; it is the sole version source
# (no git tags exist, so git-describe would degrade to a bare hash).
file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" BLACKSHADES_VERSION LIMIT_COUNT 1)

set(BLACKSHADES_PACKAGE_DIR "${CMAKE_CURRENT_BINARY_DIR}/blackshades-${BLACKSHADES_VERSION}")
set(BLACKSHADES_TARBALL "${CMAKE_CURRENT_BINARY_DIR}/blackshades-${BLACKSHADES_VERSION}.tar.gz")

# Flat runtime contract: binary + config.txt + README.md + Data/ under one
# versioned directory. config.txt is staged with copy_if_different so the
# packaged copy stays byte-identical to the repo's — the positional reader at
# Source/GameInitDispose.cpp:3891 makes line order/count a hard contract.
add_custom_target(package
  DEPENDS blackshades
  COMMAND ${CMAKE_COMMAND} -E make_directory "${BLACKSHADES_PACKAGE_DIR}"
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
          $<TARGET_FILE:blackshades> "${BLACKSHADES_PACKAGE_DIR}/blackshades"
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
          "${CMAKE_CURRENT_SOURCE_DIR}/config.txt" "${BLACKSHADES_PACKAGE_DIR}/config.txt"
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
          "${CMAKE_CURRENT_SOURCE_DIR}/README.md" "${BLACKSHADES_PACKAGE_DIR}/README.md"
  COMMAND ${CMAKE_COMMAND} -E copy_directory
          "${CMAKE_CURRENT_SOURCE_DIR}/Data" "${BLACKSHADES_PACKAGE_DIR}/Data"
  # Archive from the build dir so members are prefixed blackshades-<VERSION>/;
  # chdir makes member paths version-independent of the working directory.
  COMMAND ${CMAKE_COMMAND} -E chdir "${CMAKE_CURRENT_BINARY_DIR}"
          ${CMAKE_COMMAND} -E tar czf "${BLACKSHADES_TARBALL}"
          "blackshades-${BLACKSHADES_VERSION}"
  COMMENT "Packaging blackshades ${BLACKSHADES_VERSION}"
  VERBATIM
)
