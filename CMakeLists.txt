cmake_minimum_required(VERSION 3.20)
project(ConciseLang LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(conciselang_synth INTERFACE)
add_library(conciselang::synth ALIAS conciselang_synth)
target_include_directories(conciselang_synth INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(conciselang_c src/conciselang_c.cpp)
target_link_libraries(conciselang_c PRIVATE conciselang::synth)

install(TARGETS conciselang_c RUNTIME DESTINATION bin)
