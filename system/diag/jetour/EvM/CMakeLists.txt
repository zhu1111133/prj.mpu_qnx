if(${GOOGLE_TEST} STREQUAL "y")
# add_definitions(-DGOOGLE_TEST)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-access-control")
endif()

# include(${CMAKE_CURRENT_LIST_DIR}/../../platform/diag_platform.cmake)
# Provide the software components as a static library. These also build the proxy skeletons.
add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/../../platform/EvM/Components/rbEvM" "${CMAKE_BINARY_DIR}/evm_core/rbEvM")
add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/../../platform/EvM/Components/evmDispacther" "${CMAKE_BINARY_DIR}/evm_core/evmDispacther")
add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/../../platform/EvM/Components/evmDebounce" "${CMAKE_BINARY_DIR}/evm_core/evmDebounce")
# add_subdirectory(Components)


# create an executable which uses the generated static libraries above.
if(${GOOGLE_TEST} STREQUAL "y")
add_subdirectory(gtest)
endif()
add_subdirectory(Executable)



