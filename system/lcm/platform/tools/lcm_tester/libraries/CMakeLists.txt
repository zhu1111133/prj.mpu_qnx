set(LCM_TESTER_CORE lcm_tester_core)

add_library(${LCM_TESTER_CORE} STATIC
    src/CommandSet.cpp
    src/LcmCore.cpp
    src/sysmode_helper.cpp)

target_link_libraries(${LCM_TESTER_CORE}
    PUBLIC
        ${com-communication-manager_LIBRARIES}
        STM::PRETTY_LOG
        STM::MSG_LOOP
        skeleton_lib_name_lcm_tester
        proxy_lib_name_lcm_tester
        )

target_include_directories(${LCM_TESTER_CORE}
    PUBLIC
        ${COMMON_DIR}
        ${STM_GENERIC_DIR}/include
        ${PY_ENUM_GEN_DIR}
        ${com-communication-manager_INCLUDE_DIRS})

target_include_directories(${LCM_TESTER_CORE}
    PUBLIC
        include
        include/interface)

add_library(STM::TESTER_CORE ALIAS lcm_tester_core)