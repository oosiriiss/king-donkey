cmake_minimum_required(VERSION 3.10)
project(king_donkey C)

set(CMAKE_C_STANDARD 11)

include(FetchContent)
FetchContent_Declare(
    SDL2
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG        fb1497566c5a05e2babdcf45ef0ab5c7cca2c4ae # 2.30.2 
)
set(SDL_TEST OFF CACHE BOOL "Disable SDL tests" FORCE)
FetchContent_MakeAvailable(SDL2)

add_executable(king_donkey src/main.c
        src/game.c
        src/collision.c
        src/render/render_game.c
        src/render/asset_manager.c
        src/render/animation.c
        src/util/Array.c
        src/util/utils.c
        src/util/geometry.c
        src/entity/barrel.c
        src/entity/ladder.c
        src/entity/platform.c
        src/entity/gorilla.c
        src/render/render_util.c
        src/render/render_manager.c
        src/screens/menu.c
        src/leaderboard.c
        src/screens/leaderboard_screen.c
        src/screens/choose_level.c
        src/entity/bonus_item.c
        src/level.c
)

target_include_directories(king_donkey
 PUBLIC
 "${PROJECT_SOURCE_DIR}/src"
 "${PROJECT_SOURCE_DIR}/vendor/SDL2-msvc/include"
)

target_link_libraries(king_donkey PRIVATE SDL2::SDL2main SDL2::SDL2)
