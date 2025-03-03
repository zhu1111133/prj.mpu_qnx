# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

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
  install(FILES ../tests/common/mocks/Mock_IExecutionClient_R1911.hpp
    ../tests/common/mocks/Mock_IStateClient_R2011.hpp
    ../tests/common/mocks/Mock_IExecutionClientExt.hpp
    DESTINATION share/include/mocks
  )

  if(TARGET exm_state_client)
    install(DIRECTORY inc/bosch DESTINATION include COMPONENT exm_state_client)

    if(${AR_VERSION} STREQUAL "R1911")
      install(FILES inc/R1911/ara/exec/exec_error_domain.h
        inc/R1911/ara/exec/execution_error_event.h
        inc/R1911/ara/exec/function_group_state.h
        inc/R1911/ara/exec/function_group.h
        inc/R1911/ara/exec/state_client.h
        inc/R1911/ara/exec/IStateClient.hpp
        DESTINATION include COMPONENT exm_state_client)
    elseif(${AR_VERSION} STREQUAL "R2011")
      install(FILES inc/R2011/ara/exec/exec_error_domain.h
        inc/R2011/ara/exec/execution_error_event.h
        inc/R2011/ara/exec/function_group_state.h
        inc/R2011/ara/exec/function_group.h
        inc/R2011/ara/exec/state_client.h
        inc/R2011/ara/exec/IStateClient.hpp
        DESTINATION include COMPONENT exm_state_client)
    elseif(${AR_VERSION} STREQUAL "R2111")
      install(FILES inc/R2111/ara/exec/exec_error_domain.h
        inc/R2111/ara/exec/execution_error_event.h
        inc/R2111/ara/exec/function_group_state.h
        inc/R2111/ara/exec/function_group.h
        inc/R2111/ara/exec/state_client.h
        inc/R2111/ara/exec/IStateClient.hpp
        DESTINATION include COMPONENT exm_state_client)
    endif()
  endif()

  if(TARGET exm_execution_client)
    install(DIRECTORY inc/bosch DESTINATION include COMPONENT exm_execution_client)

    if(${AR_VERSION} STREQUAL "R1911")
      install(FILES inc/R1911/ara/exec/exec_error_domain.h
        inc/R1911/ara/exec/execution_client.h
        inc/R1911/ara/exec/IExecutionClient.hpp
        DESTINATION include COMPONENT exm_execution_client)
    elseif(${AR_VERSION} STREQUAL "R2011")
      install(FILES inc/R2011/ara/exec/exec_error_domain.h
        inc/R2011/ara/exec/execution_client.h
        inc/R2011/ara/exec/IExecutionClient.hpp
        DESTINATION include COMPONENT exm_execution_client)
    elseif(${AR_VERSION} STREQUAL "R2111")
      install(FILES inc/R2111/ara/exec/exec_error_domain.h
        inc/R2111/ara/exec/execution_client.h
        inc/R2111/ara/exec/IExecutionClient.hpp
        DESTINATION include COMPONENT exm_execution_client)
    endif()
  endif()
endif()