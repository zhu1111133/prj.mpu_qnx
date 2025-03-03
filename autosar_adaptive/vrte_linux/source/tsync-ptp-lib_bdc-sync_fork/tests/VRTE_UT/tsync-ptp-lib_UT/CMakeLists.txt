# **************************************************************************************************
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2021-2022. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of
# its contents to others without explicit authorization is prohibited. Offenders will be held liable
# for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# **************************************************************************************************

file(RELATIVE_PATH UT_NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_UT ${CMAKE_CURRENT_SOURCE_DIR})
# Locate GTest
find_package(GTest REQUIRED)
find_library(GMOCK gmock)
if(GMOCK)
    message(STATUS "GMOCK was found")
else()
    message(FATAL_ERROR, "GMOCK was not found!")
endif()

set(CMAKE_BUILD_TYPE Debug)

add_executable(${UT_NAME}
       ${UT_NAME}.cpp
       ${CMAKE_SOURCE_DIR}/src/tsync_ptp_lib.cpp
       ${CMAKE_SOURCE_DIR}/src/tsync_data_broker.cpp
       ${CMAKE_SOURCE_DIR}/tests/common/mocks/src/SysCallsNamedSemMock.cpp
       ${CMAKE_SOURCE_DIR}/tests/common/mocks/src/SysCallsReadWriteLockMock.cpp
       ${CMAKE_SOURCE_DIR}/tests/common/mocks/src/SysCallsShMemMock.cpp
       ${CMAKE_SOURCE_DIR}/tests/common/mocks/src/SysCallsTimeMock.cpp
       ${CMAKE_SOURCE_DIR}/tests/common/mocks/src/SysCallsThreadMock.cpp

   )

add_test(${UT_NAME} ${UT_NAME})

set_target_properties(${UT_NAME}
    PROPERTIES
        LINK_FLAGS "-O0 -fprofile-arcs -ftest-coverage"
        CXX_STANDARD 14
    )

target_include_directories(${UT_NAME}
    PRIVATE
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/common>
    )

target_link_libraries(${UT_NAME}
    PRIVATE
        Threads::Threads
        ${GTEST_BOTH_LIBRARIES}
        $<$<PLATFORM_ID:Linux>:rt>
        GTest::gtest_main
		GTest::gmock_main
        ${CMAKE_DL_LIBS}
    )

if (CMAKE_SYSTEM_NAME MATCHES QNX)
    target_compile_options(tsync-ptp-lib_UT PUBLIC $<$<COMPILE_LANGUAGE:C>:-DNDEBUG=1>) # TODO: How to treat asserts in uint tests?
endif()

if (CMAKE_SYSTEM_NAME MATCHES Linux) # TODO: Figure out why is -DNDEBUG=1 is not possible for linux
    target_compile_options(tsync-ptp-lib_UT PUBLIC ${COMPILER_FLAGS})
endif()

install(TARGETS ${UT_NAME}
        RUNTIME DESTINATION share/tests/VRTE_UT/${PROJECT_NAME}
        COMPONENT UT
    )
