# @copyright 2024 ETAS GmbH. All rights reserved.

cmake_minimum_required (VERSION 3.13)

project (log-transfer-app
    LANGUAGES CXX
    VERSION 0.1.0
)

find_package(dia-diagnostic-manager CONFIG REQUIRED)

# Add an executable
add_executable(log-transfer-app
    "src/main.cpp"
    "src/LogTransferApp.h"
    "src/LogTransferApp.cpp"
)


# Include directoroes
target_include_directories(log-transfer-app
    PRIVATE
        ${core-types_INCLUDE_DIR}
)

# Link required libraries
target_link_libraries(log-transfer-app
    PRIVATE
        ${core-types_LIBRARIES}
        dia-diagnostic-manager::rb-diag
)
