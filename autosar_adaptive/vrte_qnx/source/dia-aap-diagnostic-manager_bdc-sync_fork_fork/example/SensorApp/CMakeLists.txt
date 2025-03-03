# @copyright 2023-2024 ETAS GmbH. All rights reserved.

cmake_minimum_required (VERSION 3.13)

project (sensor-app
    LANGUAGES CXX
    VERSION 0.1.0
)

find_package(dia-diagnostic-manager CONFIG REQUIRED COMPONENTS VrteDiaTypedApi)

# Add an executable
add_executable(sensor-app
    "src/main.cpp"
    "src/CpuLoadComponent.h"
    "src/CpuLoadComponent.cpp"
)

# Use the add_vrte_diagapi_library() cmake function to generate the C++ APIs from the interface description.
add_vrte_diagapi_library(sensor-app_diagapi
    TYPED_IFS
        bosch/vrte/dia/example/sensorapp/dataidentifier_cpuload
    ARXMLS
        arxml/SensorApp.arxml
)

# Include directoroes
target_include_directories(sensor-app
    PRIVATE
        ${core-types_INCLUDE_DIR}
)

# Link required libraries
target_link_libraries(sensor-app
    PRIVATE
        ${core-types_LIBRARIES}
        dia-diagnostic-manager::rb-diag
        sensor-app_diagapi
)
