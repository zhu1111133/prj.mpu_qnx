# This variable shall be used to check if we are compiling for QNX
# Example if (CMAKE_SYSTEM_NAME STREQUAL "QNX" )
set(CMAKE_SYSTEM_NAME QNX)
set(CMAKE_SYSTEM_VERSION 7.0.0)

# There is no difference between all these call:
# - aarch64-unknown-nto-qnx7.0.0-gcc 
# - aarch64-unknown-nto-qnx7.0.0-gcc-5.4.0 => Always used in background
# - ntoaarch64-gcc-
# - ntoaarch64-gcc-5.4.0 => we will use this call as it's easier to use for variant handling
# - ntox86_64-gcc 
# - ntox86_64-gcc-5.4.0 => we will use this call as it's easier to use for variant handling
# - x86_64-pc-nto-qnx7.0.0-gcc
# - x86_64-pc-nto-qnx7.0.0-gcc-5.4.0* => Always used in background
# Therefore it exist a PROCESSOR variable. CMAKE_SYSTEM_PROCESSEOR is needed by CMake and is different
# for x86_64 and aarch64le. 
# Use architecture dependent variable to call gcc and the linker
set(QNX_TOOL_PREFIX nto${PROCESSOR})

# Use architecture dependent variable to create the parameter given to QCC
set(QNX_ARCH_TARGET ${QNX_COMPILER_VERSION},gcc_nto${CMAKE_SYSTEM_PROCESSOR})
# Needed for Carma (See ATE-3231 to find another solution)
set(TARGET_PLATFORM_DIR qnx7_${CMAKE_SYSTEM_PROCESSOR})

# Check if QNX_HOST environment variables is set
if ("$ENV{QNX_HOST}" STREQUAL "")
  message(FATAL_ERROR "QNX_HOST environment variable not found. Please source qnxsdp-env.sh.")
endif()

# Check if QNX_TARGET environment variables is set
if ("$ENV{QNX_TARGET}" STREQUAL "")
  message(FATAL_ERROR "QNX_TARGET environment variable not found. Please source qnxsdp-env.sh.")
endif()

set(QNX_HOST $ENV{QNX_HOST})
set(QNX_TARGET $ENV{QNX_TARGET})

# Print some messages
message(STATUS "Using QNX_HOST     - ${QNX_HOST}")
message(STATUS "Using QNX_TARGET   - ${QNX_TARGET}")
message(STATUS "Using platform     - ${CMAKE_SYSTEM_NAME}")
message(STATUS "Using target       - ${CMAKE_SYSTEM_PROCESSOR}")

# Set library prefix and suffix
set(CMAKE_SHARED_LIBRARY_PREFIX "lib")
set(CMAKE_SHARED_LIBRARY_SUFFIX ".so")
set(CMAKE_STATIC_LIBRARY_PREFIX "lib")
set(CMAKE_STATIC_LIBRARY_SUFFIX ".a")

if (CMAKE_BUILD_TYPE MATCHES Release)
  message(WARNING "Use with care. Building with RelWithDebInfo is recommended as it permits debugging.")
elseif(CMAKE_BUILD_TYPE MATCHES MinSizeRel)
  message(FATAL_ERROR "MinSizeRel is not currently supported.")
endif()

# Set QNX C compiler and the default flag
# We can use gcc as workaround as the nvcc compiler is not working with qcc right now. 
# TBR: BER6ABT/bergama => THIS IS A TEMPORARY SOLUTION 
#      Creation of CMAKE_C_FLAGS as empty with NVCC Workaround to avoid cache issue.
option(NVCC_WORKAROUND "Enable NVCC workaround i.e. call directly gcc." OFF)

if (NVCC_WORKAROUND)
  set(CMAKE_C_COMPILER             "${QNX_HOST}/usr/bin/${QNX_TOOL_PREFIX}-gcc-${QNX_COMPILER_VERSION}" CACHE PATH   "QNX C Compiler"                  FORCE)
  set(CMAKE_C_FLAGS                " "                                                                  CACHE STRING "QNX C Flags"                     FORCE)
