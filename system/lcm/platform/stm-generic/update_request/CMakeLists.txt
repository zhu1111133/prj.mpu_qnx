include(vrteb_fs_cli)   # ara::com interface generator

vrteb_generate_comapi(
    SERVICE            ara.sm.update_request.updaterequest
    OUTDIR             ${STM_GEN_DIR}
    SKELETON_LIB       updaterequest-comapi-skeleton
    MANUAL_DEP         TRUE
    ARXML              ${COM_INTERFACE_PATH}/stm-aap-state-manager-provided-port-update_request.arxml
                       ${COM_INTERFACE_PATH}/stm-aap-state-manager-update_request.arxml
    FTL_PATH           ${COM_FTL_DIR}
)

set(UPDATE_REQUEST_LIB update_request)

add_library(${UPDATE_REQUEST_LIB} STATIC
    UpdateRequestSkeletonImpl.cpp
    updatepersistency.cpp)

target_include_directories(${UPDATE_REQUEST_LIB} PUBLIC
    ./)

target_link_libraries(${UPDATE_REQUEST_LIB} PUBLIC
    STM::LOG
    STM::UTILITIES
    STM::PERSIST
    STM::IPC
    STM::MSG_LOOP
    updaterequest-comapi-skeleton)

add_library(STM::UPDATE_REQUEST ALIAS ${UPDATE_REQUEST_LIB})
