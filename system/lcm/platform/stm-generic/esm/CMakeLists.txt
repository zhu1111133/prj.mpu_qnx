set(ESM_LIB esm)

add_library(${ESM_LIB} STATIC
    src/SysModeMgr.cpp
    src/SysModeSetImpl.cpp
    src/SysModeGetImpl.cpp
    src/McuSysModeProxy.cpp
    src/SocSysModeProxy.cpp)

target_include_directories(${ESM_LIB} PUBLIC
    include
    include/esm
    ${PY_ENUM_GEN_DIR})

target_link_libraries(${ESM_LIB} PUBLIC
    STM::LOG
    STM::UTILITIES
    STM::IPC
    STM::MSG_LOOP)

if (ECU_MODE_HAS_SLAVE)
    target_compile_definitions(${ESM_LIB} PUBLIC ECU_NUM=2)
else ()
    target_compile_definitions(${ESM_LIB} PUBLIC ECU_NUM=1)
endif()

add_library(STM::ESM ALIAS ${ESM_LIB})
