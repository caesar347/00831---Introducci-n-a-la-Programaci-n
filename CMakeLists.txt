cmake_minimum_required(VERSION 3.16)
project(RegistroEstudiantes LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(registro_estudiantes src/main.cpp)

if(MSVC)
  target_compile_options(registro_estudiantes PRIVATE /W4 /utf-8)
else()
  target_compile_options(registro_estudiantes PRIVATE -Wall -Wextra -Wpedantic)
endif()
