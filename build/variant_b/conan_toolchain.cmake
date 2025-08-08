

# Conan automatically generated toolchain file
# DO NOT EDIT MANUALLY, it will be overwritten

# Avoid including toolchain file several times (bad if appending to variables like
#   CMAKE_CXX_FLAGS. See https://github.com/android/ndk/issues/323
include_guard()

message(STATUS "Using Conan toolchain: ${CMAKE_CURRENT_LIST_FILE}")

if(${CMAKE_VERSION} VERSION_LESS "3.15")
    message(FATAL_ERROR "The 'CMakeToolchain' generator only works with CMake >= 3.15")
endif()


include("/home/tao6hc/git_repo/mpc4/prj.mpu_qnx/unittest/example/gcc-linux-x86_64-toolchain-example.cmake")






set(CMAKE_C_COMPILER "gcc-8")
set(CMAKE_CXX_COMPILER "g++-8")


string(APPEND CONAN_CXX_FLAGS " -m64")
string(APPEND CONAN_C_FLAGS " -m64")
string(APPEND CONAN_SHARED_LINKER_FLAGS " -m64")
string(APPEND CONAN_EXE_LINKER_FLAGS " -m64")



message(STATUS "Conan toolchain: C++ Standard 14 with extensions OFF")
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Extra c, cxx, linkflags and defines


if(DEFINED CONAN_CXX_FLAGS)
  string(APPEND CMAKE_CXX_FLAGS_INIT " ${CONAN_CXX_FLAGS}")
endif()
if(DEFINED CONAN_C_FLAGS)
  string(APPEND CMAKE_C_FLAGS_INIT " ${CONAN_C_FLAGS}")
endif()
if(DEFINED CONAN_SHARED_LINKER_FLAGS)
  string(APPEND CMAKE_SHARED_LINKER_FLAGS_INIT " ${CONAN_SHARED_LINKER_FLAGS}")
endif()
if(DEFINED CONAN_EXE_LINKER_FLAGS)
  string(APPEND CMAKE_EXE_LINKER_FLAGS_INIT " ${CONAN_EXE_LINKER_FLAGS}")
endif()

get_property( _CMAKE_IN_TRY_COMPILE GLOBAL PROPERTY IN_TRY_COMPILE )
if(_CMAKE_IN_TRY_COMPILE)
    message(STATUS "Running toolchain IN_TRY_COMPILE")
    return()
endif()

set(CMAKE_FIND_PACKAGE_PREFER_CONFIG ON)

# Definition of CMAKE_MODULE_PATH
# Explicitly defined "builddirs" of "host" dependencies
list(PREPEND CMAKE_MODULE_PATH "/home/tao6hc/.conan/data/googletest_baremetal/1.14.0-gtb1.0.3/swq/release/package/a2e91e8f4107d2e8b8d3a3f00b7741ca248ad40f/lib/cmake/GTest")
# The root (which is the default builddirs) path of dependencies in the host context
list(PREPEND CMAKE_MODULE_PATH "/home/tao6hc/.conan/data/sofa_quality/0.0.2/sofa/testing/package/ce471e962abee8269323c481ec2dba277b87fc3b/")
# the generators folder (where conan generates files, like this toolchain)
list(PREPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_LIST_DIR})

# Definition of CMAKE_PREFIX_PATH, CMAKE_XXXXX_PATH
# The explicitly defined "builddirs" of "host" context dependencies must be in PREFIX_PATH
list(PREPEND CMAKE_PREFIX_PATH "/home/tao6hc/.conan/data/googletest_baremetal/1.14.0-gtb1.0.3/swq/release/package/a2e91e8f4107d2e8b8d3a3f00b7741ca248ad40f/lib/cmake/GTest")
# The Conan local "generators" folder, where this toolchain is saved.
list(PREPEND CMAKE_PREFIX_PATH ${CMAKE_CURRENT_LIST_DIR} )
list(PREPEND CMAKE_LIBRARY_PATH "/home/tao6hc/.conan/data/sofa_quality/0.0.2/sofa/testing/package/ce471e962abee8269323c481ec2dba277b87fc3b/lib" "/home/tao6hc/.conan/data/googletest_baremetal/1.14.0-gtb1.0.3/swq/release/package/a2e91e8f4107d2e8b8d3a3f00b7741ca248ad40f/lib")
list(PREPEND CMAKE_INCLUDE_PATH "/home/tao6hc/.conan/data/sofa_quality/0.0.2/sofa/testing/package/ce471e962abee8269323c481ec2dba277b87fc3b/include" "/home/tao6hc/.conan/data/googletest_baremetal/1.14.0-gtb1.0.3/swq/release/package/a2e91e8f4107d2e8b8d3a3f00b7741ca248ad40f/include")



if (DEFINED ENV{PKG_CONFIG_PATH})
set(ENV{PKG_CONFIG_PATH} "/home/tao6hc/git_repo/mpc4/prj.mpu_qnx/build/variant_b:$ENV{PKG_CONFIG_PATH}")
else()
set(ENV{PKG_CONFIG_PATH} "/home/tao6hc/git_repo/mpc4/prj.mpu_qnx/build/variant_b:")
endif()




# Variables
set(ENABLE_UNITTEST "ON" CACHE STRING "Variable ENABLE_UNITTEST conan-toolchain defined")
# Variables  per configuration


# Preprocessor definitions
# Preprocessor definitions per configuration
