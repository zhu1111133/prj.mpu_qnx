# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "CT"
    ENABLE_CAP_SETUID
    SOURCES
        Qnx.cpp
        QnxMp_CT.cpp
        Semaphores_Qnx_CT.cpp
)
