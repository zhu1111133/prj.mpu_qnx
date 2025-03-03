# INFO: avoid to use the same name [fdbus] as libfdbus.so used fdbus_5.4
add_library(prd_fdbus INTERFACE)

# for fdbus header files
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-unused-parameter")

message("FDBUS_VERSION: FDBUS_VERSION_${FDBUS_VERSION}")
if(DEFINED FDBUS_VERSION AND (FDBUS_VERSION STREQUAL "VRTE_FDBUS_HOST"))
    add_definitions("-DFDBUS_VERSION_5_4")
    target_link_libraries(prd_fdbus INTERFACE fdbus)
    target_include_directories(prd_fdbus INTERFACE ${VRTE_FDBUS_INCLUDE_DIRS})
    target_link_directories(prd_fdbus INTERFACE ${VRTE_FDBUS_LINK_DIRS})
elseif (DEFINED FDBUS_VERSION AND (FDBUS_VERSION STREQUAL "5_4"))
    add_definitions("-DFDBUS_VERSION_5_4")
    target_link_libraries(prd_fdbus INTERFACE fdbus)
    target_include_directories(prd_fdbus INTERFACE ${CMAKE_INSTALL_PREFIX}/usr/include/fdbus)
    target_link_directories(prd_fdbus INTERFACE ${CMAKE_INSTALL_PREFIX}/usr/lib/)
elseif (DEFINED FDBUS_VERSION AND (FDBUS_VERSION STREQUAL "VRTE_FDBUS"))
    add_definitions("-DFDBUS_VERSION_5_4")
    target_link_libraries(prd_fdbus INTERFACE fdbus rb-dlt)
    target_include_directories(prd_fdbus INTERFACE ${VRTE_FDBUS_INCLUDE_DIRS})
    target_link_directories(prd_fdbus INTERFACE ${VRTE_FDBUS_LINK_DIRS})
else ()
    target_link_libraries(prd_fdbus INTERFACE common_base)
    target_include_directories(prd_fdbus INTERFACE ${CMAKE_INSTALL_PREFIX}/usr/include/common_base)
endif()

add_library(PRD::FDBUS ALIAS prd_fdbus)
