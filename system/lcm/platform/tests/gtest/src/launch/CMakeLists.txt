set(LAUNCHER_LIB launch_lib)

set(SOURCE_CODE_PATH_PREFIX ${STM_CORE_DIR}/stm-generic/launch)

add_library(${LAUNCHER_LIB} STATIC
    ${SOURCE_CODE_PATH_PREFIX}/src/Launcher.cpp
    ${SOURCE_CODE_PATH_PREFIX}/src/FgStateCollector.cpp
    ${SOURCE_CODE_PATH_PREFIX}/src/AswLauncher.cpp
    ${SOURCE_CODE_PATH_PREFIX}/src/AppStateCollector.cpp
    FgStateCollectorTest.cpp
    AswLauncherTest.cpp
    AppStateCollectorTest.cpp)

generate_py_enum(
    INPUT_DIR
        ${SOURCE_CODE_PATH_PREFIX}/py_enum
    DEFAULT_NS
        stm
)

target_include_directories(${LAUNCHER_LIB} PUBLIC
    ${SOURCE_CODE_PATH_PREFIX}/include
    include
    ${COMMON_DIR}
    ${PY_ENUM_GEN_DIR})

target_link_libraries(${LAUNCHER_LIB} PUBLIC
    STM::LOG
    STM::UTILITIES
    STM::IPC
    STM::MSG_LOOP)

add_library(STM::LAUNCHER ALIAS ${LAUNCHER_LIB})
