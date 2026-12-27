cmake_minimum_required(VERSION 3.20)
project(depotakip CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(cekirdek
        src/para.cpp
        src/tarih.cpp
        src/urun.cpp
        src/gida_urunu.cpp
        src/elektronik.cpp
        src/temizlik.cpp
        src/depo.cpp)
target_include_directories(cekirdek PUBLIC include)
if(MSVC)
    target_compile_options(cekirdek PUBLIC /W4)
else()
    target_compile_options(cekirdek PUBLIC -Wall -Wextra)
endif()

add_executable(uygulama src/main.cpp)
target_link_libraries(uygulama PRIVATE cekirdek)

enable_testing()
add_executable(testler tests/testler.cpp)
target_link_libraries(testler PRIVATE cekirdek)
add_test(NAME tum_testler COMMAND testler)

add_executable(yigin_kuyruk_testleri tests/yigin_kuyruk_deneme.cpp)
target_link_libraries(yigin_kuyruk_testleri PRIVATE cekirdek)
add_test(NAME yigin_kuyruk COMMAND yigin_kuyruk_testleri)