# Faking all logging facilities in COM
#
# This library can be used together with a cmake command like target_include_directories(... BEFORE ...) to replace all external ara facilities used in COM.
# This is useful for use cases like faking log facilities in UTs, because the headers don't need to be included explicitly for all UT test files.
# Note that the source files in here are links to the fakes already present in tests/common/fakes to not have code duplication.

add_library(com_fake_ut INTERFACE)

target_include_directories(com_fake_ut
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

target_link_libraries(com_fake_ut INTERFACE com_test_common)
