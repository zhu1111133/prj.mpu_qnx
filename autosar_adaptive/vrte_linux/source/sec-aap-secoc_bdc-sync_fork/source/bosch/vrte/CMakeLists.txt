add_subdirectory(secoc)
add_subdirectory(logging)

if(USE_DUMMY_FVM_LIB)
  add_subdirectory(FVMDummy)
endif()
