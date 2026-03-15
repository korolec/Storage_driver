cmake_minimum_required(VERSION 4.2)
set(CMAKE_CXX_STANDARD 23)

project(storage_core)

include(FetchContent)

set(CMAKE_INSTALL_PREFIX "${CMAKE_BINARY_DIR}/lib-install" CACHE PATH "" FORCE)
list(APPEND CMAKE_PREFIX_PATH "${CMAKE_INSTALL_PREFIX}")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(LZ4_BUNDLED_MODE OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(LZ4_BUILD_CLI OFF CACHE BOOL "" FORCE)
set(LZ4_POSITION_INDEPENDENT_LIB ON CACHE BOOL "" FORCE)

set(WITH_LZ4 ON CACHE BOOL "" FORCE)
set(ROCKSDB_BUILD_SHARED OFF CACHE BOOL "" FORCE)
set(WITH_TESTS OFF CACHE BOOL "" FORCE)
set(WITH_TOOLS OFF CACHE BOOL "" FORCE)
set(WITH_BENCHMARK_TOOLS OFF CACHE BOOL "" FORCE)
set(WITH_JNI OFF CACHE BOOL "" FORCE)
set(WITH_GFLAGS OFF CACHE BOOL "" FORCE)


FetchContent_Declare(
lz4
GIT_REPOSITORY https://github.com/lz4/lz4
GIT_TAG v1.10.0
SOURCE_SUBDIR build/cmake
)

FetchContent_MakeAvailable(lz4)

FetchContent_Declare(
rocksdb
GIT_REPOSITORY https://github.com/facebook/rocksdb
GIT_TAG v10.10.1
)

FetchContent_MakeAvailable(rocksdb)

FetchContent_Declare(
    merklecpp
    GIT_REPOSITORY https://github.com/microsoft/merklecpp
    GIT_TAG v1.1.1
)

FetchContent_MakeAvailable(merklecpp)

add_library(storage_core STATIC)

set_target_properties(storage_core PROPERTIES
CXX_STANDARD 23
CXX_STANDARD_REQUIRED ON
CXX_EXTENSIONS OFF
POSITION_INDEPENDENT_CODE ON
)

target_sources(storage_core
PRIVATE
src/test.cpp

PUBLIC
FILE_SET storage_core_headers
TYPE HEADERS
BASE_DIRS
    include
FILES
    include/test.hpp
)

target_link_libraries(storage_core
PUBLIC
    rocksdb
    merklecpp
)
