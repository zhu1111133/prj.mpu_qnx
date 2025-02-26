#=================================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------------------
# Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=================================================================================================
set(UT_NAME tsync-ptp-lib_UT)

tsync_ut(NAME ${UT_NAME}
    SRC
        ${UT_NAME}.cpp
        ${CMAKE_SOURCE_DIR}/tests/common/mocks/src/SysCallsReadWriteLockMock.cpp
        ${CMAKE_SOURCE_DIR}/tests/common/mocks/src/SysCallsShMemMock.cpp
        ${CMAKE_SOURCE_DIR}/tests/common/mocks/src/SysCallsNamedSemMock.cpp
        ${CMAKE_SOURCE_DIR}/tests/common/mocks/src/SysCallsMiscMock.cpp
        ${CMAKE_SOURCE_DIR}/tests/common/mocks/src/TimeBaseReaderFactoryMock/TimeBaseReaderFactoryMock.cpp
        ${CMAKE_SOURCE_DIR}/tests/common/mocks/src/TimeBaseWriterFactoryMock/TimeBaseWriterFactoryMock.cpp
        ${CMAKE_SOURCE_DIR}/src/ara/tsync/tsync-utility-lib/SharedMemTimeBaseReader.cpp
        ${CMAKE_SOURCE_DIR}/src/ara/tsync/tsync-utility-lib/SharedMemTimeBaseWriter.cpp
        ${CMAKE_SOURCE_DIR}/src/ara/tsync/tsync-utility-lib/TsyncReadWriteLock.cpp
        ${CMAKE_SOURCE_DIR}/src/ara/tsync/tsync-utility-lib/TsyncIdMappingsHandler.cpp
        ${CMAKE_SOURCE_DIR}/src/bosch/vrte/tsync/tsync-ptp-lib/tsync_ptp_lib.cpp
        ${CMAKE_SOURCE_DIR}/src/bosch/vrte/tsync/tsync-ptp-lib/tsync_data_broker.cpp
        ${CMAKE_SOURCE_DIR}/src/bosch/vrte/tsync/tsync-ptp-lib/tsync_config.cpp

    INCLUDES
        ${CMAKE_SOURCE_DIR}/tests/common/mocks/include
     )
