set(VM_MGR_LIB vm_mgr)

set(SOURCE_CODE_PATH_PREFIX ${STM_CORE_DIR}/vendors/${SDK_VENDOR}/vm)

add_library(${VM_MGR_LIB} STATIC
    ${SOURCE_CODE_PATH_PREFIX}/src/VmStateMgr.cpp
    VmStateMgrTest.cpp)

target_include_directories(${VM_MGR_LIB} PUBLIC
    ./include
    ${COMMON_DIR}
    ${SOURCE_CODE_PATH_PREFIX}/include)

generate_py_enum(
    INPUT_DIR
        ${SOURCE_CODE_PATH_PREFIX}/py_enum
    DEFAULT_NS
        stm
)

target_link_libraries(${VM_MGR_LIB} PUBLIC
    STM::LOG
    STM::MSG_LOOP
    STM::IPC
    STM::FUNC_REPLACEMENT)

add_library(STM::VM ALIAS ${VM_MGR_LIB})
