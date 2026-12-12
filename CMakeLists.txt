cmake_minimum_required(VERSION 3.10)
project(kamus_easter_egg CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL2 REQUIRED)

set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/libs/imgui)

set(KAMUS_SOURCES
    src/main.cpp
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_impl_sdl2.cpp
    ${IMGUI_DIR}/imgui_impl_sdlrenderer2.cpp
)

if(WIN32)
    add_executable(kamus WIN32 ${KAMUS_SOURCES})
else()
    add_executable(kamus ${KAMUS_SOURCES})
endif()

target_include_directories(kamus PRIVATE
    ${SDL2_INCLUDE_DIRS}
    ${IMGUI_DIR}
    ${CMAKE_SOURCE_DIR}/include
)

if(MINGW)
    target_link_libraries(kamus PRIVATE mingw32)
endif()
if(TARGET SDL2::SDL2main)
    target_link_libraries(kamus PRIVATE SDL2::SDL2main)
endif()
if(TARGET SDL2::SDL2)
    target_link_libraries(kamus PRIVATE SDL2::SDL2)
else()
    target_link_libraries(kamus PRIVATE ${SDL2_LIBRARIES})
endif()

if(MSVC)
    target_compile_options(kamus PRIVATE /W3)
else()
    target_compile_options(kamus PRIVATE -Wall -Wextra)
endif()