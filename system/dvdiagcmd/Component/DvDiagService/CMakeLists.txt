# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2019. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------
 
set(SOFTWARE_COMPONENT_NAME DvDiagService)

add_library(${SOFTWARE_COMPONENT_NAME} STATIC)

target_sources(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/src/${SOFTWARE_COMPONENT_NAME}.cpp
        
)

### ARA::COM
find_package(com-communication-manager CONFIG REQUIRED)

### ARA::LOG
find_package(log-framework-if CONFIG REQUIRED)

### ARA::EXEC
find_package(exm-executionclient-lib CONFIG REQUIRED)

### ARA::PER
find_package(per-lib CONFIG REQUIRED)


target_link_libraries(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${com-communication-manager_LIBRARIES}
        ${log-framework-if_LIBRARIES}   
        ${exm-executionclient-LIBRARIES}
        ${PER_LIB_LIBRARIES}
)

target_include_directories(${SOFTWARE_COMPONENT_NAME}
    PUBLIC
    ${log-framework-if_INCLUDE_DIRS}
)

#################################################   FINDING NEEDED PACKAGES ABOVE  ##############################################################################################

target_include_directories(${SOFTWARE_COMPONENT_NAME}
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/_inc
)

### generate C++ src files from ARXML files
include(vrteb_fs_cli)

set(ARXML_FILES 
    # ###################### #
    # Component Specific     #
    # ###################### #
    ${CMAKE_CURRENT_LIST_DIR}/_arxml/${SOFTWARE_COMPONENT_NAME}_Component.arxml
           
    # Interfaces:
    ${PROJ_ROOT}/com/interfaces/DvDiagCmd.arxml

	# Executables are required since 21-08
 	${CMAKE_CURRENT_LIST_DIR}/../Executables/_arxml/Exe_DvDiagService_Executable.arxml
)

# trigger generation of skeletons via vrteb module
set(skeleton_lib_name_${SOFTWARE_COMPONENT_NAME} ${SOFTWARE_COMPONENT_NAME}_skeleton_lib)
vrteb_generate_comapi(
	
    SERVICE 
        com.bosch.wave3.psis.dvdiag_service
    OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
    SKELETON_LIB ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}}
    ARXML ${ARXML_FILES}
)
set(proxy_lib_name_${SOFTWARE_COMPONENT_NAME} svi_${SOFTWARE_COMPONENT_NAME}_proxy_lib)
vrteb_generate_comapi(
    SERVICE 
        com.bosch.wave3.psis.dvdiag_test
    OUTDIR ${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}
    PROXY_LIB ${proxy_lib_name_${SOFTWARE_COMPONENT_NAME}}
    ARXML ${ARXML_FILES}
)


target_link_libraries(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${skeleton_lib_name_${SOFTWARE_COMPONENT_NAME}}
        ${proxy_lib_name_${SOFTWARE_COMPONENT_NAME}}
)

add_definitions(-DPRODUCTIVECODE)


