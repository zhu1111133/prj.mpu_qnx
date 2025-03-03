add_library(bm_utils INTERFACE)
target_include_directories(bm_utils INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)