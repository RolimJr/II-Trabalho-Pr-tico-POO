cmake_minimum_required(VERSION 3.16)
project(clube LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Portao de avisos da Unidade I
set(PORTAO
    -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align
    -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion
    -Wformat=2 -Werror)

# As classes: biblioteca sem nenhum std::cout
add_library(clube_lib
    src/integrante.cpp
    src/jogador.cpp
    src/tecnico.cpp
    src/preparador_fisico.cpp
    src/elenco.cpp)
target_include_directories(clube_lib PUBLIC include)
target_compile_options(clube_lib PRIVATE ${PORTAO})

# O programa de demonstracao
add_executable(clube_demo src/main.cpp)
target_link_libraries(clube_demo PRIVATE clube_lib)
target_compile_options(clube_demo PRIVATE ${PORTAO})
