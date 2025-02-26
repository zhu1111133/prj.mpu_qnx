# ******************************************************************************************************************
# *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# *
# ******************************************************************************************************************

if(ARA_VERSION STREQUAL "ar-21-11")
    include(${PROJECT_SOURCE_DIR}/tests/flatcfg-generator.cmake)
endif()

# including generatation of configurations when flag GENERATE_FLATCFG_BIN_FILE is set, or creating a copy of
# configutations to build folder when flag GENERATE_FLATCFG_BIN_FILE is unset
function(deliver_cfgs_to_build_folder NAME CMAKE_CURRENT_SOURCE_DIR CMAKE_CURRENT_BINARY_DIR)
    file(GLOB ARXML_FILES ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}/*.arxml)
    if(GENERATE_FLATCFG_BIN_FILE)
        if(ARA_VERSION STREQUAL "ar-21-11")
            flatcfg_generator(
                TARGET
                    ${NAME}_config
                FC_NAME
                    LOG
                SWCL
                    swcl
                ARXML
                    ${ARXML_FILES}
                )

            target_include_directories(${NAME} PUBLIC ${flatcfg-lib_INCLUDE_DIRS})
            target_link_libraries(${NAME} PUBLIC ${flatcfg-lib_LIBRARIES})

            add_dependencies(${NAME} ${NAME}_config)    # to ensure dependencies are built before target
            if(EXISTS "${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${NAME}_config/log__swcl_flatcfg.bin")
                file(COPY ${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${NAME}_config/log__swcl_flatcfg.bin DESTINATION ${CMAKE_CURRENT_SOURCE_DIR}/etc/${ARA_VERSION}) # Copy bin back to workspace. Can be deleted when vrte_fs 3.0.0 is ready on pipeline
            endif()

        endif()
    else()
        file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${NAME}_config/)
        file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/etc/${ARA_VERSION}/log__swcl_flatcfg.bin DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${NAME}_config/ ) # Copy bin back to workspace. Can be deleted when vrte_fs 3.0.0 is ready on pipeline
    endif()
endfunction()
