cmake_minimum_required(VERSION 3.20)
project(TristDatar VERSION 1.2.0 LANGUAGES CXX)

add_executable(TristDatar WIN32 main.cpp)
target_compile_features(TristDatar PRIVATE cxx_std_17)
target_compile_definitions(TristDatar PRIVATE UNICODE _UNICODE)
