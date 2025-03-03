add_library(stm_fdbus INTERFACE)

if(NOT DEFINED VRTE_FDBUS_INCLUDE_DIRS OR "${VRTE_FDBUS_INCLUDE_DIRS}" STREQUAL "")
    message(FATAL_ERROR "VRTE_FDBUS_INCLUDE_DIRS must be defined or non-empty!")
endif()

if(NOT DEFINED VRTE_FDBUS_LINK_DIRS OR "${VRTE_FDBUS_LINK_DIRS}" STREQUAL "")
    message(FATAL_ERROR "VRTE_FDBUS_LINK_DIRS must be defined or non-empty!")
endif()

target_link_libraries(stm_fdbus INTERFACE fdbus rb-dlt)
target_include_directories(stm_fdbus INTERFACE ${VRTE_FDBUS_INCLUDE_DIRS})
target_link_directories(stm_fdbus INTERFACE ${VRTE_FDBUS_LINK_DIRS})

add_library(STM::FDBUS ALIAS stm_fdbus)
