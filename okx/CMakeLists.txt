# Outpost Kaloki X: the game, recompiled from the Xbox Live Arcade executable with
# its title update (v2) by the ReXGlue SDK. The launcher is a separate project
# (../launcher) that installs the player's files and starts this program.

cmake_minimum_required(VERSION 3.25)
project(outpost_kaloki_x VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(rexglue 0.12.0 REQUIRED CONFIG)
rexglue_project(outpost_kaloki_x OUTPUT_DIR generated/default)

# Hooks and host code. OBJECT, never STATIC: an archive drops the strong hook
# symbols because the generated code already defines the weak ones.
set(OKX_HOST_SOURCES
    src/settings.cpp
    src/paths.cpp
    src/hooks_input.cpp
    src/hooks_frame.cpp
    src/launcher_link.cpp
    src/shader_prepare.cpp
    src/addons.cpp
    src/achievement_chime.cpp
    src/recomp_achievements.cpp
)
add_library(outpost_kaloki_x_common OBJECT ${OKX_HOST_SOURCES})
rexglue_setup_host_library(outpost_kaloki_x_common)
# Recomp Achievements (recomp_achievements.cpp), when its SDK is there: git submodule third_party/rl-achievements.
set(_rl_ach "${CMAKE_CURRENT_SOURCE_DIR}/../third_party/rl-achievements/sdk")
if(EXISTS "${_rl_ach}/CMakeLists.txt")
  enable_language(C)
  add_subdirectory("${_rl_ach}" rl_achievements EXCLUDE_FROM_ALL)
  target_link_libraries(outpost_kaloki_x_common PRIVATE rl_achievements)
  target_compile_definitions(outpost_kaloki_x_common PRIVATE OKX_RECOMP_ACHIEVEMENTS=1)
else()
  target_compile_definitions(outpost_kaloki_x_common PRIVATE OKX_RECOMP_ACHIEVEMENTS=0)
endif()
# SDL3 is the SDK's own (SDL3.dll / libSDL3.so ship with it): the achievement chime's sound on Linux, and hiding the
# window of the shader warm-up (shader_prepare.cpp).
if(TARGET SDL3::SDL3-shared)
  target_link_libraries(outpost_kaloki_x_common PRIVATE SDL3::SDL3-shared)
elseif(TARGET SDL3::SDL3)
  target_link_libraries(outpost_kaloki_x_common PRIVATE SDL3::SDL3)
else()
  message(FATAL_ERROR "The SDK's SDL3 target is missing")
endif()
target_compile_definitions(outpost_kaloki_x_common PRIVATE OKX_VERSION="${PROJECT_VERSION}"
  OKX_DEV_AIDS=$<CONFIG:RelWithDebInfo>)  # test aids (OKX_DEV_INPUT, OKX_DUMP_IMAGE) in test builds only

if(WIN32)
  add_executable(outpost_kaloki_x WIN32 src/main.cpp src/game.rc)
else()
  add_executable(outpost_kaloki_x src/main.cpp)
  # Libraries shipped beside the program (AppImage, tarball, RecompLauncher's unpacked folder).
  set_target_properties(outpost_kaloki_x PROPERTIES BUILD_RPATH "$ORIGIN;$ORIGIN/lib" INSTALL_RPATH "$ORIGIN;$ORIGIN/lib")
endif()
# outpost_kaloki_x_game: the launcher is outpost_kaloki_x (launcher/CMakeLists.txt), the name players start.
set_target_properties(outpost_kaloki_x PROPERTIES OUTPUT_NAME outpost_kaloki_x_game)
rexglue_setup_target(outpost_kaloki_x)
target_link_libraries(outpost_kaloki_x PRIVATE outpost_kaloki_x_common)
target_compile_definitions(outpost_kaloki_x PRIVATE OKX_VERSION="${PROJECT_VERSION}" OKX_DEV_AIDS=$<CONFIG:RelWithDebInfo>)
string(REPLACE "." "," _okx_commas "${PROJECT_VERSION}")
if(WIN32)
  set_source_files_properties(src/game.rc PROPERTIES COMPILE_DEFINITIONS "OKX_VERSION_COMMAS=${_okx_commas},0")
endif()
