# @copyright 2020-2023 Robert Bosch GmbH. All rights reserved.

# Add DCM related sources to rb_diag_udsservices component
target_sources(${RB_DIAG_UDSSERVICES_OBJ_LIB}
    PRIVATE
        "internal/AraUdsServiceHandler.cpp"
        "internal/AraUdsServiceHandler.h"
        "internal/AuthenticationImpl.cpp"
        "internal/AuthenticationImpl.h"
        "internal/CancelNotifier.cpp"
        "internal/CancelNotifier.h"
        "internal/ConversationImpl.cpp"
        "internal/ConversationImpl.h"
        "internal/EcuResetRequestImpl.cpp"
        "internal/EcuResetRequestImpl.h"
        "internal/GenericDataIdentifierImpl.cpp"
        "internal/GenericDataIdentifierImpl.h"
        "internal/GenericRoutineImpl.cpp"
        "internal/GenericRoutineImpl.h"
        "internal/GenericUdsServiceImpl.cpp"
        "internal/GenericUdsServiceImpl.h"
        "internal/PrivateApi.h"
        "internal/SecurityAccessImpl.cpp"
        "internal/SecurityAccessImpl.h"
        "internal/ServiceValidationImpl.cpp"
        "internal/ServiceValidationImpl.h"
        "authentication.cpp"
        "cancellation_handler.cpp"
        "conversation.cpp"
        "ecu_reset_request.cpp"
        "generic_data_identifier.cpp"
        "generic_routine.cpp"
        "generic_uds_service.cpp"
        "meta_info.cpp"
        "security_access.cpp"
        "service_validation.cpp"
)

# Add DEM related sources to rb_diag_eventmanagement component
target_sources(${RB_DIAG_EVENTMANAGEMENT_OBJ_LIB}
    PRIVATE
        "internal/EventImpl.cpp"
        "internal/EventImpl.h"
        "internal/ConditionImpl.cpp"
        "internal/ConditionImpl.h"
        "internal/OperationCycleImpl.cpp"
        "internal/DTCInformationImpl.cpp"
        "dtc_information.cpp"
        "event.cpp"
        "monitor.cpp"
        "operation_cycle.cpp"
        "condition.cpp"
)
