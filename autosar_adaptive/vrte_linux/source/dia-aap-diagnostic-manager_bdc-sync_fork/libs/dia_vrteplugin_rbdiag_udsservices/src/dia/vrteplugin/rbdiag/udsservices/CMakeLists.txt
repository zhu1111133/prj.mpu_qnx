#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

target_sources(${DIA_DIAGNOSTIC_MANAGER_LIB_VRTE_RBDIAG_UDSSERVICES}
    PRIVATE
        "AbstractUdsServiceFactory.h"
        "AraComUdsServiceFactory.cpp"
        "AraComUdsServiceFactory.h"
        "AraComUdsServiceHandlerWrapper.cpp"
        "AraComUdsServiceHandlerWrapper.h"
        "AuthenticationService.cpp"
        "AuthenticationService.h"
        "IActivatable.h"
        "IUdsServiceHandlerWrapper.h"
        "IUdsServiceListener.h"
        "VrtePluginRbDiagUdsServices.cpp"
        "VrtePluginRbDiagUdsServices.h"
        "ReadDataByIdentifier.cpp"
        "ReadByDataElement.cpp"
        "ReadDataByIdentifier.h"
        "ReadExtDataRecordByDataElement.cpp"
        "ReadExtDataRecordByDataElement.h"
        "RoutineControl.cpp"
        "RoutineControl.h"
        "ServiceCreator.cpp"
        "ServiceCreator.h"
        "WriteDataByIdentifier.cpp"
        "WriteDataByIdentifier.h"
        "GenericService.cpp"
        "GenericService.h"
        "SecurityLevelAccess.cpp"
        "SecurityLevelAccess.h"
        "VrteInternalNrcMapping.hpp"
        "EcuResetRequest.cpp"
        "EcuResetRequest.h"
        "ServiceValidation.cpp"
        "ServiceValidation.h"
        "ServiceValidationManufacturer.cpp"
        "ServiceValidationManufacturer.h"
        "ServiceValidationSupplier.cpp"
        "ServiceValidationSupplier.h"
)
