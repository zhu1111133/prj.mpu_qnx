# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************


function(link_and_include_utility target)
        
    message(STATUS "link_and_include_utility ${TARGET_PLATFORMS_OS}")
    target_link_libraries(${target} PUBLIC Utility_swupdate)
    add_dependencies(${target}  Utility_swupdate)

    set(SUB_DIR_LIST "log" "utl" "debug" "app" "per" "com" "fsm" "arc" "zip" "doip" "cmdline" "hexparser" "net" "json" "autosar")

    #/home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/system/swupdate/src/utils
    set(TOP_DIR ${PROJ_ROOT}/system/swupdate/src/utils/)
    
    foreach (SUB_DIR ${SUB_DIR_LIST})
        target_include_directories(${target} PUBLIC ${TOP_DIR}/${SUB_DIR})
    endforeach ()


endfunction()

function(link_and_include_utility_without_autosar target)

    message(STATUS "link_and_include_utility_without_autosar ${TARGET_PLATFORMS_OS}")
    target_link_libraries(${target} PUBLIC Utility_without_autosar_swupdate)
    add_dependencies(${target}  Utility_without_autosar_swupdate)

    set(SUB_DIR_LIST "log" "utl" "debug" "app" "per" "com" "fsm" "arc" "zip" "doip" "cmdline" "hexparser" "net" "json" "type" )

    set(TOP_DIR ${PROJ_ROOT}/system/swupdate/src/utils/)
    
    foreach (SUB_DIR ${SUB_DIR_LIST})
        target_include_directories(${target} PUBLIC ${TOP_DIR}/${SUB_DIR})
    endforeach ()

endfunction()

function(build_utility)
    add_library(Utility_swupdate STATIC)
    set(SUB_DIR_LIST "log" "utl" "debug" "app" "per" "com" "fsm" "arc" "doip" "zip" "cmdline" "hexparser" "json" "autosar")

    foreach (SUB_DIR ${SUB_DIR_LIST})
    #/home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/system/swupdate/src/utils
        aux_source_directory(${PROJ_ROOT}/system/swupdate/src/utils/${SUB_DIR} LIB_SRC_LIST)
        target_include_directories(Utility_swupdate PRIVATE ${SUB_DIR})
    endforeach ()
    target_include_directories(Utility_swupdate PRIVATE ${PROJ_ROOT}/system/swupdate/src/utils/autosar/typedefine)

    target_sources(Utility_swupdate PRIVATE ${LIB_SRC_LIST})
    set_target_properties(Utility_swupdate PROPERTIES POSITION_INDEPENDENT_CODE ON)
    link_and_include_poco(Utility_swupdate)

    link_and_include_autosar(Utility_swupdate)

    install(TARGETS Utility_swupdate ARCHIVE DESTINATION ${INSTALL_PATH_LIB})
endfunction()

function(build_utility_without_autosar)
    add_library(Utility_without_autosar_swupdate STATIC)
    set(SUB_DIR_LIST "log" "utl" "debug" "app" "per" "com" "fsm" "arc" "doip" "zip" "cmdline" "hexparser" "json" "type")
    foreach (SUB_DIR ${SUB_DIR_LIST})
        aux_source_directory(${PROJ_ROOT}/src/utils/${SUB_DIR} LIB_SRC_LIST)
        target_include_directories(Utility_without_autosar_swupdate PRIVATE ${SUB_DIR})
    endforeach ()

    target_sources(Utility_without_autosar_swupdate PRIVATE ${LIB_SRC_LIST})
    set_target_properties(Utility_without_autosar_swupdate PROPERTIES POSITION_INDEPENDENT_CODE ON)
    link_and_include_poco(Utility_without_autosar_swupdate)

    install(TARGETS Utility_without_autosar_swupdate ARCHIVE DESTINATION ${INSTALL_PATH_LIB})

    include_directories(${POCO_INC_PATH})
endfunction()

