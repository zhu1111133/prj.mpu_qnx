#############################################################
# Overrides the cmake set variables
#############################################################

set(CMAKE_C_COMPILE_OPTIONS_PIC "-fpic")
set(CMAKE_CXX_COMPILE_OPTIONS_PIC "-fpic")
set(CMAKE_SHARED_LIBRARY_C_FLAGS "-fpic")
set(CMAKE_SHARED_LIBRARY_CXX_FLAGS "-fpic")
set(CMAKE_SKIP_RPATH TRUE)