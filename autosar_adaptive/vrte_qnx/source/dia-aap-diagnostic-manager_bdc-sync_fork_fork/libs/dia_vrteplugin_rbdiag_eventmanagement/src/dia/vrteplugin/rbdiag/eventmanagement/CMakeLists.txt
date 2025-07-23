# @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

target_sources(rb-dm-rbdiag-eventmanagement-vrte
    PRIVATE
        "CEventConfigurationStorage.cpp"
        "CEventConfigurationStorage.h"
        "CRbDiagDTCInformationManager.cpp"
        "CRbDiagDTCInformationManager.h"
        "CRbDiagDTCInformationSkeleton.cpp"
        "CRbDiagDTCInformationSkeleton.h"
        "CRbDiagMonitorManager.cpp"
        "CRbDiagMonitorManager.h"
        "CRbDiagMonitorWrapper.cpp"
        "CRbDiagMonitorWrapper.h"
        "CRbDiagOperationCycleManager.cpp"
        "CRbDiagOperationCycleManager.h"
        "CRbDiagOperationCycleSkeleton.cpp"
        "CRbDiagOperationCycleSkeleton.h"
        "CVrtePluginRbDiagEventManagement.cpp"
        "CVrtePluginRbDiagEventManagement.h"
)
