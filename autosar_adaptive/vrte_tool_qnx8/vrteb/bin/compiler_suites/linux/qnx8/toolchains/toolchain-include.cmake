#############################################################
# Overrides the cmake set variables
#############################################################

set(CMAKE_C_COMPILE_OPTIONS_PIC "-fpic")
set(CMAKE_CXX_COMPILE_OPTIONS_PIC "-fpic")
set(CMAKE_SHARED_LIBRARY_C_FLAGS "-fpic")
set(CMAKE_SHARED_LIBRARY_CXX_FLAGS "-fpic")
set(CMAKE_SKIP_RPATH TRUE)

# Workaround for cmake, -lang-c++ is deprecated on qnx8 
string(REPLACE "-lang-c++" "" CMAKE_CXX_COMPILE_OBJECT "${CMAKE_CXX_COMPILE_OBJECT}")
string(REPLACE "-lang-c++" "" CMAKE_CXX_LINK_EXECUTABLE "${CMAKE_CXX_LINK_EXECUTABLE}")
