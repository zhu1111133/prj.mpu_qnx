
#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

add_library(psc SHARED src/ProcessDataBaseClient.cpp
    src/ProcessStateClient.cpp
    src/Psc_FcInit.cpp)

add_library(EXM::PSC ALIAS psc)

set_target_properties(psc PROPERTIES OUTPUT_NAME "xaap-processstate-client")

target_link_libraries(psc PUBLIC vrte::pipc_sa EXM::UTILS)

target_include_directories(psc BEFORE PRIVATE
    ${EM_APPL}/deliverables/src/process_state_client/inc
    ${EM_APPL}/deliverables/src/app_launcher/inc
    ${EM_APPL}/deliverables/inc/
    ${EM_APPL}/deliverables/inc/${AR_VERSION}
    ${EM_APPL}/deliverables/src/log/inc
    ${EM_APPL}/deliverables/src/utils/inc
    $<BUILD_INTERFACE:${core-types_INCLUDE_DIR}>
)

install(DIRECTORY inc/exm DESTINATION include/)
install(FILES ../utils/inc/utils/PrimaryConfig.hpp DESTINATION include/utils/)
install(FILES ../utils/inc/utils/Types.hpp DESTINATION include/utils/)
install(FILES ../utils/inc/utils/PmrTypes.hpp DESTINATION include/utils/)
install(FILES ../../inc/${AR_VERSION}/ara/exec/exec_error_domain.h DESTINATION include/ara/exec)


install(TARGETS psc LIBRARY DESTINATION lib COMPONENT UT)
install(TARGETS psc LIBRARY DESTINATION "${CMAKE_SOURCE_DIR}/_ut_libs" COMPONENT UT)
