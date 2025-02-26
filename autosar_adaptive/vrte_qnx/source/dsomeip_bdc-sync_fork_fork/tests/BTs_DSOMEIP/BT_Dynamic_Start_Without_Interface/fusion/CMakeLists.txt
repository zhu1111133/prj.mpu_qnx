set(TARGET_NAME "${THIS_TEST_NAME}_Fusion")

add_executable(${TARGET_NAME}
    ${CMAKE_CURRENT_SOURCE_DIR}/../../common_cpp/common_functions.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../common_cpp/main_fusion.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/fusion_activity.cpp
    )

target_include_directories(${TARGET_NAME}
    PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../../common_h>
    )

target_link_libraries(${TARGET_NAME}
    ${THIS_TEST_NAME}_comapi
    it::utils)

add_dependencies(${THIS_TEST_NAME}
    ${TARGET_NAME})

install(
    TARGETS ${TARGET_NAME}
    DESTINATION ${INSTALL_FOLDER}/bin/FS2 
    COMPONENT ${THIS_TEST_NAME}
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
