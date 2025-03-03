get_filename_component(current_dir_name ${CMAKE_CURRENT_SOURCE_DIR} NAME)

# option(BUILD_UNITTEST "Whether to build unittest." OFF)

add_subdirectory(src)

# if (BUILD_UNITTEST)
#     add_subdirectory(test)
# endif()
