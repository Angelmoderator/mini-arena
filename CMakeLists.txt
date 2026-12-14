cmake_minimum_required(VERSION 3.20)
project(mini_arena LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Enable ASan and UBSan" ON)

add_executable(mini_arena
    src/main.cpp
    src/TcpServer.cpp
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(mini_arena PRIVATE -Wall -Wextra -Wpedantic -Wconversion)

    if(ENABLE_SANITIZERS)
        target_compile_options(mini_arena PRIVATE -g -fno-omit-frame-pointer -fsanitize=address,undefined)
        target_link_options(mini_arena PRIVATE -fsanitize=address,undefined)
    endif()
endif()
