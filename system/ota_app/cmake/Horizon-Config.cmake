message(STATUS "########################################################################")
message(STATUS "#          Find Horizon Config.cmake Start                           # ")
message(STATUS "########################################################################")

message(STATUS J6B_SDK_PATH=${J6B_SDK_PATH})

message(STATUS "########################################################################")
message(STATUS "#          Find Horizon Config.cmake End                               #")
message(STATUS "########################################################################")

function(link_and_include_horizon target)

    message(STATUS "link_and_include_horizon ${TARGET_PLATFORMS_OS}")
    
    target_link_directories(${target} PUBLIC ${DRIVE_UPDATE_LIB_DIRS})
    target_include_directories(${target} PUBLIC ${J6B_SDK_PATH}/external/minizip/)
    target_include_directories(${target} PUBLIC ${J6B_SDK_PATH}/hbre/otaupdate/include/)
    target_include_directories(${target} PUBLIC ${J6B_SDK_PATH}/hbre/otaupdate/src/inc/)
    target_include_directories(${target} PUBLIC ${J6B_SDK_PATH}/hbre/libipc/libipcfhal/include/)

    #/home/xbe3szh/mnt/ws/chipcode/j6b_sdk/hbbin/hsm/j6b/hsm_j6b_keymgt_v2/inc/include/openssl/evp.h
    target_include_directories(${target} PUBLIC ${J6B_SDK_PATH}/hbbin/hsm/j6b/hsm_j6b_keymgt_v2/inc/include/)
    #/home/xbe3szh/mnt/ws/chipcode/j6b_sdk/hbre/secure_storage/include/hb_st_key_manager.h
    target_include_directories(${target} PUBLIC ${J6B_SDK_PATH}/hbre/secure_storage/include/)
    #/home/xbe3szh/mnt/ws/chipcode/j6b_sdk/hbre/openssl-engine/hsm_provider/include
    #/home/xbe3szh/mnt/ws/chipcode/j6b_sdk/hbre/openssl-engine/include/openssl
    #/home/xbe3szh/mnt/ws/chipcode/j6b_sdk/hbre/openssl-engine/hsm_crypto/include
    #/home/xbe3szh/mnt/ws/chipcode/j6b_sdk/hbre/openssl-engine/hsm_engine
    target_include_directories(${target} PUBLIC ${J6B_SDK_PATH}/hbre/openssl-engine/include/)
    target_include_directories(${target} PUBLIC ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_crypto/include/)
    target_include_directories(${target} PUBLIC ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_engine/include/)
    target_include_directories(${target} PUBLIC ${J6B_SDK_PATH}/hbre/openssl-engine/hsm_provider/include/)

    target_include_directories(${target} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/hbrootfs/include/)
    target_include_directories(${target} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/)
    target_include_directories(${target} PUBLIC ${J6B_SDK_PATH}/out/debug-qnx-64/target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/)
    if(QNX)
        target_include_directories(${target} PUBLIC ${J6B_SDK_PATH}/install/usr/include)
    endif(QNX)

    
    target_link_libraries(${target} PUBLIC ${DRIVE_UPDATE_LIB_DIRS}/libupdate.so)
    target_link_libraries(${target} PUBLIC ${DRIVE_UPDATE_LIB_DIRS}/libota_common.so)
    target_link_libraries(${target} PUBLIC ${DRIVE_UPDATE_LIB_DIRS}/libalog.so)
    target_link_libraries(${target} PUBLIC ${DRIVE_UPDATE_LIB_DIRS}/libminizip.so)
    target_link_libraries(${target} PUBLIC ${DRIVE_UPDATE_LIB_DIRS}/libz.so)
    if(QNX)
        target_link_libraries(${target} PUBLIC $ENV{RB_VRTE_6I_SDK_QNX8_HOME}/target/qnx/aarch64le/lib/libshutdown.a)
        target_link_libraries(${target} PUBLIC ${J6B_SDK_PATH}/install/aarch64le/lib/libhb_shutdown.so)
        target_link_libraries(${target} PUBLIC ${J6B_SDK_PATH}/install/aarch64le/lib/libjsoncpp.so)
        target_link_libraries(${target} PUBLIC ${J6B_SDK_PATH}/install/aarch64le/lib/libhbipcfhal.so)
        target_link_libraries(${target} PUBLIC ${J6B_SDK_PATH}/install/aarch64le/lib/libof.so)
    endif(QNX)

endfunction()