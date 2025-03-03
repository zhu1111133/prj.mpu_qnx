include(vrteb_modify_flags)
vrteb_delete_c_flags(FLAGS -DNDEBUG)
vrteb_delete_cxx_flags(FLAGS -DNDEBUG)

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

add_subdirectory(GTestMain)

if(ENABLE_API_UT OR ENABLE_DAEMON_UT )
  add_subdirectory(VRTE_UT)
endif()

if(ENABLE_SCT)
  add_subdirectory(VRTE_SCT)
endif()

if(ENABLE_BT)
  add_subdirectory(VRTE_BT)
endif()

if(ENABLE_SCT OR ENABLE_BT)
  add_subdirectory(dynamiccryptoprovider)
endif()

if(ENABLE_HEAP_TESTS)
  add_subdirectory(HeapTests)
endif()
