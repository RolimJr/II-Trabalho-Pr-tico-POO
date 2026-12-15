cmake_minimum_required(VERSION 3.16)
project(clube LANGUAGES CXX)

# Liga e desliga a interface grafica: cmake -DCLUBE_GUI=OFF ...
option(CLUBE_GUI "Constroi a interface grafica Qt (clube_gui)" ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Portao de avisos da Unidade I
set(PORTAO
    -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align
    -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion
    -Wformat=2 -Werror)

# O nucleo: biblioteca sem nenhum std::cout e sem nada de Qt
add_library(clube_lib
    src/integrante.cpp
    src/jogador.cpp
    src/tecnico.cpp
    src/preparador_fisico.cpp
    src/entrada.cpp
    src/elenco.cpp)
target_include_directories(clube_lib PUBLIC include)
target_compile_options(clube_lib PRIVATE ${PORTAO})

# O terminal: front-end 1
add_executable(clube_demo terminal/main.cpp)
target_link_libraries(clube_demo PRIVATE clube_lib)
target_compile_options(clube_demo PRIVATE ${PORTAO})

# A GUI: front-end 2. Tudo que e do Qt fica aqui dentro; com CLUBE_GUI=OFF
# o find_package nem e chamado.
if(CLUBE_GUI)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
    set(CMAKE_AUTOMOC ON)

    add_executable(clube_gui gui/main.cpp gui/janela_clube.cpp gui/janela_clube.hpp)
    target_include_directories(clube_gui PRIVATE gui)
    target_link_libraries(clube_gui PRIVATE clube_lib Qt6::Widgets)
    target_compile_options(clube_gui PRIVATE ${PORTAO})
endif()
