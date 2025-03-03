cmake_minimum_required(VERSION 3.15)

set(FVM_STUB_LIBRARIES fvmStub-lib)
set(FVM_STUB_LIBRARIES ${FVM_STUB_LIBRARIES} PARENT_SCOPE)

add_library(${FVM_STUB_LIBRARIES} STATIC
  ${CMAKE_CURRENT_SOURCE_DIR}/FVMImplStub.cpp
)

target_include_directories(${FVM_STUB_LIBRARIES}
  PUBLIC
  $<TARGET_PROPERTY:${FVM_LIBRARIES},INCLUDE_DIRECTORIES>
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CORE_TYPES_INCLUDE_DIRS}
)

target_link_libraries(${FVM_STUB_LIBRARIES} PRIVATE GTest::gmock
                                                    ${CORE_TYPES_LIBRARIES})
