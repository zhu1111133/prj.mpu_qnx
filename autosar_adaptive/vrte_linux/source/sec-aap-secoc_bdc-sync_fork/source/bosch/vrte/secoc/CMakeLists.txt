cmake_minimum_required(VERSION 3.15)

# Set project name.
project(secoc_lib LANGUAGES CXX)
set(LIB_NAME secoc-lib)

message(STATUS "Configure ${LIB_NAME} in ${CMAKE_BUILD_TYPE}")

add_library(${LIB_NAME} SecOCAuthenticate.cpp SecOCVerify.cpp SecOCMAC.cpp SecOCUtils.cpp SecOCHelper.cpp)

target_sources( ${LIB_NAME}  PRIVATE $<TARGET_OBJECTS:logging_dlt> )

target_include_directories(${LIB_NAME} PRIVATE
  ${CRYPTO_INCLUDE_DIRS} 
  ${CMAKE_SOURCE_DIR}/src/
  PUBLIC
  ${CMAKE_SOURCE_DIR}/include/
  ${CORE_TYPES_INCLUDE_DIRS}
  ${CMAKE_SOURCE_DIR}/source/bosch/vrte
  )

if(${CMAKE_SYSTEM_NAME} MATCHES "Linux")

    target_link_libraries(${LIB_NAME}  
        pthread
        rt
    )

elseif(${CMAKE_SYSTEM_NAME} MATCHES "QNX")

    target_link_libraries(${LIB_NAME}  
        socket
    )

endif()

target_link_libraries(${LIB_NAME}  
    ${CRYPTO_LIBRARIES} 
    ${FVM_LIBRARIES}
    ${LOG_FRAMEWORK_IF_LIBRARIES}
)

install (TARGETS ${LIB_NAME} DESTINATION lib)
install(
  DIRECTORY ${CMAKE_SOURCE_DIR}/include/
  DESTINATION "include/"
  PATTERN "FVMDummy" EXCLUDE
)
install(
  DIRECTORY ${CMAKE_SOURCE_DIR}/source/bosch/vrte/logging
  DESTINATION "include/"
  FILES_MATCHING PATTERN "*.hpp"
)
