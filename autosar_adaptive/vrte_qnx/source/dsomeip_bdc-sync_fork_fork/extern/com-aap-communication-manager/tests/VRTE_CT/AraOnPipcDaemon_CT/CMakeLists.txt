setup_component_test_base()

# Adjust optimization for this test.
# There seems to be some conflict during the build between central optimization level and debug symbols.
# This leads to a stall of minutes during the build.
add_compile_options(-Os)

add_subdirectory(app1)

add_subdirectory(cfg)

target_include_directories(${THIS_TEST_NAME}_comapi PUBLIC include)
