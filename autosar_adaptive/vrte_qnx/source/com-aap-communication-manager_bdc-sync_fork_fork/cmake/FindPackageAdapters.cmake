# Adapters for packages, which we depend upon.
#
# The adapters set up internal libraries from the oldschool cmake
# interface to be used in our cmake files.
# They are not set to IMPORTED on purpose, as we have to make sure we are not
# installing any of our own libs linking against the internal libraries of the
# dependencies.

find_package(flatcfg-lib REQUIRED QUIET)
add_library(flatcfg-lib INTERFACE)
target_link_libraries(flatcfg-lib
    INTERFACE
    ${flatcfg-lib_LIBRARIES}
)
target_include_directories(flatcfg-lib
    INTERFACE
    ${flatcfg-lib_INCLUDE_DIRS}
)

find_package(core-types REQUIRED QUIET)
add_library(core-types INTERFACE)
target_link_libraries(core-types
    INTERFACE
    ${CORE_TYPES_LIBRARIES}
)
target_include_directories(core-types
    INTERFACE
    ${CORE_TYPES_INCLUDE_DIRS}
)

find_package(exm-executionclient-lib REQUIRED QUIET)
add_library(exm-executionclient-lib INTERFACE)
target_link_libraries(exm-executionclient-lib
    INTERFACE
    ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
)
target_include_directories(exm-executionclient-lib
    INTERFACE
    ${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS}
)

find_package(log-framework-if REQUIRED QUIET)
add_library(log-framework-if INTERFACE)
target_link_libraries(log-framework-if
    INTERFACE
    ${log-framework-if_LIBRARIES}
)
target_include_directories(log-framework-if
    INTERFACE
    ${log-framework-if_INCLUDE_DIRS}
)

if (NOT COM_BUILD_IN_SOMEIP)
    find_package(com-someip REQUIRED QUIET)
    add_library(com-someip INTERFACE)
    target_link_libraries(com-someip
        INTERFACE
        ${COM-SOMEIP_LIBRARIES}
    )
    target_include_directories(com-someip
        INTERFACE
        ${COM-SOMEIP_INCLUDE_DIRS}
    )
endif(NOT COM_BUILD_IN_SOMEIP)

find_package(secoc-lib REQUIRED QUIET)
add_library(secoc-lib INTERFACE)
target_link_libraries(secoc-lib
    INTERFACE
    ${secoc-lib_LIBRARIES}
)
target_include_directories(secoc-lib
    INTERFACE
    ${secoc-lib_INCLUDE_DIRS}
)

find_package(iam REQUIRED QUIET)
add_library(sec_iam INTERFACE)
target_link_libraries(sec_iam INTERFACE ${IAM_LIBRARIES})
target_include_directories(sec_iam INTERFACE ${IAM_INCLUDE_DIRS})
