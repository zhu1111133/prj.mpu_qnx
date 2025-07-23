cmake_minimum_required(VERSION 3.15)
# ###############################################
# Build all variants for internal logging library
# ###############################################

set(lib_name "logging_dlt")

add_library(${lib_name} OBJECT
    SecOCLogger.cpp
)

# Logging to dlt library
# LOG_TYPE 0: Logging disabled
# LOG_TYPE 1: Log to console (std::cout)
# LOG_TYPE 2: Log to dlt
target_compile_definitions(${lib_name} PRIVATE LOG_TYPE=1)
target_include_directories(${lib_name}
    PRIVATE  
    ${PROJECT_SOURCE_DIR}/source
    ${LOG_FRAMEWORK_IF_INCLUDE_DIRS}>
)
target_link_libraries(${lib_name} 
    PUBLIC 
    ${LOG_FRAMEWORK_IF_LIBRARIES}
)


