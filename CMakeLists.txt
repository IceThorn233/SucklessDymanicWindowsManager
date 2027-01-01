cmake_minimum_required(VERSION 3.20)
project(SucklessDynamicWindowManager VERSION 6.8)

find_package(X11 REQUIRED COMPONENTS Xft Xinerama Xcursor)

set(CMAKE_C_STANDARD 11)
add_executable(dwm)

find_package(PkgConfig REQUIRED)
pkg_check_modules(Fontconfig REQUIRED IMPORTED_TARGET fontconfig)
pkg_check_modules(Freetype2 REQUIRED IMPORTED_TARGET freetype2)

target_sources(dwm PRIVATE dwm.c drw.c util.c)
if(CMAKE_VERSION VERSION_GREATER_EQUAL 4.1)
    target_sources(dwm PRIVATE FILE_SET HEADERS FILES drw.h util.h)
endif()

target_link_libraries(
    dwm PRIVATE X11::X11 X11::Xft X11::Xinerama X11::Xcursor
                PkgConfig::Freetype2)
target_compile_definitions(
    dwm PRIVATE "VERSION=\"${PROJECT_VERSION}\"" _DEFAULT_SOURCE _BSD_SOURCE
                _XOPEN_SOURCE=700L XINERAMA)

target_compile_options(dwm PRIVATE -Wno-deprecated-declarations -pedantic)
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/config.h")
    execute_process(
        COMMAND "${CMAKE_COMMAND}" -E copy
                "${CMAKE_CURRENT_SOURCE_DIR}/Configuration.Definition.h"
                "${CMAKE_CURRENT_SOURCE_DIR}/config.h")
endif()

install(TARGETS dwm)
install(FILES dwm.1 DESTINATION "share/man/man1")
install(FILES dwm.desktop DESTINATION "share/xsessions")
