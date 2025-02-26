set(LIBRARY_NAME "someip_sd_${current_dir_name}")
message(STATUS "create for ${LIBRARY_NAME} library")

file (GLOB libs *.cpp)

add_library(${LIBRARY_NAME} OBJECT
    ${libs}
)

target_include_directories(${LIBRARY_NAME}
  PUBLIC
    ${DEFAULT_INCLUDE_PATH_LIST}
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)