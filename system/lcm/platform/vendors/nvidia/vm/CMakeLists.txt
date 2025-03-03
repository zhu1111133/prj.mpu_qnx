set(VM_MGR_LIB vm_mgr)

add_library(${VM_MGR_LIB} STATIC
    src/VmStateMgr.cpp)

target_include_directories(${VM_MGR_LIB} PUBLIC
    ${COMMON_DIR}
    ${COMMON_DIR}/include
    ${STM_GEN_DIR}
    ${STM_PROJECT_DIR}/include
    include)

target_link_libraries(${VM_MGR_LIB} PUBLIC
    STM::LOG
    STM::MSG_LOOP
    STM::IPC
    STM::UTILITIES
    STM::LAUNCHER
    STM::OS_INFRASTRUCTURE)

add_library(STM::VM ALIAS ${VM_MGR_LIB})
