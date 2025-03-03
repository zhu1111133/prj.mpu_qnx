#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

# Package dependencies
set(E2E_APP_SRCS
    src/e2e_main.cpp
    src/ArgParser.cpp
    src/TsyncConsumerTestRunner.cpp
    src/TsyncProviderTestRunner.cpp
)

set(E2E_APP__LIBS
    ${core-types_LIBRARIES}
    Threads::Threads
    ${LIB_NAME}
)

add_executable(${E2E_TEST_APP_NAME} ${E2E_APP_SRCS})
target_include_directories(${E2E_TEST_APP_NAME}
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/include
        PUBLIC
        ${core-types_INCLUDE_DIRS}
    )

set_target_properties(${E2E_TEST_APP_NAME} PROPERTIES LINKER_LANGUAGE CXX CXX_STANDARD 14)
target_link_libraries(${E2E_TEST_APP_NAME} ${E2E_APP__LIBS})

install(TARGETS ${E2E_TEST_APP_NAME}
        RUNTIME DESTINATION ${PROJECT_NAME}/share/tests/e2e
        PERMISSIONS
            OWNER_EXECUTE OWNER_WRITE OWNER_READ
            GROUP_EXECUTE GROUP_READ
            WORLD_EXECUTE WORLD_READ
        COMPONENT test
    )
