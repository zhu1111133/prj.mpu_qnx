file(GLOB gpu_sample_common_src "*.cpp"
                                "utils/*.cpp")
add_library(gpu_sample_common STATIC ${gpu_sample_common_src})
target_link_libraries(gpu_sample_common PUBLIC hbmem idu vpf vio camera gpio_client cjson vpf gdcbin diaglib)