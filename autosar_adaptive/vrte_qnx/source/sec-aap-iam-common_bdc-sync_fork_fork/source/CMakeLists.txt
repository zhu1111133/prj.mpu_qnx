# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2017. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------

cmake_minimum_required(VERSION 2.8.1)
project(sec-aap-iam-common)
set(AA_LIB_NAME "iam")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "")


file(GLOB_RECURSE application_FILES RELATIVE
       ${PROJECT_SOURCE_DIR} *.cpp)
       
       
# Adds the library called

add_library(${AA_LIB_NAME} STATIC ${application_FILES})

target_compile_options(${AA_LIB_NAME} PRIVATE "-Wall" "-Wextra")

target_include_directories(${AA_LIB_NAME} PRIVATE  
${CMAKE_CURRENT_SOURCE_DIR}/ara/iam/grantrequest/include 
${CMAKE_CURRENT_SOURCE_DIR}/ara/iam/grantstore/include 
${CMAKE_CURRENT_SOURCE_DIR}/ara/iam/config/include 
${CMAKE_CURRENT_SOURCE_DIR}/ara/iam/iam/include 
${CMAKE_CURRENT_SOURCE_DIR}/ara/iam/grant/include
${CMAKE_CURRENT_SOURCE_DIR}/ara/iam/util/logging/include
${CMAKE_CURRENT_SOURCE_DIR}/ara/iam/common
${IAM_CONFIG_DIR}/
)

find_package(core-types CONFIG REQUIRED)
find_package(log-framework-if CONFIG REQUIRED)

target_link_libraries(${AA_LIB_NAME} 
  PUBLIC
  IamFlatcfg
  ${core-types_LIBRARIES}
  ${log-framework-if_LIBRARIES}
)
#add_dependencies(iam ${ECUCFG_LIB})

#target_compile_options(${APP_NAME} PRIVATE "-g" "-Og")

install(TARGETS ${AA_LIB_NAME}
    RUNTIME  DESTINATION lib
    COMPONENT lib
)

file(GLOB_RECURSE HEADERS_TO_BE_EXPORTED
    ${CMAKE_CURRENT_SOURCE_DIR}/ara/iam/iam/include/*.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ara/iam/grantrequest/include/*.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ara/iam/grant/include/*.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ara/iam/config/include/*.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ara/iam/grantstore/include/*.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ara/iam/common/*.h
    ${IAM_CONFIG_DIR}/*.h
)
    
install(FILES ${HEADERS_TO_BE_EXPORTED}
  DESTINATION include/ara/iam
)


set(CMAKE_EXPORT_FILES 
        ${IAM_ROOT_DIR}/cmake/iamConfig.cmake
)


install(FILES ${CMAKE_EXPORT_FILES}
    DESTINATION lib/cmake/iam
)


set(${REPONAME}_DSLS
    "${IAM_ROOT_DIR}/studioartifacts/dsls/IAM.ecucfgdsl"
      CACHE INTERNAL "EcucfgDsl files for ${REPONAME}"
    )

# Where to install DSL files in the conan package
set(DSL_INSTALL_DIR "studioartifacts/dsls")

# Install the DSL files to studioartifacts
install(
    FILES
    ${${REPONAME}_DSLS}
    DESTINATION "${DSL_INSTALL_DIR}"
    COMPONENT lib.dev)