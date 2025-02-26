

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

add_subdirectory(src)

if(NOT ${EXM_BUILD_SCOPE} STREQUAL "processstateclient")
  # Install all public headers
  install(DIRECTORY inc/bosch
    inc/${AR_VERSION}/
    src/ldr/inc/
    src/utils/inc/
    src/rep/inc/
    src/log/inc/
    DESTINATION include
  )

  # Install all provided mocks
  install(FILES
    ../tests/common/mocks/Mock_IExecutionClientExt.hpp
    DESTINATION share/include/mocks
  )

  if(TARGET exm_state_client)
    install(DIRECTORY inc/bosch DESTINATION include COMPONENT exm_state_client)

    install(FILES inc/R2111/ara/exec/exec_error_domain.h
      inc/R2111/ara/exec/execution_error_event.h
      inc/R2111/ara/exec/function_group_state.h
      inc/R2111/ara/exec/function_group.h
      inc/R2111/ara/exec/state_client.h
      inc/R2111/ara/exec/IStateClient.hpp
      DESTINATION include COMPONENT exm_state_client)

    if(TARGET exm_execution_client)
      install(DIRECTORY inc/bosch DESTINATION include COMPONENT exm_execution_client)
      install(FILES inc/R2111/ara/exec/exec_error_domain.h
        inc/R2111/ara/exec/execution_client.h
        inc/R2111/ara/exec/IExecutionClient.hpp
        DESTINATION include COMPONENT exm_execution_client)
    endif()
  endif()
endif()