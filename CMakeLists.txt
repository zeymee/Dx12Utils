cmake_minimum_required(VERSION 3.20)
project(Dx12Utils)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB_RECURSE SOURCES "src/*.cpp")
file(GLOB_RECURSE HEADERS "include/*.hpp")

add_library(Dx12Utils STATIC
    ${SOURCES}
    ${HEADERS}
)

target_include_directories(Dx12Utils PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(Dx12Utils PUBLIC
    d3d12
    dxgi
    dxguid
    dxcompiler
)