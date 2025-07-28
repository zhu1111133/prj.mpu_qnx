#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================


set(TSYNC_UTILITY_LIB_SRC
    SharedMemTimeBaseReader.cpp
    SharedMemTimeBaseWriter.cpp
    TimeBaseReaderFactory.cpp
    TimeBaseWriterFactory.cpp
    TsyncAccessMediator.cpp
    TsyncReadWriteLock.cpp
    TsyncNamedSemaphore.cpp
    SysCalls.cpp
)

add_library(${UTILITY_LIB_NAME} STATIC ${TSYNC_UTILITY_LIB_SRC})

target_include_directories(${UTILITY_LIB_NAME}
    PRIVATE
        ${CMAKE_SOURCE_DIR}/include
    PUBLIC
        ${core-types_INCLUDE_DIRS}
)

target_link_libraries(${UTILITY_LIB_NAME}
    PRIVATE
        $<$<PLATFORM_ID:Linux>:rt>
        Threads::Threads
        ${core-types_LIBRARIES}
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
)

set_target_properties(${UTILITY_LIB_NAME} PROPERTIES
	POSITION_INDEPENDENT_CODE ON
	CXX_STANDARD 14
)

target_compile_options(${UTILITY_LIB_NAME} PRIVATE ${COMPILER_FLAGS})
