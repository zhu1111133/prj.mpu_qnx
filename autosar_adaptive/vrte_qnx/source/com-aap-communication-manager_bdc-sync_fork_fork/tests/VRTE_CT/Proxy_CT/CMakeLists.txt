setup_component_test_base()

add_subdirectory(app1)
add_subdirectory(app2)
add_subdirectory(app3)
add_subdirectory(app4)
add_subdirectory(app5)

add_subdirectory(cfg)

target_include_directories(${THIS_TEST_NAME}_comapi PUBLIC include)
