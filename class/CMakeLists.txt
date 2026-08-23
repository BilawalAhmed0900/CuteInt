cmake_minimum_required(VERSION 3.31)
project(CuteInt)

set(CMAKE_CXX_STANDARD 20)

add_library(
        CuteInt
        INTERFACE
)

target_compile_definitions(
        CuteInt
        INTERFACE
        $<$<CONFIG:Debug>:DEBUG>
)

target_include_directories(
        CuteInt
        INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(
        CuteInt
        INTERFACE
        cxx_std_20
)
