if(${GOOGLE_TEST} STREQUAL "y")
# add_definitions(-DGOOGLE_TEST)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-access-control")
endif()

# Provide the software components as a static library. These also build the proxy skeletons.
add_subdirectory(Components/evmDispacther)
add_subdirectory(Components/rbEvM)
add_subdirectory(Components/evmDebounce)


# create an executable which uses the generated static libraries above.
if(${GOOGLE_TEST} STREQUAL "y")
    add_subdirectory(gtest)
endif()