else()
  set(CMAKE_C_COMPILER             "${QNX_HOST}/usr/bin/qcc${HOST_EXECUTABLE_SUFFIX}"                   CACHE PATH   "QNX C Compiler"                  FORCE)
  set(CMAKE_C_FLAGS                "-V${QNX_ARCH_TARGET} "                                              CACHE STRING "QNX C Flags"                     FORCE)
endif()

# TBR: BER6ABT/bergama => 
# Reduce number of restricting compiler options (e.g. do not forbid to use exceptions). 
# Can be used only in the development phase, not in production.
option(PERMISSIVE_COMPILER_OPTIONS "Enable Development Flags. Keep in mind productive flags have to be reached." ON)

if (PERMISSIVE_COMPILER_OPTIONS)
  string(APPEND CMAKE_C_FLAGS      " -Wall -Wextra -Wundef -Wunused " )
else()
  string(APPEND CMAKE_C_FLAGS      " -Wall -Wextra -Wundef -Wunused -Wpedantic " )
endif()

set(CMAKE_C_FLAGS_DEBUG            "-g  -D_QNX_SOURCE -D_DEBUG"                                         CACHE STRING "QNX C Flags Debug"               FORCE)
set(CMAKE_C_FLAGS_RELEASE          "-O2 -D_QNX_SOURCE -DNDEBUG"                                         CACHE STRING "QNX C Flags Release"             FORCE)
set(CMAKE_C_FLAGS_RELWITHDEBINFO   "${CMAKE_C_FLAGS_RELEASE} -g"                                        CACHE STRING "QNX C Flags RelWithDebInfo"      FORCE)

# Set QNX C++ compiler and the default flags
# We can use g++ as workaround as the nvcc compiler is not working with q++ right now. 
# TBR: BER6ABT/bergama => THIS IS A TEMPORARY SOLUTION
#      Creation of CMAKE_CXX_FLAGS as empty with NVCC Workaround to avoid cache issue. 
if (NVCC_WORKAROUND)
  set(CMAKE_CXX_COMPILER           "${QNX_HOST}/usr/bin/${QNX_TOOL_PREFIX}-g++-${QNX_COMPILER_VERSION}" CACHE PATH   "QNX CXX Compiler"                FORCE)
  set(CMAKE_CXX_FLAGS              " "                                                                  CACHE STRING "QNX CXX Flags"                   FORCE)
else()
  set(CMAKE_CXX_COMPILER           "${QNX_HOST}/usr/bin/q++${HOST_EXECUTABLE_SUFFIX}"                   CACHE PATH   "QNX CXX Compiler"                FORCE)
  set(CMAKE_CXX_FLAGS              "-V${QNX_ARCH_TARGET} "                                              CACHE STRING "QNX CXX Flags"                   FORCE)
endif()

# TBD: BER6ABT/bergama => Find a better concept than a command line parameter 
if (PERMISSIVE_COMPILER_OPTIONS)
  string(APPEND CMAKE_CXX_FLAGS " -Wall -Wextra -Wunused " )
  set(CMAKE_CXX_FLAGS_RELEASE      "-O2 -D_QNX_SOURCE -DNDEBUG"                                         CACHE STRING "QNX CXX Flags Release"           FORCE)
else()
  string(APPEND CMAKE_CXX_FLAGS " -Wall -Wextra -Wunused -Wpedantic " ) # -Wundef is removed because google test files can not be compiled with that flag enabled
  set(CMAKE_CXX_FLAGS_RELEASE      "-O2 -D_QNX_SOURCE -fno-exceptions -fno-rtti -DNDEBUG"               CACHE STRING "QNX CXX Flags Release"           FORCE)
endif()

set(CMAKE_CXX_FLAGS_DEBUG          "-g  -D_QNX_SOURCE -D_DEBUG"                                         CACHE STRING "QNX CXX Flags Debug"             FORCE)
set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "${CMAKE_CXX_FLAGS_RELEASE} -g"                                      CACHE STRING "QNX CXX Flags RelWithDebInfo"    FORCE)

