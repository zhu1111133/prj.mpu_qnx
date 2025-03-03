
set(GENERATE_FILE_LOG ON)
if(${GENERATE_FILE_LOG} STREQUAL "ON")
    add_definitions(-DENABLE_FILE_LOG)
    message(STATUS ">>>> ENABLE_FILE_LOG    ON")
endif()

set(LOG_LIBRARY logging)
add_library(${LOG_LIBRARY}
    ./src/logging.cpp
    ./src/log_server.cpp
    )

generate_py_enum(
    INPUT_DIR
        ${CMAKE_CURRENT_SOURCE_DIR}/py_enum
    DEFAULT_NS
        stm
)

target_include_directories(${LOG_LIBRARY} PUBLIC 
    ./inc/
    ${STM_GENERIC_DIR}/include
    ${PY_ENUM_GEN_DIR})

add_library(STM::LOG ALIAS ${LOG_LIBRARY})
