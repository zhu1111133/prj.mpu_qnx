message(STATUS "########################################################################")
message(STATUS "#          Collection Security Lib.cmake Start (C-Chain)              # ")
message(STATUS "########################################################################")

set(SEC_INC_PATH ${PROJ_ROOT}/prebuild/include/signature_verify/)
set(SEC_LIB_PATH ${PROJ_ROOT}/prebuild/lib/${TARGET_PLATFORMS_OS}/signature_verify/)


function(link_and_include_security target)

    message(STATUS "link_and_include_security ${TARGET_PLATFORMS_OS}")
    
    target_link_directories(${target} PUBLIC ${SEC_LIB_PATH})
    target_include_directories(${target} PUBLIC ${SEC_INC_PATH})

    target_link_libraries(${target} PUBLIC ${SEC_LIB_PATH}/libRSAPSSVerification.so)

endfunction()


message(STATUS SEC_INC_PATH=${SEC_INC_PATH})
message(STATUS SEC_INC_PATH=${SEC_INC_PATH})

message(STATUS "########################################################################")
message(STATUS "#          Collection Security Lib.cmake End  (C-Chain)               # ")
message(STATUS "########################################################################")

