cmake_minimum_required(VERSION 3.16)

project(SB-Chess LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

set(SDLTTF_VENDORED ON)

add_subdirectory(external/SDL EXCLUDE_FROM_ALL)
add_subdirectory(external/SDL_net EXCLUDE_FROM_ALL)
add_subdirectory(external/SDL_ttf EXCLUDE_FROM_ALL)

# --- Jeu ---
add_executable(${PROJECT_NAME}
    src/main.cpp
    src/app.cpp
    src/game.cpp
    src/board.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE src lib)
target_link_libraries(${PROJECT_NAME}
                      PRIVATE SDL3_net::SDL3_net SDL3_ttf::SDL3_ttf SDL3::SDL3)
target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)
target_compile_definitions(${PROJECT_NAME} PRIVATE GAME_TITLE="${PROJECT_NAME}")

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
)

# --- Tests ---
add_executable(test_board
    tests/test_board.cpp
    src/board.cpp
)

target_include_directories(test_board PRIVATE src)
target_compile_options(test_board PRIVATE -Wall -Wextra -fsanitize=address,undefined)
target_link_options(test_board PRIVATE -fsanitize=address,undefined)
