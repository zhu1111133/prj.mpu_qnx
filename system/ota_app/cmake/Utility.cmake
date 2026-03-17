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

    set(SUB_DIR_LIST "log" "utl" "debug" "app" "per" "fsm" "arc" "zip" "cmdline" "hexparser" "net" "json" "autosar")

    set(TOP_DIR ${PROJ_ROOT}/src/utils/)

    foreach (SUB_DIR ${SUB_DIR_LIST})
        target_include_directories(${target} PUBLIC ${TOP_DIR}/${SUB_DIR})
    endforeach ()

    # for utils/com
    set(VARIANT_COM_PATH "${PROJ_ROOT}/src/${CUSTOMER_VARIANT}_app/utils/com")
    set(COMMON_COM_PATH "${PROJ_ROOT}/src/utils/com")
    if(EXISTS "${VARIANT_COM_PATH}")
        set(COM_PATH ${VARIANT_COM_PATH})
    else()
        set(COM_PATH ${COMMON_COM_PATH})
    endif()
    target_include_directories(${target} PUBLIC ${COM_PATH})
    message(STATUS "utils/com folder at: ${COM_PATH}")

    # for doip 
    set(DOIP_PATH "${PROJ_ROOT}/src/${CUSTOMER_VARIANT}_app/utils/doip")
    if(NOT EXISTS "${DOIP_PATH}")
        message(FATAL_ERROR "DoIP include path not found for customer '${CUSTOMER_VARIANT}'! Expected: ${DOIP_PATH}")
    endif()
    target_include_directories(${target} PUBLIC ${DOIP_PATH})
endfunction()

function(link_and_include_utility_without_autosar target)

    message(STATUS "link_and_include_utility_without_autosar ${TARGET_PLATFORMS_OS}")
    target_link_libraries(${target} PUBLIC Utility_without_autosar_swupdate)
    add_dependencies(${target}  Utility_without_autosar_swupdate)

    set(SUB_DIR_LIST "log" "utl" "debug" "app" "per" "fsm" "arc" "zip" "cmdline" "hexparser" "net" "json" "type" )

    set(TOP_DIR ${PROJ_ROOT}/src/utils/)
    
    foreach (SUB_DIR ${SUB_DIR_LIST})
        target_include_directories(${target} PUBLIC ${TOP_DIR}/${SUB_DIR})
    endforeach ()

    # for utils/com
    set(VARIANT_COM_PATH "${PROJ_ROOT}/src/${CUSTOMER_VARIANT}_app/utils/com")
    set(COMMON_COM_PATH "${PROJ_ROOT}/src/utils/com")
    if(EXISTS "${VARIANT_COM_PATH}")
        set(COM_PATH ${VARIANT_COM_PATH})
    else()
        set(COM_PATH ${COMMON_COM_PATH})
    endif()
    target_include_directories(${target} PUBLIC ${COM_PATH})
    message(STATUS "utils/com folder at: ${COM_PATH}")

endfunction()

function(build_utility)
    # Add utils doip path for different customer
    #set(DOIP_PATH "${PROJ_ROOT}/src/ppj_fvg4_app/utils/doip")
    set(DOIP_PATH "${PROJ_ROOT}/src/${CUSTOMER_VARIANT}_app/utils/doip")

    if(NOT EXISTS "${DOIP_PATH}")
        message(FATAL_ERROR "DoIP folder not found! Expected at: ${DOIP_PATH}")
    endif()
    message(STATUS "DoIP folder at: ${DOIP_PATH}")

    add_library(Utility_swupdate STATIC)
    set(SUB_DIR_LIST "log" "utl" "debug" "app" "per" "fsm" "arc" "zip" "cmdline" "hexparser" "json" "autosar")
    
    foreach (SUB_DIR ${SUB_DIR_LIST})
        aux_source_directory(${PROJ_ROOT}/src/utils/${SUB_DIR} LIB_SRC_LIST)
        target_include_directories(Utility_swupdate PRIVATE ${SUB_DIR})
    endforeach ()
    target_include_directories(Utility_swupdate 
        PRIVATE ${PROJ_ROOT}/src/utils/autosar/typedefine
        PRIVATE ${DOIP_PATH}/)

    # for utils/com
    set(VARIANT_COM_PATH "${PROJ_ROOT}/src/${CUSTOMER_VARIANT}_app/utils/com")
    set(COMMON_COM_PATH "${PROJ_ROOT}/src/utils/com")
    if(EXISTS "${VARIANT_COM_PATH}")
        set(COM_PATH ${VARIANT_COM_PATH})
    else()
        set(COM_PATH ${COMMON_COM_PATH})
    endif()
    aux_source_directory(${COM_PATH} TMP_SRC_LIST)
    list(APPEND LIB_SRC_LIST ${TMP_SRC_LIST})
    target_include_directories(Utility_swupdate PRIVATE ${COM_PATH})
    message(STATUS "utils/com folder at: ${COM_PATH}")

    target_sources(Utility_swupdate PRIVATE ${LIB_SRC_LIST})
    set_target_properties(Utility_swupdate PROPERTIES POSITION_INDEPENDENT_CODE ON)
    link_and_include_poco(Utility_swupdate)

    link_and_include_autosar(Utility_swupdate)

    install(TARGETS Utility_swupdate ARCHIVE DESTINATION ${INSTALL_PATH_LIB})
endfunction()

function(build_utility_without_autosar)
    add_library(Utility_without_autosar_swupdate STATIC)
    set(SUB_DIR_LIST "log" "utl" "debug" "app" "per" "com" "fsm" "arc" "zip" "cmdline" "hexparser" "json" "type")
    foreach (SUB_DIR ${SUB_DIR_LIST})
        aux_source_directory(${PROJ_ROOT}/src/utils/${SUB_DIR} LIB_SRC_LIST)
        target_include_directories(Utility_without_autosar_swupdate PRIVATE ${SUB_DIR})
    endforeach ()

    # for utils/com
    set(VARIANT_COM_PATH "${PROJ_ROOT}/src/${CUSTOMER_VARIANT}_app/utils/com")
    set(COMMON_COM_PATH "${PROJ_ROOT}/src/utils/com")
    if(EXISTS "${VARIANT_COM_PATH}")
        set(COM_PATH ${VARIANT_COM_PATH})
    else()
        set(COM_PATH ${COMMON_COM_PATH})
    endif()
    aux_source_directory(${COM_PATH} TMP_SRC_LIST)
    list(APPEND LIB_SRC_LIST ${TMP_SRC_LIST})
    target_include_directories(Utility_without_autosar_swupdate PRIVATE ${COM_PATH})
    message(STATUS "utils/com folder at: ${COM_PATH}")

    target_sources(Utility_without_autosar_swupdate PRIVATE ${LIB_SRC_LIST})
    set_target_properties(Utility_without_autosar_swupdate PROPERTIES POSITION_INDEPENDENT_CODE ON)
    link_and_include_poco(Utility_without_autosar_swupdate)

    install(TARGETS Utility_without_autosar_swupdate ARCHIVE DESTINATION ${INSTALL_PATH_LIB})

    include_directories(${POCO_INC_PATH})
endfunction()

