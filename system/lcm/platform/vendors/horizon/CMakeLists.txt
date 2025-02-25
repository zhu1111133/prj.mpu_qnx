add_subdirectory(executables)
add_library(sdk_vendor_lib INTERFACE)

target_link_libraries(sdk_vendor_lib INTERFACE)

add_library(STM::SDK_VENDOR_LIBRARY ALIAS sdk_vendor_lib)
