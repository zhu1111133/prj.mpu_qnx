message(STATUS "########################################################################")
message(STATUS "#          Find Horizon Config.cmake Start                           # ")
message(STATUS "########################################################################")

message(STATUS J6E_SDK_PATH=${J6E_SDK_PATH})

message(STATUS "########################################################################")
message(STATUS "#          Find Horizon Config.cmake End                               #")
message(STATUS "########################################################################")

function(link_and_include_horizon target)

    message(STATUS "link_and_include_autosar ${TARGET_PLATFORMS_OS}")
    
    target_link_directories(${target} PUBLIC ${DRIVE_UPDATE_LIB_DIRS})
    target_include_directories(${target} PUBLIC ${J6E_SDK_PATH}/hbre/timesync/include/)
    
    target_link_libraries(${target} PUBLIC ${DRIVE_UPDATE_LIB_DIRS}/libalog.so)
    target_link_libraries(${target} PUBLIC ${DRIVE_UPDATE_LIB_DIRS}/libhbtimesynchal.so)

endfunction()