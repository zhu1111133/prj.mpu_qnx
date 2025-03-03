# @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

set(RB_DIAG_UDSSERVICES_OBJ_LIB "rb-diag-udsservices-obj" CACHE INTERNAL "")

# rb_diag_udsservices object library
add_library(${RB_DIAG_UDSSERVICES_OBJ_LIB} OBJECT
    "ara_com/AraComConversationManager.cpp"
    "ara_com/AraComConversationManager.h"
    "ara_com/AraComUdsServiceSkeleton.cpp"
    "ara_com/AraComUdsServiceSkeleton.h"
    "ara_com/AraComUdsServiceSkeletonFactory.cpp"
    "ara_com/AraComUdsServiceSkeletonFactory.h"
    "internal/GenericDataElementImpl.cpp"
    "internal/GenericDataElementImpl.h"
    "AbstractUdsServiceSkeletonFactory.cpp"
    "AbstractUdsServiceSkeletonFactory.h"
    "IUdsServiceHandler.h"
    "IUdsServiceSkeleton.h"
    "UdsServiceRequestType.h"
)

target_link_libraries(${RB_DIAG_UDSSERVICES_OBJ_LIB}
    PRIVATE
        "$<BUILD_INTERFACE:${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG}_comapi>"
        "$<BUILD_INTERFACE:${RB_DIAG_COMMON_OBJ_LIB}>"
)

target_include_directories(${RB_DIAG_UDSSERVICES_OBJ_LIB}
    PUBLIC
        "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>"
        "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>"
)

coverage_ctc_instrument_target(${RB_DIAG_UDSSERVICES_OBJ_LIB})

# Make code relocatable so it can be used in shared library
set_target_properties(${RB_DIAG_UDSSERVICES_OBJ_LIB} PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)
