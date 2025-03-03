cmake_minimum_required(VERSION 3.0.0)

project(inc_so_examlpe VERSION 0.0.1 LANGUAGES CXX)

add_executable(${PROJECT_NAME} ${CMAKE_CURRENT_SOURCE_DIR}/inc_so_example.cpp)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/../include
)



target_link_libraries(${PROJECT_NAME} PRIVATE inc)

if (DEFINED RB_ADCC_INSTALL_PATH)
install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION /${RB_ADCC_INSTALL_PATH}/opt/app/inc/bin)
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/cfg_template/inc_config.json DESTINATION /${RB_ADCC_INSTALL_PATH}/opt/app/inc/bin)
else()
install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION /opt/app/inc/bin)
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/cfg_template/inc_config.json DESTINATION /opt/app/inc/bin)
endif()


if (DEFINED ENV{RB_CUSTOMER_NAME})
set(ASW_OUT_PATH $ENV{DEPLOY_ASW_DIR}/bsw_arm64)
install(TARGETS ${PROJECT_NAME} DESTINATION ${INSTALL_PATH}/../../../../../target/deploy/asw/bsw_arm64/sample/inc_sample)
file(COPY inc_so_example.cpp DESTINATION ${ASW_OUT_PATH}/sample/inc_sample)
file(COPY cfg_template/inc_config.json DESTINATION ${ASW_OUT_PATH}/sample/inc_sample)
file(COPY inc_so_logger.hpp DESTINATION ${ASW_OUT_PATH}/sample/inc_sample)
endif()