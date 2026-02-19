cmake_minimum_required(VERSION 4.0)
project(calc)

set(CMAKE_CXX_STANDARD 20)

add_executable(calc main.cpp Token.h Lexer.h Lexer.cpp
        Evaluator.cpp
        Evaluator.h)
