include(common)

# set CXX flags after base.cmake to get the more tolerant context
set(CMAKE_CXX_FLAGS "\
    ${CMAKE_CXX_FLAGS} \
    -std=c++14 \
    -Wall \
    -Wno-undef \
    -Wno-useless-cast \
    -Wno-conversion \
    -Wno-shift-count-overflow \
    -fprofile-arcs \
    -ftest-coverage \
    -D_GLIBCXX_USE_C99=1 \
    -Wno-noexcept-type \
    -fno-strict-aliasing \
    -Wno-unused-variable \
    -g")

add_compile_options(-g -O0)
add_definitions("-D__LINUX__")
add_definitions("-DUNIT_TEST")

# not in any module, like main.cpp, put here
# ara::core
# generated structures/classes from arxml
# STM::PERSIST
# put gmock include directories here to avoid conflict with prebuild
include_directories(
    ${GTEST_CONTEXT_DIR}/gtest/googlemock/include
    ${GTEST_CONTEXT_DIR}/gtest/googletest/include
    ${STM_GTEST_DIR}/common
    ${STM_GTEST_DIR}/dummy_include
    ${STM_GTEST_DIR}
    ${COMMON_DIR}
    ${STM_CORE_DIR}/persistency/include
    ${STM_CORE_DIR}/stm-generic/include
    ${PY_ENUM_GEN_DIR})

# common libraries which will be used in other UT modules
add_subdirectory(${STM_CORE_DIR}/fake_libraries/log log)

# STM::PERSIST will be mocked

# compile function_replacement
add_subdirectory(${STM_GTEST_DIR}/common/function_replacement function_replacement)

# add test modules
add_subdirectory(${STM_GTEST_DIR}/src/utilities utilities)                          # generate STM::UTILITIES
add_subdirectory(${STM_GTEST_DIR}/src/msg_loop msg_loop)                            # generate STM::MSG_LOOP
# STM::IPC will be tested by mock handler, as einc is not testable
add_subdirectory(${STM_GTEST_DIR}/src/ipc ipc)                                      # generate STM::IPC
#add_subdirectory(${STM_GTEST_DIR}/src/mcu_proxy mcu_proxy)                          # generate STM::MCU_PROXY
add_subdirectory(${STM_GTEST_DIR}/src/esm esm)                                      # generate STM::ESM
add_subdirectory(${STM_GTEST_DIR}/src/pm pm)                                        # generate STM::POWER_MGR
add_subdirectory(${STM_GTEST_DIR}/src/sh sh)                                        # generate STM::SH
add_subdirectory(${STM_GTEST_DIR}/src/launch launch)                                # generate STM::LAUNCHER
add_subdirectory(${STM_GTEST_DIR}/src/fgm fgm)                                      # generate STM::FGM
add_subdirectory(${STM_GTEST_DIR}/src/sm sm)                                        # generate STM::SM

set(ALL_COMMON_CODE
    ${STM_GTEST_DIR}/src/main.cpp)