# Set the QNX linker executables and the default linker flags
set(CMAKE_LINKER                   "${QNX_HOST}/usr/bin/${QNX_TOOL_PREFIX}-ld"                          CACHE PATH   "QNX Linker Program"              FORCE)

# TODO: BER6ABT/bergama Create a map file with an unique name related to the executable/library
# set(CMAKE_EXE_LINKER_FLAGS         "-Wl,-Map=output.map -Wl,--cref -Wl,-zrelro -Wl,-znow"               CACHE PATH   "QNX Linker Flags"                FORCE)

message(STATUS "Using CMAKE_C_COMPILER   - ${CMAKE_C_COMPILER}")
message(STATUS "Using CMAKE_CXX_COMPILER - ${CMAKE_CXX_COMPILER}")
message(STATUS "Using CMAKE_LINKER       - ${CMAKE_LINKER}")

# Set other flags
set(CMAKE_MAKE_PROGRAM      "${QNX_HOST}/usr/bin/make${HOST_EXECUTABLE_SUFFIX}"                       CACHE PATH   "QNX Make Program"             FORCE)
set(CMAKE_AR                "${QNX_HOST}/usr/bin/${QNX_TOOL_PREFIX}-ar${HOST_EXECUTABLE_SUFFIX}"      CACHE PATH   "QNX ar Program"               FORCE)
set(CMAKE_RANLIB            "${QNX_HOST}/usr/bin/${QNX_TOOL_PREFIX}-ranlib${HOST_EXECUTABLE_SUFFIX}"  CACHE PATH   "QNX ranlib Program"           FORCE)
set(CMAKE_NM                "${QNX_HOST}/usr/bin/${QNX_TOOL_PREFIX}-nm${HOST_EXECUTABLE_SUFFIX}"      CACHE PATH   "QNX nm Program"               FORCE)
set(CMAKE_OBJCOPY           "${QNX_HOST}/usr/bin/${QNX_TOOL_PREFIX}-objcopy${HOST_EXECUTABLE_SUFFIX}" CACHE PATH   "QNX objcopy Program"          FORCE)
set(CMAKE_OBJDUMP           "${QNX_HOST}/usr/bin/${QNX_TOOL_PREFIX}-objdump${HOST_EXECUTABLE_SUFFIX}" CACHE PATH   "QNX objdump Program"          FORCE)
set(CMAKE_STRIP             "${QNX_HOST}/usr/bin/${QNX_TOOL_PREFIX}-strip${HOST_EXECUTABLE_SUFFIX}"   CACHE PATH   "QNX Strip Program"            FORCE)

message(STATUS "Using CMAKE_MAKE_PROGRAM     - ${CMAKE_MAKE_PROGRAM}")
message(STATUS "Using CMAKE_AR               - ${CMAKE_AR}")
message(STATUS "Using CMAKE_RANLIB           - ${CMAKE_RANLIB}")
message(STATUS "Using CMAKE_NM               - ${CMAKE_NM}")
message(STATUS "Using CMAKE_OBJCOPY          - ${CMAKE_OBJCOPY}")
message(STATUS "Using CMAKE_OBJDUMP          - ${CMAKE_OBJDUMP}")
message(STATUS "Using CMAKE_STRIP            - ${CMAKE_STRIP}")

#create map-files
set(CMAKE_C_LINK_EXECUTABLE        "<CMAKE_C_COMPILER> <FLAGS> <CMAKE_C_LINK_FLAGS> <LINK_FLAGS> <OBJECTS> -o <TARGET> <LINK_LIBRARIES>")
set(CMAKE_CXX_LINK_EXECUTABLE      "<CMAKE_CXX_COMPILER> <FLAGS> <CMAKE_CXX_LINK_FLAGS> <LINK_FLAGS> <OBJECTS> -o <TARGET> <LINK_LIBRARIES>")
