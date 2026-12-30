cmake_minimum_required(VERSION 3.16)
project(EditBar LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(EditBar WIN32
    src/main.cpp
    src/taskbar.cpp
    src/config.cpp
)

target_compile_definitions(EditBar PRIVATE
    UNICODE
    _UNICODE
    WIN32_LEAN_AND_MEAN
)

if (MSVC)
    target_compile_options(EditBar PRIVATE /W4 /O2 /utf-8)
else()
    target_compile_options(EditBar PRIVATE -Wall -Wextra -O2 -municode)
    target_link_options(EditBar PRIVATE -mwindows -static-libgcc -static-libstdc++)
endif()

target_link_libraries(EditBar PRIVATE
    user32
    shell32
    advapi32
    comdlg32
)
