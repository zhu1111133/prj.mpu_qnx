
add_subdirectory("smoke_test")
find_package(GTest REQUIRED)
find_library(GMOCK_LIBRARY gmock REQUIRED)
include(GoogleTest)
enable_testing()

message("Unit testing" )

if(ENABLE_UT)
  add_subdirectory(VRTE_UT)
endif()

if(ENABLE_CT)
  add_subdirectory(VRTE_SCT)
endif()

if(ENABLE_BT)
  add_subdirectory(VRTE_BT)
endif()

