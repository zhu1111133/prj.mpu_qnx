# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************
string(REGEX REPLACE ".*/\(.*\)" "\\1" CURDIR ${CMAKE_CURRENT_SOURCE_DIR})
set(SOFTWARE_COMPONENT_NAME ${CURDIR})

message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component Start ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")
set(ARACOM_IFGEN "${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}")


add_library(${SOFTWARE_COMPONENT_NAME} STATIC)
set_target_properties(${SOFTWARE_COMPONENT_NAME} PROPERTIES POSITION_INDEPENDENT_CODE on)

file(GLOB COMPONENT_SRC_LIST ./src/*.cpp ./inc/*.hpp ./inc/*.h)

target_sources(${SOFTWARE_COMPONENT_NAME}
        PRIVATE
        ${COMPONENT_SRC_LIST}
        )

#/home/xbe3szh/Desktop/test_mpc4/UT_SWupdate/src/app/Ucmm/Components/UcmmProvider
target_include_directories(${SOFTWARE_COMPONENT_NAME} PUBLIC
        ${PROJ_ROOT}/src/app/Ucmm/Common/
        ${PROJ_ROOT}/src/app/Ucmm/Components/UcmmProvider/inc/
        ${PROJ_ROOT}/src/app/Ucmm/Components/UcmmProvider/inc/ara
    )
########   FINDING NEEDED PACKAGES BELOW  #######

link_and_include_autosar(${SOFTWARE_COMPONENT_NAME})
link_and_include_poco(${SOFTWARE_COMPONENT_NAME})
link_and_include_utility(${SOFTWARE_COMPONENT_NAME})

########   FINDING NEEDED PACKAGES ABOVE  #######

########   generate C++ src files from ARXML files  ########
set(ARXML_FILES
        # Interfaces
        ${UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR}/ucmm_types.arxml
        ${UCM_VPKGMANAGER_INTERFACES_ARXML}
        ${UCM_PKGMANAGER_ARA_INTERFACES_ARXML}
        ${UCM_VDA_INTERFACES_ARXML}
        ${UCM_VSM_INTERFACES_ARXML}
        )

#generate_cpp_from_arxml_skeleton(
#        VERBOSE
#        SOFTWARE_COMPONENT_NAME ${SOFTWARE_COMPONENT_NAME}
#        SERVICE
#        ara.ucm.vpkgmgr.vehiclepackagemanagement
#        ara.ucm.pkgmgr.vehiclestatemanager##
#
#        ARXML ${ARXML_FILES}
#)

message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component End ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")
