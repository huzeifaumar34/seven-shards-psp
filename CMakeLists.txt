cmake_minimum_required(VERSION 3.5)
project(SevenShards CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra -fno-exceptions -fno-rtti)

# Lógica do jogo: não depende de SDL (testável no PC).
add_library(sevenshards_logica STATIC
    src/mapa.cpp src/jogador.cpp src/criatura.cpp src/jogo.cpp)
target_include_directories(sevenshards_logica PUBLIC src)

find_package(SDL2 REQUIRED)
if(TARGET SDL2::SDL2)
    set(SS_SDL_LIBS SDL2::SDL2)
    if(TARGET SDL2::SDL2main)
        set(SS_SDL_LIBS SDL2::SDL2main SDL2::SDL2)
    endif()
else()
    include_directories(${SDL2_INCLUDE_DIRS})
    set(SS_SDL_LIBS ${SDL2_LIBRARIES})
endif()

add_executable(SevenShards src/main.cpp src/render.cpp)
target_link_libraries(SevenShards PRIVATE sevenshards_logica ${SS_SDL_LIBS})

if(PSP)
    target_compile_definitions(SevenShards PRIVATE SS_PSP=1)
    target_link_libraries(SevenShards PRIVATE psppower)
    create_pbp_file(
        TARGET SevenShards
        TITLE "Seven Shards"
        ICON_PATH NULL
        BACKGROUND_PATH NULL
        PREVIEW_PATH NULL
    )
else()
    # Testes da lógica, só no PC:  cmake -S . -B build && cmake --build build && ./build/teste_logica
    add_executable(teste_logica tests/teste_logica.cpp)
    target_link_libraries(teste_logica PRIVATE sevenshards_logica)
endif()
