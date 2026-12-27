cmake_minimum_required(VERSION 3.20)
project(depotakip CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(uygulama src/main.cpp
        src/para.cpp)
target_include_directories(uygulama PRIVATE include)

if(MSVC)
    target_compile_options(uygulama PRIVATE /W4)
else()
    target_compile_options(uygulama PRIVATE -Wall -Wextra)
endif()

enable_testing()
add_executable(testler tests/testler.cpp
        include/para.h)
target_include_directories(testler PRIVATE include)
add_test(NAME tum_testler COMMAND testler)