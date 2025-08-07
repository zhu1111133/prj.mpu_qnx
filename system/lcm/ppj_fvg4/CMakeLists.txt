cmake_minimum_required(VERSION 3.13.0)
project(stm DESCRIPTION "STM")

include($ENV{ROOT_CUSTOMER_PATH}/macros.cmake)
# configure project-specific variables
include(${CMAKE_CURRENT_SOURCE_DIR}/env_set.cmake)
# configure project-specific variables
include(${CMAKE_CURRENT_SOURCE_DIR}/file_path_set.cmake)
# configure project-specific variables
include(${CMAKE_CURRENT_SOURCE_DIR}/prj.cmake)

# compile platform related code
include(stm-core)

# generate executable according to the specific project
set(RB_STM_DAEMON rb-stm)


add_executable(${RB_STM_DAEMON} main.cpp)

if(NOT BUILD_STATIC_LIBS)
    # Force the linker to make all of the symbols in the executable available for dynamic linking
    set_target_properties(${RB_STM_DAEMON} PROPERTIES ENABLE_EXPORTS ON)

    target_link_libraries(${RB_STM_DAEMON} PUBLIC
        -Wl,--export-dynamic -Wl,--whole-archive stm-generic -Wl,--no-whole-archive)
endif()

target_link_libraries(${RB_STM_DAEMON} PUBLIC
    stm-generic)

install(TARGETS ${RB_STM_DAEMON}
    ARCHIVE DESTINATION ${INSTALL_PREFIX}/opt/vrte/stm-project/lib
    LIBRARY DESTINATION ${INSTALL_PREFIX}/opt/vrte/stm-project/lib
    RUNTIME DESTINATION ${INSTALL_PREFIX}/opt/vrte/stm-project/bin
    PERMISSIONS
        OWNER_EXECUTE OWNER_WRITE OWNER_READ
        GROUP_EXECUTE GROUP_READ
        WORLD_EXECUTE WORLD_READ)

set(LCM_TESTER_BIN ${STM_PROJECT_DIR}/prebuild/bin/lcm_tester)
install(FILES  ${LCM_TESTER_BIN}
        DESTINATION ${INSTALL_PREFIX}/opt/app/lcm_tester/bin/
        PERMISSIONS
        OWNER_EXECUTE OWNER_WRITE OWNER_READ
        GROUP_EXECUTE GROUP_READ
        WORLD_EXECUTE WORLD_READ)

set(LCM_REBOOT ${STM_PROJECT_DIR}/prebuild/bin/lcm_reboot)
install(FILES  ${LCM_REBOOT}
        DESTINATION ${INSTALL_PREFIX}/opt/debug/bin/
        PERMISSIONS
        OWNER_EXECUTE OWNER_WRITE OWNER_READ
        GROUP_EXECUTE GROUP_READ
        WORLD_EXECUTE WORLD_READ)
