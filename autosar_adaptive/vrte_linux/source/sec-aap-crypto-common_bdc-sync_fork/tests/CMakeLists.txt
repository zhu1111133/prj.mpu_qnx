include(${CMAKE_SOURCE_DIR}/cmake/testing.cmake)

# used in QTs and CTs
install(
  FILES ${CMAKE_BINARY_DIR}/svc/config/flatcfg/flatc/crypto__prp_class1_SWCL_flatcfg.bin
  DESTINATION share/test/bin/flatcfgdata
)

find_package(GTest REQUIRED CONFIG)

if(GTest_FOUND)
  message(STATUS "GTest was found")
else()
  message(FATAL_ERROR "GTest was not found!")
endif()

if(ENABLE_UT)
  add_subdirectory(VRTE_UT)
endif()

if(ENABLE_SCT)
  add_subdirectory(VRTE_SCT)
endif()

if(ENABLE_QT)
  add_subdirectory(VRTE_QT)
endif()
