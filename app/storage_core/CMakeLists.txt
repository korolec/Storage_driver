cmake_minimum_required(VERSION 4.2)
set(CMAKE_CXX_STANDARD 23)

include(FetchContent)


set(CMAKE_SKIP_INSTALL_RULES ON)
set(CMAKE_SKIP_INSTALL_ALL_DEPENDENCY ON)

set(LZ4_BUNDLED_MODE ON CACHE BOOL "" FORCE)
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
    OVERRIDE_FIND_PACKAGE
)

FetchContent_Declare(
    rocksdb
    GIT_REPOSITORY https://github.com/facebook/rocksdb
    GIT_TAG v10.10.1
    OVERRIDE_FIND_PACKAGE
)

add_library(storage_core STATIC)

set_target_properties(storage_core PROPERTIES
    CXX_STANDARD 23
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
    POSITION_INDEPENDENT_CODE ON
)

find_package(lz4)
add_library(lz4::lz4 ALIAS lz4)
find_package(rocksdb)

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
    PRIVATE
        rocksdb
)