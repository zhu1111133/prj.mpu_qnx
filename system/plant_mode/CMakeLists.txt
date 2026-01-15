cmake_minimum_required(VERSION 3.13)
set(IMAGE_SIZE 33554432) # 32MB

# 4-byte binary value (little-endian)
set(HEADER "\x57\x09\xBC\xCD")

math(EXPR PAD_SIZE "${IMAGE_SIZE} - 4")
string(REPEAT "\0" ${PAD_SIZE} PADDING)

file(GENERATE
    OUTPUT "${CMAKE_BINARY_DIR}/plant_mode_entry.img"
    CONTENT "${HEADER}${PADDING}"
)

add_custom_target(generate_flag ALL
    DEPENDS "${CMAKE_BINARY_DIR}/plant_mode_entry.img"
)
