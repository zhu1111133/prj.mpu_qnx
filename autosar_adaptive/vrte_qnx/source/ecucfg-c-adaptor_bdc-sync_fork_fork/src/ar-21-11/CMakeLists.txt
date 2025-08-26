# **************************************************************************************************
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2021-2022. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of
# its contents to others without explicit authorization is prohibited. Offenders will be held liable
# for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# **************************************************************************************************

set(LOGCFG_ADAPTOR_LIB_SRCS log_cfg_adaptor.cpp)

add_library(${LIB_NAME}
    STATIC
        ${LOGCFG_ADAPTOR_LIB_SRCS}
        ${CMAKE_SOURCE_DIR}/src/core/log_cfg_adaptor_flatcfg.cpp
    )

target_include_directories(${LIB_NAME}
    PUBLIC
        ${flatcfg-lib_INCLUDE_DIRS}
        ${CMAKE_SOURCE_DIR}/src/core
        ${CMAKE_SOURCE_DIR}/include/bosch/vrte/${ARA_VERSION}
        ${CMAKE_BINARY_DIR}
    )

target_link_libraries(${LIB_NAME} PUBLIC ${core-types_LIBRARIES})

set_target_properties(${LIB_NAME} PROPERTIES
        POSITION_INDEPENDENT_CODE ON
    )

set(FLATCFG_TARGET "flatcfg-gen")
set(MACHINE_NAME "FS")
set(SWCL_LIST "swcl")

# Debugging options
if(DEBUG_CFG_ADAPTOR)
    add_definitions(-DDEBUG_CFG_ADAPTOR=1)
endif()

log_cfgs_generator(
    NAME
        ${LIB_NAME}
    ARXML_PATH
        ${CMAKE_SOURCE_DIR}/model
    TARGET_FS
        ${FLATCFG_TARGET}
    MACHINE_NAME
        ${MACHINE_NAME}
    SWCL_LIST
        ${SWCL_LIST}
    )

install(TARGETS ${LIB_NAME}
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        COMPONENT library
    )

# Add dependency to install_library, so it is built correctly
add_dependencies(build_library ${LIB_NAME})

############################## UT WORKAROUND PT2 ##############################
if (LOGCFG_ADAPTOR_ENABLE_TESTS)
    add_custom_command(TARGET ${LIB_NAME} POST_BUILD COMMAND cp -v $<TARGET_FILE:${LIB_NAME}> ${UT_LIBPATH})

    install(TARGETS ${LIB_NAME}
        LIBRARY DESTINATION share/test/lib/${PROJECT_NAME}
        ARCHIVE DESTINATION share/test/lib/${PROJECT_NAME}
        COMPONENT library)

    # For backward compatibility. fbs are not longer needed for bin generation via vrte_fs. Check if really nedeed
    # and add/remove "TOOL_CMD_OPTIONS -fbs" and adapt/remove install rule
    set(fbs_dir "${CMAKE_CURRENT_BINARY_DIR}/gen_vrte_fs/${FLATCFG_TARGET}")
    install(FILES
        ${fbs_dir}/machine/dltd_flatcfg.fbs
        ${fbs_dir}/machine/flatc/dltd_flatcfg.fbs # location if vrte_fs is used for bin gen
        ${fbs_dir}/swcl/log_flatcfg.fbs
        ${fbs_dir}/swcl/flatc/log_flatcfg.fbs # location if vrte_fs is used for bin gen
        DESTINATION tests/etc/fbs
        OPTIONAL # for backward compatibility since path slightly different when vrte_fs used for bin gen
    )
endif()
