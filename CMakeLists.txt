cmake_minimum_required(VERSION 3.16)
project(LogicVisualizer)

set(CMAKE_CXX_STANDARD 20)

# Вказуємо, що це збірка для WebAssembly за допомогою Emscripten
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -s BINDINGS=1 -s MODULARIZE=1 -s EXPORT_ES6=1 -s EXPORT_NAME='createLogicModule'")

add_executable(logic_core logic_core.cpp)
