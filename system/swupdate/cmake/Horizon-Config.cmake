message(STATUS "########################################################################")
message(STATUS "#          Find Horizon Config.cmake Start                           # ")
message(STATUS "########################################################################")

message(STATUS J6E_SDK_PATH=${J6E_SDK_PATH})

message(STATUS "########################################################################")
message(STATUS "#          Find Horizon Config.cmake End                               #")
message(STATUS "########################################################################")

function(link_and_include_horizon target)

    message(STATUS "link_and_include_horizon ${TARGET_PLATFORMS_OS}")
    
    target_link_directories(${target} PUBLIC ${DRIVE_UPDATE_LIB_DIRS})
    target_include_directories(${target} PUBLIC ${J6E_SDK_PATH}/external/minizip/)
    target_include_directories(${target} PUBLIC ${J6E_SDK_PATH}/hbre/otaupdate/include/)
    target_include_directories(${target} PUBLIC ${J6E_SDK_PATH}/hbre/otaupdate/src/inc/)
    target_include_directories(${target} PUBLIC ${J6E_SDK_PATH}/out/debug-gcc_12.2-64/hbrootfs/include/)
    target_include_directories(${target} PUBLIC ${J6E_SDK_PATH}/out/debug-gcc_12.2-64/target/deploy/rootfs-dev/usr/include/)
    target_include_directories(${target} PUBLIC ${J6E_SDK_PATH}/out/debug-gcc_12.2-64/target/deploy/rootfs-dev/usr/include/aarch64-linux-gnu/)
    
    target_link_libraries(${target} PUBLIC ${DRIVE_UPDATE_LIB_DIRS}/libupdate.so)
    target_link_libraries(${target} PUBLIC ${DRIVE_UPDATE_LIB_DIRS}/libota_common.so)
    target_link_libraries(${target} PUBLIC ${DRIVE_UPDATE_LIB_DIRS}/libalog.so)
    target_link_libraries(${target} PUBLIC ${DRIVE_UPDATE_LIB_DIRS}/libminizip.so)
    target_link_libraries(${target} PUBLIC ${DRIVE_UPDATE_LIB_DIRS}/libz.so)

endfunction()