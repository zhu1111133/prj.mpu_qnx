set(EXE_APP_NAME "lcm_tester_cmdline")

add_executable(${EXE_APP_NAME}
    src/LcmTesterCmdline.cpp
    src/tester_main.cpp)

target_include_directories(${EXE_APP_NAME}
    PUBLIC
        include)

target_link_libraries(${EXE_APP_NAME}
    PRIVATE
        STM::TESTER_CORE)

vrteb_strip_debug(TARGET_NAME ${EXE_APP_NAME} INSTALL_STRIPPED_DIR ${INSTALL_PREFIX}/opt/app/lcm_tester/bin)
