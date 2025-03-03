cmake_minimum_required(VERSION 3.8.2)
project(rb_ted)

if(NOT DEFINED TED_VRTE_COMPATIBILITY)
set(TED_VRTE_COMPATIBILITY 2101)
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wconversion -Wpedantic -Wcast-align -Wundef")
# For debug mode 
#set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DRB_PHMTEST_COMPATIBLE_MODE=${TED_VRTE_COMPATIBILITY}")

# Create find_package files
configure_file(${CMAKE_SOURCE_DIR}/cmake/saf-tester-daemonConfig.cmake.in
    ${PROJECT_BINARY_DIR}/find_package/saf-tester-daemonConfig.cmake @ONLY)
configure_file(${CMAKE_SOURCE_DIR}/cmake/saf-tester-daemonConfigVersion.cmake.in
    ${PROJECT_BINARY_DIR}/find_package/saf-tester-daemonConfigVersion.cmake @ONLY)


add_executable(rb_ted
	source/bosch/vrte/saf/ted/rb_ted.cpp
	source/bosch/vrte/saf/ted/rb_ted_global.cpp
	source/bosch/vrte/saf/ted/rb_ted_plugin.cpp
	source/bosch/vrte/saf/ted/rb_ted_plugin_thread.cpp
	source/bosch/vrte/saf/ted/rb_ted_tcpip.cpp
	source/bosch/vrte/saf/ted/rb_ted_version.cpp
	source/bosch/vrte/saf/ted/rb_ted_command.cpp
	source/bosch/vrte/saf/ted/utils/rb_utils.cpp)
target_include_directories(rb_ted
	PRIVATE include
	PRIVATE source)

# Add all symbols from the executable to the dynamic symbol table so the shared libraries have
# access to them
# Only for CMake version >= 3.13.5
target_link_options(rb_ted PUBLIC "LINKER:--export-dynamic")
# For CMake version < 3.13.5
#set_target_properties(rb_ted PROPERTIES LINK_FLAGS -Wl,--export-dynamic)

if(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
	target_link_libraries(rb_ted -lrt -ldl -lpthread)
elseif(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
	target_link_libraries(rb_ted -lsocket)
endif()

# Install the files
install(TARGETS rb_ted DESTINATION saf-tester-daemon/bin)
install(DIRECTORY include/bosch/vrte/saf/ted/ DESTINATION include/bosch/vrte/saf/ted FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp")
install(FILES ${PROJECT_BINARY_DIR}/find_package/saf-tester-daemonConfig.cmake DESTINATION lib/cmake/saf-tester-daemon COMPONENT dev)
install(FILES ${PROJECT_BINARY_DIR}/find_package/saf-tester-daemonConfigVersion.cmake DESTINATION lib/cmake/saf-tester-daemon COMPONENT dev)
