# =================================================================================
#  C O P Y R I G H T
# ---------------------------------------------------------------------------------
#  Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =================================================================================

set(UT_NAME Lib_SynchronizedTimeBaseConsumer_UT)

tsync_ut(NAME ${UT_NAME}
    INCLUDES
        ${CMAKE_SOURCE_DIR}/src/ara/tsync/lib
    SRC
        ${UT_NAME}.cpp
        ${CMAKE_SOURCE_DIR}/src/ara/tsync/lib/SynchronizedTimeBaseConsumerImpl.cpp
        ${CMAKE_SOURCE_DIR}/src/ara/tsync/lib/SynchronizedTimeBaseCommon.cpp
        ${CMAKE_SOURCE_DIR}/src/ara/tsync/lib/SynchronizedTimeBaseStatusImpl.cpp # not mocked: can be considered as simple struct with getter. Contains no business logic which needs to be mocked.
        ${CMAKE_SOURCE_DIR}/src/ara/tsync/lib/TsyncAccessMediator.cpp # not mocked: can be considered as an extension to SynchronizedTimeBaseStatus.
        ${CMAKE_SOURCE_DIR}/src/ara/tsync/tsync-utility-lib/TsyncIdMappingsHandler.cpp
        ${CMAKE_SOURCE_DIR}/src/ara/tsync/tsync-utility-lib/SysCalls.cpp
        ${CMAKE_SOURCE_DIR}/src/ara/tsync/tsync-utility-lib/TsyncReadWriteLock.cpp
        ${CMAKE_SOURCE_DIR}/src/ara/tsync/tsync-utility-lib/SharedMemTimeBaseReader.cpp        
        ${CMAKE_SOURCE_DIR}/src/ara/tsync/tsync-utility-lib/SharedMemTimeBaseWriter.cpp        
        ${CMAKE_SOURCE_DIR}/tests/common/mocks/src/TsyncPtpLibMock/TsyncPtpLibMock.cpp
        ${CMAKE_SOURCE_DIR}/tests/common/mocks/src/TimeBaseReaderFactoryMock/TimeBaseReaderFactoryMock.cpp
        ${CMAKE_SOURCE_DIR}/tests/common/mocks/src/TimeBaseWriterFactoryMock/TimeBaseWriterFactoryMock.cpp
    )
