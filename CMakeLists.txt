cmake_minimum_required(VERSION 3.16)
project(low_latency_lob LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Build types
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Flags for Release
if(CMAKE_BUILD_TYPE STREQUAL "Release")
  add_compile_options(-O3 -march=native -mtune=native -flto -DNDEBUG)
else()
  add_compile_options(-g)
endif()

# Include project headers
include_directories(${CMAKE_SOURCE_DIR}/include)

# ============================================================
#   Build library from all source files (src/*.cpp)
# ============================================================
file(GLOB_RECURSE SRC_FILES src/*.cpp)

add_library(lob_engine_lib STATIC ${SRC_FILES})

# ============================================================
#   Main executable (CLI runner)
# ============================================================
add_executable(lob_engine main.cpp)
target_link_libraries(lob_engine PRIVATE lob_engine_lib)

install(TARGETS lob_engine DESTINATION bin)

# ============================================================
#   Test executables
# ============================================================
enable_testing()

# PriceLevel test
add_executable(test_price_level tests/test_price_level.cpp)
target_link_libraries(test_price_level PRIVATE lob_engine_lib)
add_test(NAME PriceLevelTest COMMAND test_price_level)

# SlabAllocator test
add_executable(test_slab_allocator tests/test_slab_allocator.cpp)
target_link_libraries(test_slab_allocator PRIVATE lob_engine_lib)
add_test(NAME SlabAllocatorTest COMMAND test_slab_allocator)

# OrderIdMap test
add_executable(test_order_id_map tests/test_order_id_map.cpp)
target_link_libraries(test_order_id_map PRIVATE lob_engine_lib)
add_test(NAME OrderIdMapTest COMMAND test_order_id_map)

# Matching engine test
add_executable(test_matching tests/test_matching.cpp)
target_link_libraries(test_matching PRIVATE lob_engine_lib)
add_test(NAME MatchingTest COMMAND test_matching)

# Top-of-book test
add_executable(test_order_book_tob tests/test_order_book_tob.cpp)
target_link_libraries(test_order_book_tob PRIVATE lob_engine_lib)
add_test(NAME TopOfBookTest COMMAND test_order_book_tob)
