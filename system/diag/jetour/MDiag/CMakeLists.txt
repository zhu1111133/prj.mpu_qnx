if(${GOOGLE_TEST} STREQUAL "y")
# add_definitions(-DGOOGLE_TEST)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-access-control")
endif()

# include(${CMAKE_CURRENT_LIST_DIR}/../../platform/diag_platform.cmake)
# Provide the software components as a static library. These also build the proxy skeletons.
# add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/../../platform/MDiag/Components/Dispacther)
add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/../../platform/MDiag/Components/Dispatcher" "${CMAKE_BINARY_DIR}/diag_core/MDiag/Components/Dispatcher")
add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/../../platform/MDiag/Components/rbDiag" "${CMAKE_BINARY_DIR}/diag_core/MDiag/Components/rbDiag")
add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/../../platform/MDiag/Components/secDiag" "${CMAKE_BINARY_DIR}/diag_core/MDiag/Components/secDiag")
add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/../../platform/Common/rbCommon" "${CMAKE_BINARY_DIR}/Common/rbCommon")
add_subdirectory(Components/custDiag)


# create an executable which uses the generated static libraries above.
if(${GOOGLE_TEST} STREQUAL "y")
add_subdirectory(gtest)
endif()
add_subdirectory(Executable)



