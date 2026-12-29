cmake_minimum_required(VERSION 3.16)
project(arenix_region_alloc C)

add_library(region_alloc STATIC src/region_alloc.c)
target_include_directories(region_alloc PRIVATE ${RA_INCLUDE_DIR})
target_compile_features(region_alloc PRIVATE c_std_11)
target_compile_options(region_alloc PRIVATE -Wall -Wextra)