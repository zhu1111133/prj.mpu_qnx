cmake_minimum_required(VERSION 3.13)
project(plant_mode)

set(IMG_FILE "${CMAKE_CURRENT_BINARY_DIR}/plant_mode_entry.img")

add_custom_target(generate_flag ALL
    COMMAND python3 ${CMAKE_CURRENT_LIST_DIR}/generate_img.py
    BYPRODUCTS ${IMG_FILE}
    COMMENT "Generating 32MB plant_mode_entry.img"
)

install(FILES ${IMG_FILE} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
