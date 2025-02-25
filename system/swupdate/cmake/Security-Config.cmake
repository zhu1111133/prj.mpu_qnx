message(STATUS "########################################################################")
message(STATUS "#          Collection Security Lib.cmake Start (C-Chain)              # ")
message(STATUS "########################################################################")

set(SEC_INC_PATH ${PROJ_ROOT}/prebuild/include/signature_verify/)
set(SEC_LIB_PATH ${PROJ_ROOT}/prebuild/lib/${TARGET_PLATFORMS_OS}/signature_verify/)
set(SEC_LIB_LIST "")

if (LINUX_AARCH64)
list(APPEND SEC_LIB_LIST
    ${SEC_LIB_PATH}/libcrypto.so
    ${SEC_LIB_PATH}/libRSAPSSVerification.so
)
endif (LINUX_AARCH64)

if (LINUX_X86_64)
list(APPEND SEC_LIB_LIST
    ${SEC_LIB_PATH}/libcrypto.so
    ${SEC_LIB_PATH}/libRSAPSSVerification_linux-x86.so
)
endif (LINUX_X86_64)

message(STATUS SEC_LIB_LIST=${SEC_LIB_LIST})
message(STATUS SEC_INC_PATH=${SEC_INC_PATH})

message(STATUS "########################################################################")
message(STATUS "#          Collection Security Lib.cmake End  (C-Chain)               # ")
message(STATUS "########################################################################")
