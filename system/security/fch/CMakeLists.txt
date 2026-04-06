add_subdirectory(lib)

if(BUILD_FCH_TEST)
    message(STATUS "FCH: test targets enabled")
    add_subdirectory(test)
endif()
