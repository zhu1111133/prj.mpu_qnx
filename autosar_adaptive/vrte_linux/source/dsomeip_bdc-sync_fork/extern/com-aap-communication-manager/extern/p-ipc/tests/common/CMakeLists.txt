
add_library(pipc_tests_common OBJECT EXCLUDE_FROM_ALL
    MockClass.cpp
    Globals.cpp
)

target_include_directories(pipc_tests_common
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)


# Don't link against GTest if it's not available.
# This delegates responsibility of including GTest to the user
# to make the mocks in pipc_tests_common work properly.
find_package(GTest QUIET)
if(GTest_FOUND OR PIPC_FETCH_GTEST_AUTOMATICALLY)
    target_link_libraries(pipc_tests_common PUBLIC
        GTest::gtest_main
        GTest::gmock
    )
endif()
