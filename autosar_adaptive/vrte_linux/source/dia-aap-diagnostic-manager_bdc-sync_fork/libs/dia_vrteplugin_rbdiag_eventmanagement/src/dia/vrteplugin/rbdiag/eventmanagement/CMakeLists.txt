#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

target_sources(${DIA_DIAGNOSTIC_MANAGER_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT}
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
