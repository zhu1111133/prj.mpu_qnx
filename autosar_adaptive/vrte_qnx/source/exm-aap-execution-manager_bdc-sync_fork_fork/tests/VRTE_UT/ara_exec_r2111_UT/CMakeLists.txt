# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

if(${AR_VERSION} STREQUAL "R2111")
        setup_unit_test_base()

        target_sources(${THIS_TEST_NAME}
                PRIVATE
                main.cpp
                ara_exec_r2111_UT.cpp
                ${EM_APPL}/deliverables/src/exclt/src/ExecutionClientImpl.cpp
                ${EM_APPL}/deliverables/src/ara_exec_execution_client/src/ExecutionClientR2111.cpp
        )

        target_link_libraries(${THIS_TEST_NAME}
                PRIVATE EXM::ARA_EXEC_SHARED
                PRIVATE EXM::TEST_COMMON
                PRIVATE EXM::TEST_FCT_REPLACEMENT
                PRIVATE test_support
                PRIVATE vrte::pipc_sa)

        # exclude rapidjson from coverage
        # target_include_directories(${THIS_TEST_NAME} PRIVATE ${EM_APPL}/test/OSS/rapidjson/include)
        target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
                ${EM_APPL}/deliverables/src/ara_exec_execution_client/inc/
                ${EM_APPL}/deliverables/src/exclt/inc/
                ${EM_APPL}/deliverables/inc/${AR_VERSION}/
                ${EM_APPL}/deliverables/inc/
        )
endif()
