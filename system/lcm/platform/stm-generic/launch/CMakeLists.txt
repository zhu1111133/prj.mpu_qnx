set(LAUNCHER_LIB launcher_lib)

add_library(${LAUNCHER_LIB} STATIC
    src/Launcher.cpp
    src/FgStateCollector.cpp
    src/AswLauncher.cpp
    src/AppStateCollector.cpp
    src/ParameterUpdateResult.cpp
    src/TriggerOutAppMIf.cpp)

target_include_directories(${LAUNCHER_LIB} PUBLIC
    include
    ${COMMON_DIR}
    ${STM_PROJECT_DIR}/include
    ${PY_ENUM_GEN_DIR})

generate_py_enum(
    INPUT_DIR
        ${CMAKE_CURRENT_SOURCE_DIR}/py_enum
    DEFAULT_NS
        stm
)

target_link_libraries(${LAUNCHER_LIB} PUBLIC
    STM::LOG
    STM::UTILITIES
    STM::IPC
    STM::MSG_LOOP)

add_library(STM::LAUNCHER ALIAS ${LAUNCHER_LIB})
