# **************************************************************************************************
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of
# its contents to others without explicit authorization is prohibited. Offenders will be held liable
# for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# **************************************************************************************************

set(UT_NAME Lib_SharedMemTimeBaseWriter_UT)

tsync_ut(NAME ${UT_NAME}
    SRC
        ${UT_NAME}.cpp
        ${CMAKE_SOURCE_DIR}/tests/common/mocks/src/SysCallsShMemMock.cpp
        ${CMAKE_SOURCE_DIR}/tests/common/mocks/src/SysCallsReadWriteLockMock.cpp
        ${CMAKE_SOURCE_DIR}/src/ara/tsync/tsync-utility-lib/SharedMemTimeBaseWriter.cpp
        ${CMAKE_SOURCE_DIR}/src/ara/tsync/tsync-utility-lib/SharedMemTimeBaseReader.cpp
        ${CMAKE_SOURCE_DIR}/src/ara/tsync/tsync-utility-lib/TsyncReadWriteLock.cpp
    )