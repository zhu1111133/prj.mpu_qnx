cmake_minimum_required(VERSION 3.12)
project(ETH)

# Dummy build target 
add_custom_target(dummy ALL COMMAND ${CMAKE_COMMAND} -E echo "Dummy build success")

# Dummy install step
install(CODE "message(STATUS \"Dummy install success\")")
