# @copyright 2023 ETAS GmbH. All rights reserved.

cmake_minimum_required (VERSION 3.13)

project (authentication-app
    LANGUAGES CXX
    VERSION 0.1.0
)

find_package(dia-diagnostic-manager CONFIG REQUIRED)

# Add an executable
add_executable(authentication-app
    "src/main.cpp"
    "src/AuthenticationApp.h"
    "src/AuthenticationApp.cpp"
)

# Include directoroes
target_include_directories(authentication-app
    PRIVATE
        ${core-types_INCLUDE_DIR}
)

# Link required libraries
target_link_libraries(authentication-app
    PRIVATE
        ${core-types_LIBRARIES}
        dia-diagnostic-manager::rb-diag
)
