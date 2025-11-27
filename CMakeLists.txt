cmake_minimum_required(VERSION 3.22)
project(MachineProgrammingAssignment2 C)

set(CMAKE_C_STANDARD 99)
set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -static-libstdc++ -static-libgcc")

add_executable(MachineProgrammingAssignment2 main.c LinkedLists.h Command.h Game.h function.c)