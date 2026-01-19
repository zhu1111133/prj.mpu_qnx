cmake_minimum_required(VERSION 3.13)

set(OUT "${CMAKE_BINARY_DIR}/plant_mode_entry.img")
set(PROJECT_NAME ${OUT})
project(${PROJECT_NAME} LANGUAGES CXX)

add_custom_command(
    OUTPUT ${OUT}
    COMMAND ${CMAKE_COMMAND} -E echo "Generating 32MB plant_mode_entry.img using Python"
    COMMAND python3 ${CMAKE_CURRENT_LIST_DIR}/generate_img.py
    COMMENT "Generating 32MB plant_mode_entry.img"
)

add_custom_target(generate_flag ALL
    DEPENDS ${OUT}
)
