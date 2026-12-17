cmake_minimum_required(VERSION 3.20)
project(POO_TP)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(POO_TP main.cpp
        Settings.h
        Ecra.h Ecra.cpp
        Item.h Item.cpp
        FilaItens.h FilaItens.cpp
        Terreno.h Terreno.cpp
        Engenheiro.h Engenheiro.cpp
        Maquina.h Maquina.cpp
        Fabrica.h Fabrica.cpp
        Comando.h Comando.cpp
        Simulador.h Simulador.cpp)
