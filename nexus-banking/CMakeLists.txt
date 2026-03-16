cmake_minimum_required(VERSION 3.16)
project(NexusBanking VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Output binary to build/
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

include_directories(include)

set(SOURCES
    src/main.cpp
    src/Bank.cpp
    src/Account.cpp
    src/User.cpp
    src/VirtualCard.cpp
    src/Transaction.cpp
    src/Analytics.cpp
)

add_executable(nexus_banking ${SOURCES})

target_compile_options(nexus_banking PRIVATE -Wall -Wextra)

message(STATUS "Nexus Banking System configured.")
message(STATUS "Build with: cmake --build .")
