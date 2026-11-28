cmake_minimum_required(VERSION 3.22)
project(Snake2D LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

# raylib 6.2 selects PLATFORM=Web automatically under Emscripten.
# Set it explicitly here so the intended platform is clear and deterministic.
if(EMSCRIPTEN)
    set(PLATFORM Web CACHE STRING "raylib target platform" FORCE)
endif()

include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
FetchContent_Declare(raylib
    URL "https://github.com/raysan5/raylib/archive/refs/tags/6.2.tar.gz"
)
FetchContent_MakeAvailable(raylib)

add_executable(Snake2D
    src/main.c
    src/snake.c
    src/food.c
    src/game.c
    src/storage.c
    src/ui.c
)

target_include_directories(Snake2D PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(Snake2D PRIVATE raylib)

if(MSVC)
    target_compile_options(Snake2D PRIVATE /W4)
else()
    target_compile_options(Snake2D PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(EMSCRIPTEN)
    # Produce build-web/site/index.html plus index.js and index.wasm.
    # GitHub Actions publishes this directory to GitHub Pages.
    set_target_properties(Snake2D PROPERTIES
        OUTPUT_NAME "index"
        SUFFIX ".html"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/site"
    )

    target_link_options(Snake2D PRIVATE
        "-sALLOW_MEMORY_GROWTH=1"
        "-sASSERTIONS=1"
        "-sENVIRONMENT=web"
    )
endif()
