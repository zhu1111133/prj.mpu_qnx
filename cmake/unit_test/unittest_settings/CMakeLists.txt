cmake_minimum_required(VERSION 3.21)

add_library(unittest_settings INTERFACE)
add_library(int::unittest_settings ALIAS unittest_settings)
