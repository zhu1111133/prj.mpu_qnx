cmake_minimum_required(VERSION 3.15)

message(STATUS "Building with FVM Dummy")  

add_library(${FVM_DUMMY_LIB} STATIC FVMImpl.cpp)

target_sources( ${FVM_DUMMY_LIB}  PRIVATE $<TARGET_OBJECTS:logging_dlt> )

target_include_directories(${FVM_DUMMY_LIB}
  PUBLIC
  ${CMAKE_SOURCE_DIR}/include/FVMDummy
  ${CORE_TYPES_INCLUDE_DIRS}
  ${CMAKE_SOURCE_DIR}/source/bosch/vrte
  PRIVATE
  ${CMAKE_SOURCE_DIR}/include/
)
target_link_libraries(${FVM_DUMMY_LIB}
  PUBLIC
  ${CORE_TYPES_LIBRARIES}
  ${LOG_FRAMEWORK_IF_LIBRARIES}
)

install(
  DIRECTORY ${CMAKE_SOURCE_DIR}/include/FVMDummy/
  DESTINATION "include/"
)
install(TARGETS ${FVM_DUMMY_LIB} DESTINATION lib)
