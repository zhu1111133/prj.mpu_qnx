cmake_minimum_required(VERSION 3.7)
project(can_config)

###############################################################################
# make & install                                                              #
###############################################################################
add_executable(can_config src/can_config.cpp)
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include/
)
target_link_libraries(can_config PRIVATE hbspihal pthread alog jsoncpp)
file(GLOB MY_FILES "${CMAKE_CURRENT_SOURCE_DIR}/config/*")

install(TARGETS can_config DESTINATION ${CMAKE_INSTALL_PREFIX}/bin)
install(FILES ${MY_FILES} DESTINATION ${CMAKE_INSTALL_PREFIX}/config)
