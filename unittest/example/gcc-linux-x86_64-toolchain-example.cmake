# set(LINUX_KERNEL_ARCH "ARCH=generic")
set(CMAKE_SYSTEM_PROCESSOR "x86_64")
set(CC "/usr/bin/gcc")
set(CXX "/usr/bin/g++")

# C compiler and default flags
set(CMAKE_C_COMPILER               "/usr/bin/gcc" CACHE PATH "Cross C compiler")
set(CMAKE_C_FLAGS                  "${CMAKE_C_FLAGS} -Wall -Wextra -Wundef -Wunused -Wpedantic" CACHE STRING "C Flags")
set(CMAKE_C_FLAGS_DEBUG            "${CMAKE_C_FLAGS} -g -D_DEBUG"                 CACHE STRING "C Flags Debug")
set(CMAKE_C_FLAGS_RELEASE          "${CMAKE_C_FLAGS} -O2 -DNDEBUG"                CACHE STRING "C Flags Release")
set(CMAKE_C_FLAGS_RELWITHDEBINFO   "${CMAKE_C_FLAGS} -O2 -g"                      CACHE STRING "C Flags RelWithDebInfo")
#set(CMAKE_C_COMPILER_ID            "GNU" CACHE STRING "C Compiler ID")

# C++ compiler and default flags
set(CMAKE_CXX_COMPILER             "/usr/bin/g++" CACHE PATH "Cross C++ compiler")
set(CMAKE_CXX_FLAGS                "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wunused -Wpedantic" CACHE STRING "CXX Flags") # -Wundef is removed because google test files can not be compiled with that flag enabled
set(CMAKE_CXX_FLAGS_DEBUG          "${CMAKE_CXX_FLAGS} -std=c++14 -g -D_DEBUG"  CACHE STRING "CXX Flags Debug")
set(CMAKE_CXX_FLAGS_RELEASE        "${CMAKE_CXX_FLAGS} -std=c++14 -O2 -DNDEBUG" CACHE STRING "CXX Flags Release")
set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "${CMAKE_CXX_FLAGS} -std=c++14 -O2 -g"       CACHE STRING "CXX Flags RelWithDebInfo")
#set(CMAKE_CXX_COMPILER_ID          "GNU" CACHE STRING "C++ Compiler ID")