cmake_minimum_required(VERSION 4.3)
project(trabalho_POO)

set(CMAKE_CXX_STANDARD 20)

add_executable(trabalho_POO main.cpp
        Ecra.h
        Ecra.cpp
        Settings.h
        Apresentacao.h
        Apresentacao.cpp
        Fabrica.h
        Fabrica.cpp
        Terreno.cpp
        Terreno.h
        Posicao.cpp
        Posicao.h
        Item.cpp
        Item.h
        Maquina.cpp
        Engenheiro.h
        Engenheiro.cpp
        Maquina.h
        Comandos.cpp
        Comandos.h
        Simulador.cpp
        Simulador.h
)
