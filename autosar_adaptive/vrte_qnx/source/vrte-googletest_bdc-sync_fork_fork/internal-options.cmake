# Note that googlemock target already builds googletest
option(BUILD_GMOCK "Builds the googlemock subproject" ON)
option(
  INSTALL_GTEST
  "Enable installation of googletest. (Projects embedding googletest may want to turn this OFF.)"
  ON)

if("${CMAKE_SYSTEM_NAME}" MATCHES "Linux")
    message(STATUS "System: Linux")

elseif("${CMAKE_SYSTEM_NAME}" MATCHES "QNX")
    option(GTEST_QNX_VER_7_1 "Builds the googletest for QNX7_1" ON)
else()
    message(FATAL_ERROR "System: unsupported -- error")
endif()
