set(gles_common_src gles_debug.cpp
                    gles_shader.cpp
                    gles_winsys.cpp
                    gles_helper.cpp
                    gles_sample.cpp
                    )
add_library(gles_common STATIC ${gles_common_src})
target_link_libraries(gles_common PUBLIC gpu_sample_common hbmem alog EGL GLESv2 screen)