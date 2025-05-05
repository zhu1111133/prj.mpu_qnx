set(POWER_MANAGER_LIB power_manager)

set(SOURCE_CODE_PATH_PREFIX ${STM_CORE_DIR}/stm-generic/pm)

add_library(${POWER_MANAGER_LIB} STATIC
    ${SOURCE_CODE_PATH_PREFIX}/src/PowerManager.cpp
    PowerManagerTest.cpp)

target_include_directories(${POWER_MANAGER_LIB} PUBLIC
    ${SOURCE_CODE_PATH_PREFIX}/../include
    ${SOURCE_CODE_PATH_PREFIX}/include
    ${PY_ENUM_GEN_DIR}
    include)

target_link_libraries(${POWER_MANAGER_LIB} PUBLIC
    STM::LOG
    STM::UTILITIES
    STM::IPC
    STM::MSG_LOOP)
    # STM::ESM)

add_library(STM::POWER_MGR ALIAS ${POWER_MANAGER_LIB})
