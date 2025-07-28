# @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

target_sources(rb-dm-rbdiag-udsservices-vrte
    PRIVATE
        "AraComUdsServiceFactory.cpp"
        "AraComUdsServiceFactory.h"
        "AuthenticationService.cpp"
        "AuthenticationService.h"
        "ConversationAdapter.cpp"
        "ConversationAdapter.h"
        "EcuResetRequest.cpp"
        "EcuResetRequest.h"
        "GenericService.cpp"
        "GenericService.h"
        "ReadByDataElement.cpp"
        "ReadByDataElement.h"
        "ReadDataByIdentifier.cpp"
        "ReadDataByIdentifier.h"
        "ReadVinByDid.cpp"
        "ReadVinByDid.h"
        "RoutineControl.cpp"
        "RoutineControl.h"
        "SecurityLevelAccess.cpp"
        "SecurityLevelAccess.h"
        "ServiceValidation.cpp"
        "ServiceValidation.h"
        "ServiceValidationManufacturer.cpp"
        "ServiceValidationManufacturer.h"
        "ServiceValidationSupplier.cpp"
        "ServiceValidationSupplier.h"
        "VrteInternalNrcMapping.hpp"
        "VrtePluginRbDiagUdsServices.cpp"
        "VrtePluginRbDiagUdsServices.h"
        "WriteDataByIdentifier.cpp"
        "WriteDataByIdentifier.h"
)

target_link_libraries(rb-dm-rbdiag-udsservices-vrte
    PRIVATE
        ${RB_DIAG_COMMON_OBJ_LIB}
)

add_subdirectory(authentication)
