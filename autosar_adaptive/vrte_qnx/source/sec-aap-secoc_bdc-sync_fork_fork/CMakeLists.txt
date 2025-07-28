cmake_minimum_required(VERSION 3.15)
project (sec-aap-secoc)

option(DO_COVERAGE "Enable coverage" OFF)
message(STATUS "DO_COVERAGE=${DO_COVERAGE}")

option(USE_DUMMY_FVM_LIB "If active, the included Dummy FVM Library is used." TRUE)
if(USE_DUMMY_FVM_LIB)
    set(FVM_DUMMY_LIB "fvmDummy-lib")
    set(FVM_LIBRARIES ${FVM_DUMMY_LIB})
else()
    # Here an alternative FVM Library can be injected.
    # FVM_LIBRARIES sall be populated with the corresponding target
    # The target must have the target_include_directories correctly setup
    # such that the corresponding headers are included
    message(FATAL_ERROR "USE_DUMMY_FVM_LIB is set to FALSE")
endif()


#TODO: below flags cause linking issues in linux, are these needed?
#SET(CMAKE_GCOV_FLAGS "-ftest-coverage -fprofile-arcs  -fprofile-dir=tmp")
#SET(CMAKE_EXE_LINKER_FLAGS  "${CMAKE_EXE_LINKER_FLAGS}  ${CMAKE_GCOV_FLAGS}")

#set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}  -g ${CMAKE_GCOV_FLAGS} -fPIC -M")
#set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS}  -g ${CMAKE_GCOV_FLAGS} -M")

add_compile_options(-Wall -Wextra -Werror)

set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${PROJECT_SOURCE_DIR}/cmake")

# this option causes cmake to generates a file called compile_commands.json 
# this file is useful for some IDEs (such as visual studio code). 
# With the file, the IDE can parse the file and identify the compiler path, include folders, etc, 
# and use them for intelisense.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(GTest REQUIRED)
if(GTest_FOUND)
   message(STATUS "GTest daemon was found")
else()
   message(FATAL_ERROR "GTest daemon was not found!")
endif()
get_filename_component(GTest_LIBRARY_DIR "${GTEST_LIBRARIES}" DIRECTORY)
message("GTest_LIBRARY_DIR=${GTest_LIBRARY_DIR}")
link_directories(${GTest_LIBRARY_DIR})
include_directories(${GTEST_INCLUDE_DIRS})
# Workaround for GMock -> find_package does not define vars for GMock
string(REPLACE libgtest.a libgmock.a GMOCK_LIBRARIES ${GTEST_LIBRARIES})

configure_file(cmake/secoc-libConfig.cmake.in
    "${CMAKE_BINARY_DIR}/secoc-libConfig.cmake"
    @ONLY)
configure_file(cmake/secoc-libConfigVersion.cmake.in
    "${CMAKE_BINARY_DIR}/secoc-libConfigVersion.cmake"
    @ONLY)

install(
    FILES
        "${CMAKE_BINARY_DIR}/secoc-libConfig.cmake"
        "${CMAKE_BINARY_DIR}/secoc-libConfigVersion.cmake"
    DESTINATION "lib/cmake/secoc-lib"
    COMPONENT dev)
    
# aracrypto
find_package(crypto REQUIRED CONFIG)
# here, for debug purposes, you can check the crypto_FOUND variable to see if the package was found 
if(crypto_FOUND)
   message(STATUS "crypto was found")
else()
   message(FATAL_ERROR "crypto was not found!")
endif()

find_package(log-framework-if REQUIRED)
IF(LOG_FRAMEWORK_IF_FOUND) 
    include_directories(${LOG_FRAMEWORK_IF_INCLUDE_DIRS})
    #Link with ${LOG_FRAMEWORK_IF_LIBRARY_DIRS}
ELSE(LOG_FRAMEWORK_IF_FOUND) 
    MESSAGE(FATAL_ERROR "log-framework-if not found!")
ENDIF(LOG_FRAMEWORK_IF_FOUND)

find_package(core-types REQUIRED) 
IF(CORE_TYPES_FOUND) 
    include_directories(${CORE_TYPES_INCLUDE_DIRS})
    #Link with ${CORE_TYPES_LIBRARY_DIRS}
ELSE(CORE_TYPES_FOUND) 
    MESSAGE(FATAL_ERROR "log-framework-if not found!")
ENDIF(CORE_TYPES_FOUND)

# COVERAGE 
if(${DO_COVERAGE} MATCHES "True")
    message(STATUS "ARA_COVERAGE_ENABLED=${ARA_COVERAGE_ENABLED}")
    find_package(Coverage)
endif()

find_package(Flatbuffers CONFIG REQUIRED)

set (VRTE_INSTALL_PATH /usr)


add_subdirectory(source)

#add_subdirectory(tests)

if (TARGET Coverage)
    # ignore warnings when building target Coverage  (which is external sw anyway)
    target_compile_options(Coverage PRIVATE)
endif()
