add_subdirectory(executables)
add_subdirectory(vm)
add_subdirectory(fsi)
add_subdirectory(rcm)

add_library(sdk_vendor_lib INTERFACE)

target_link_libraries(sdk_vendor_lib INTERFACE
    STM::VM
    STM::RCM
    STM::FSI)

add_library(STM::SDK_VENDOR_LIBRARY ALIAS sdk_vendor_lib)
