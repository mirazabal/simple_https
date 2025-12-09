cmake_minimum_required(VERSION 3.1)

set(CMAKE_C_STANDARD 11)
project(Minimal_HTTPS VERSION 0.1)
set(Minimal_HTTPS_VERSION 0.1)

find_package(OpenSSL REQUIRED)

add_compile_options("-march=native;-O3;-g;-Wall;-Wextra")

add_subdirectory(client)
add_subdirectory(server)

