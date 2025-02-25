set(EXE_APP_NAME "lcm_reboot")

add_executable(${EXE_APP_NAME} lcm_reboot.cpp)

vrteb_strip_debug(TARGET_NAME ${EXE_APP_NAME} INSTALL_STRIPPED_DIR /opt/app/lcm_reboot/bin)