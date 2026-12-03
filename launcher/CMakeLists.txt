# Outpost Kaloki X's launcher: TRG Launcher 3.0 (one game), portable, with RecompLauncher's --prepare and --play.
cmake_minimum_required(VERSION 3.20)
project(okx_launcher VERSION 2.0.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(TRG_LAUNCHER_STANDALONE ON CACHE BOOL "" FORCE)
set(TRG_LAUNCHER_2 ON CACHE BOOL "" FORCE)
set(TRG_LAUNCHER_3 ON CACHE BOOL "" FORCE)
set(TRG_LAUNCHER_BUILD_DEMO OFF CACHE BOOL "" FORCE)
set(TRG_LAUNCHER2_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
set(TRG_LAUNCHER3_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
# Windows: SDL2 in SDL2.dll beside the launcher, not inside it (antivirus: see TRG_LAUNCHER_SDL2_SHARED).
if(WIN32)
  set(TRG_LAUNCHER_SDL2_SHARED ON CACHE BOOL "" FORCE)
endif()
add_subdirectory(../third_party/trg-launcher trg-launcher)

string(REPLACE "." "," _commas "${PROJECT_VERSION}")
if(WIN32)
  add_executable(outpost_kaloki_x_launcher WIN32 src/project.cpp src/launcher.rc)
else()
  add_executable(outpost_kaloki_x_launcher src/project.cpp)
endif()
target_link_libraries(outpost_kaloki_x_launcher PRIVATE trg::launcher3)
if(WIN32)
  target_link_libraries(outpost_kaloki_x_launcher PRIVATE shell32 ole32)  # v1.x's Documents folder (project.cpp)
endif()
# The launcher is the program players start: outpost_kaloki_x(.exe), the name v1.x had, so v1.x's updater finds it
# (it installs the folder holding outpost_kaloki_x.exe) and players' shortcuts keep working. The game is
# outpost_kaloki_x_game (okx/CMakeLists.txt).
set_target_properties(outpost_kaloki_x_launcher PROPERTIES OUTPUT_NAME outpost_kaloki_x)
target_compile_definitions(outpost_kaloki_x_launcher PRIVATE PROJECT_VERSION="${PROJECT_VERSION}"
  PROJECT_VERSION_COMMAS=${_commas},0)
if(WIN32)
  add_custom_command(TARGET outpost_kaloki_x_launcher POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL2::SDL2> $<TARGET_FILE_DIR:outpost_kaloki_x_launcher>)
endif()
if(MSVC)
  target_compile_options(outpost_kaloki_x_launcher PRIVATE /W4 /utf-8 /permissive-)
  target_link_options(outpost_kaloki_x_launcher PRIVATE /ENTRY:mainCRTStartup)
endif()
