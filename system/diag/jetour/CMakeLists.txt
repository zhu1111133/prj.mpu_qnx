#
set(GOOGLE_TEST "n")

add_subdirectory(MDiag)
add_subdirectory(EvM)
add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/../platform/EvMTest" "${CMAKE_BINARY_DIR}/EvMTest")

