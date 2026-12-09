cmake_minimum_required(VERSION 3.13)
project(Noisy CXX)

add_library(Noisy STATIC noisy_rtttl.cpp)
target_include_directories(Noisy PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(Noisy PUBLIC cxx_std_11)
