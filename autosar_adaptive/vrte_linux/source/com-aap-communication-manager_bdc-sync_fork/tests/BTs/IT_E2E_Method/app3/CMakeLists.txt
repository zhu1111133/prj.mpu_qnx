#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
# All rights reserved.
#
# This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
# unauthorized copy, use or distribution is an offensive act against
# international law and may be prosecuted under federal law. Its content is
# company confidential.
#=============================================================================

function(CREATE_APP MACHINE_ID APP_ID)

    set(TARGET_NAME "${THIS_TEST_NAME}_app3_${MACHINE_ID}_${APP_ID}${MAIN_TEST_EXE}")

    add_executable (${TARGET_NAME}
        app3.cpp)

    target_compile_definitions(${TARGET_NAME} PRIVATE -DMACHINE_ID=${MACHINE_ID} -DAPP_ID=${APP_ID})

    target_link_libraries(${TARGET_NAME}
        GTest::gtest_main
        GTest::gmock_main
        ${THIS_TEST_NAME}_comapi
        bt_utils)

    add_dependencies(${THIS_TEST_NAME}
        ${TARGET_NAME})

    install(
        TARGETS ${TARGET_NAME}
        DESTINATION ${INSTALL_FOLDER}/bin/${MACHINE_ID} 
        COMPONENT ${THIS_TEST_NAME}
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        EXCLUDE_FROM_ALL)

    install(
        TARGETS ${TARGET_NAME}
        DESTINATION ${INSTALL_FOLDER}/bin/${MACHINE_ID} 
        COMPONENT COM_TEST_IT
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        EXCLUDE_FROM_ALL)

endfunction()

CREATE_APP(FS1 1)
CREATE_APP(FS1 2)
CREATE_APP(FS2 1)
CREATE_APP(FS2 2)
