set(STM_SH_LIB stm-sh)


file(GLOB_RECURSE ARXML_FILES "${ARXML_INTEGRATION_PATH}/*.arxml")
file(GLOB_RECURSE LCM_COMPONENT "${ARXML_EXECUTABLE_PATH}/LCM/*.arxml")
#file(GLOB_RECURSE LCM_BIN_COMPONENT "${VRTE_CFG_PATH}/j6e_single_machine/ExecutionManifest/*.arxml")
file(GLOB_RECURSE LCM_COM_COMPONENT "${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerin_diag_active_request.arxml")
message("----------BEGIN OF sh build CFG OUTPUT----------")
message(STATUS "LCM_COMPONENT                 : ${LCM_COMPONENT}")
message(STATUS "LCM_COM_COMPONENT                     : ${LCM_COM_COMPONENT}")
message(STATUS "ARXML_FILES            : ${ARXML_FILES}")
message("----------END OF sh build CFG OUTPUT----------")
set (STM_PHM_CFG_ARXML ${ARXML_FILES} ${LCM_COMPONENT} ${LCM_BIN_COMPONENT} ${LCM_COM_COMPONENT})

vrteb_generate_phm(
    OUTDIR             ${STM_GEN_DIR}
    PHM_LIB            phm_supervised_entity_lib
    ARXML              ${STM_PHM_CFG_ARXML}
    MANUAL_DEP         ON
    VERBOSE            ON
    OTHER_TOOL_OPTIONS --ftlpath ${ARA_PHM_FTL_INSTALL_DIR})

set(STM_SH_PUBLIC_HEADER
    include/isupervisionhandler.hpp
    include/supervisionhandler.hpp
    include/alivesupervision.hpp
    include/supervisionhandlerproject.hpp)

set(STM_SH_SRCS
    src/supervisionhandler.cpp
    src/alivesupervision.cpp
    src/supervisionhandlerproject.cpp)

add_library(${STM_SH_LIB} STATIC
    ${STM_SH_PUBLIC_HEADER}
    ${STM_SH_SRCS})

target_include_directories(${STM_SH_LIB} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(${STM_SH_LIB} PUBLIC
    phm_supervised_entity_lib
    STM::LOG
    STM::MSG_LOOP
    STM::ERROR_REPORT)

add_library(STM::SH ALIAS ${STM_SH_LIB})