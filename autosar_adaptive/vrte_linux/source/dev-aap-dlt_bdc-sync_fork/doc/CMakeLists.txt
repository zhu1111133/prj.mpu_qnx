#######
# SPDX license identifier: MPL-2.0
#
# Copyright (C) 2011-2015, BMW AG
#
# This file is part of GENIVI Project DLT - Diagnostic Log and Trace.
#
# This Source Code Form is subject to the terms of the
# Mozilla Public License (MPL), v. 2.0.
# If a copy of the MPL was not distributed with this file,
# You can obtain one at http://mozilla.org/MPL/2.0/.
#
# For further information see http://www.genivi.org/.
#######

if(WITH_DOC)
    # Markdown
    FIND_PROGRAM(RONN_TOOL
             NAMES ronn
             PATHS /bin
                   /usr/bin
                   /usr/local/bin)

    if(NOT RONN_TOOL)
        MESSAGE(FATAL_ERROR "Could not find ronn for man page generation.")
    endif(NOT RONN_TOOL)

    FIND_PROGRAM(SED_TOOL
    NAMES sed
    PATHS /bin
          /usr/bin
          /usr/local/bin)

    if(NOT SED_TOOL)
        MESSAGE(FATAL_ERROR "Could not find sed for html generation.")
    endif(NOT SED_TOOL)

    file(GLOB MD_FILES "${PROJECT_SOURCE_DIR}/doc/*.md")
    set(SED_COMMAND "-e '/^%/d';-e '/^## /{s/^## /**/\;s/$$/**/}';-e 's/^# /## /'")

    add_custom_target(generate_doc ALL)
    add_custom_command(TARGET generate_doc PRE_BUILD
        COMMAND ${SED_TOOL} ${SED_COMMAND} ${PROJECT_SOURCE_DIR}/README.md  > ${PROJECT_BINARY_DIR}/README.ronn
        COMMAND ${RONN_TOOL} -5 ${PROJECT_BINARY_DIR}/README.ronn
        COMMAND ${SED_TOOL} -i 's|\.md|\.html|g' ${PROJECT_BINARY_DIR}/README.html)

    set(RONN_VERSION_RAW_OUTPUT "")
    set(RONN_VERSION_OUTPUT "")
    execute_process(COMMAND ${RONN_TOOL} --version OUTPUT_VARIABLE RONN_VERSION_RAW_OUTPUT)
    string(LENGTH "${RONN_VERSION_RAW_OUTPUT}" version_len)
    MATH(EXPR idx_version "${version_len} - 6")
    string(SUBSTRING "${RONN_VERSION_RAW_OUTPUT}" ${idx_version} 5 RONN_VERSION_OUTPUT)
    if(${RONN_VERSION_OUTPUT} STRLESS "0.8.0")
        set(HTML_FILE_CONF "")
        foreach(FILE ${MD_FILES})
            get_filename_component(FILENAME ${FILE} NAME)
            if(${FILENAME} MATCHES ".conf")
                string(REPLACE ".conf" "_conf" TEMP_FILE ${FILENAME})
                string(REPLACE ".md" ".ronn" RONN_FILE ${TEMP_FILE})
                string(REPLACE ".md" ".html" HTML_FILE ${TEMP_FILE})
                list(APPEND HTML_FILE_CONF ${HTML_FILE})
            else()
                string(REPLACE ".md" ".ronn" RONN_FILE ${FILENAME})
                string(REPLACE ".md" ".html" HTML_FILE ${FILENAME})
            endif()
            add_custom_command(TARGET generate_doc PRE_BUILD
                COMMAND ${SED_TOOL} ${SED_COMMAND} ${FILE}  > ${PROJECT_BINARY_DIR}/doc/${RONN_FILE}
                COMMAND ${RONN_TOOL} -5 ${PROJECT_BINARY_DIR}/doc/${RONN_FILE}
                COMMAND ${SED_TOOL} -i 's|\.md|\.html|g' ${PROJECT_BINARY_DIR}/doc/${HTML_FILE})
        endforeach()

        foreach(FILE ${HTML_FILE_CONF})
            string(REPLACE "_conf" ".conf" HTML_FILE ${FILE})
            add_custom_command(TARGET generate_doc PRE_BUILD
                COMMAND mv ${PROJECT_BINARY_DIR}/doc/${FILE} ${PROJECT_BINARY_DIR}/doc/${HTML_FILE}
                COMMAND ${SED_TOOL} -i 's/_CONF/.CONF/\;s/_conf/.conf/' ${PROJECT_BINARY_DIR}/doc/${HTML_FILE})
        endforeach()
    else()
        foreach(FILE ${MD_FILES})
            get_filename_component(FILENAME ${FILE} NAME)
            string(REPLACE ".md" ".ronn" RONN_FILE ${FILENAME})
            string(REPLACE ".md" ".html" HTML_FILE ${FILENAME})
            add_custom_command(TARGET generate_doc PRE_BUILD
                COMMAND ${SED_TOOL} ${SED_COMMAND} ${FILE}  > ${PROJECT_BINARY_DIR}/doc/${RONN_FILE}
                COMMAND ${RONN_TOOL} -5 ${PROJECT_BINARY_DIR}/doc/${RONN_FILE}
                COMMAND ${SED_TOOL} -i 's|\.md|\.html|g' ${PROJECT_BINARY_DIR}/doc/${HTML_FILE})
        endforeach()
    endif()

    # Doxygen
    find_package(Doxygen REQUIRED)

    configure_file(${PROJECT_SOURCE_DIR}/doc/doxygen.cfg.cmake ${PROJECT_BINARY_DIR}/doc/doxygen.cfg @ONLY)

    add_custom_target (doc ALL
        COMMAND ${DOXYGEN_EXECUTABLE} ${PROJECT_BINARY_DIR}/doc/doxygen.cfg
        WORKING_DIRECTORY ${PROJECT_BINARY_DIR}/doc
    )

    FIND_PROGRAM(ASCIIDOC_TOOL
             NAMES asciidoc
             PATHS /bin
                   /usr/bin
                   /usr/local/bin)

    if(NOT ASCIIDOC_TOOL)
        MESSAGE(FATAL_ERROR "Could not find asciidoc for doc-manuals generation.")
    endif(NOT ASCIIDOC_TOOL)

    add_custom_target (doc-manuals ALL
        COMMAND mkdir -p ${PROJECT_BINARY_DIR}/doc/manuals
        COMMAND mkdir -p ${PROJECT_BINARY_DIR}/doc/manuals/images
        COMMAND cp -r ${PROJECT_SOURCE_DIR}/doc/images/* ${PROJECT_BINARY_DIR}/doc/manuals/images
        COMMAND ${ASCIIDOC_TOOL} -a TOC1 -o ${PROJECT_BINARY_DIR}/doc/manuals/dlt_design_specification.html ${PROJECT_SOURCE_DIR}/doc/dlt_design_specification.md
        WORKING_DIRECTORY ${PROJECT_BINARY_DIR}/doc
    )

endif(WITH_DOC)

if(WITH_MAN)
    # Compress the man pages and install to proper place
    FIND_PROGRAM(GZIP_TOOL
                 NAMES gzip
                 PATHS /bin
                       /usr/bin
                       /usr/local/bin)

    if(NOT GZIP_TOOL)
        MESSAGE(FATAL_ERROR "Could not find gzip for man page compression.")
    endif(NOT GZIP_TOOL)

    FIND_PROGRAM(RONN_TOOL
             NAMES ronn
             PATHS /bin
                   /usr/bin
                   /usr/local/bin)

    if(NOT RONN_TOOL)
        MESSAGE(FATAL_ERROR "Could not find ronn for man page generation.")
    endif(NOT RONN_TOOL)

    FIND_PROGRAM(SED_TOOL
            NAMES sed
            PATHS   /bin
                    /usr/bin
                    /usr/local/bin)

    if(NOT SED_TOOL)
        MESSAGE(FATAL_ERROR "Could not find sed for html generation.")
    endif(NOT SED_TOOL)

    set(MAN_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR})
    set(MAN_BUILD_DIR ${PROJECT_BINARY_DIR}/doc)

    file(GLOB MD_SRC "${MAN_SRC_DIR}/*.[1-8].md")

    set(MAN_BUILD_SRC "")
    set(MD_BUILD_SRC "")
    set(RONN_VERSION_RAW_OUTPUT "")
    set(RONN_VERSION_OUTPUT "")
    execute_process(COMMAND ${RONN_TOOL} --version OUTPUT_VARIABLE RONN_VERSION_RAW_OUTPUT)
    string(LENGTH "${RONN_VERSION_RAW_OUTPUT}" version_len)
    MATH(EXPR idx_version "${version_len} - 6")
    string(SUBSTRING "${RONN_VERSION_RAW_OUTPUT}" ${idx_version} 5 RONN_VERSION_OUTPUT)
    if(${RONN_VERSION_OUTPUT} STRLESS "0.8.0")
        foreach(FILE ${MD_SRC})
            get_filename_component(FILENAME ${FILE} NAME)
            if(${FILENAME} MATCHES ".conf")
                string(REPLACE ".conf" "_conf" TEMP_FILE ${FILENAME})
                string(REPLACE ".md" ".ronn" RONN_FILENAME ${TEMP_FILE})
            else()
                string(REPLACE ".md" ".ronn" RONN_FILENAME ${FILENAME})
            endif()
            string(REPLACE ".md" "" MAN_FILENAME ${FILENAME})
            list(APPEND MAN_BUILD_SRC ${MAN_BUILD_DIR}/${MAN_FILENAME})
            list(APPEND RONN_BUILD_SRC ${MAN_BUILD_DIR}/${RONN_FILENAME})
        endforeach()

        set(MAN_BUILD_GZ "")
        foreach(FILE ${MAN_BUILD_SRC})
            list(APPEND MAN_BUILD_GZ "${FILE}.gz")
        endforeach()

        add_custom_target(generate_man ALL)
        add_custom_target(rename_man ALL)
        add_custom_target(zip_man ALL)

        set(CNT "0")
        set(SED_COMMAND "-e '/^%/d';-e '/^## /{s/^## /**/\;s/$$/**/}';-e 's/^# /## /'")
        list(LENGTH MD_SRC NUMBER_OF_MAN_PAGES)
        while(CNT LESS ${NUMBER_OF_MAN_PAGES})
            list(GET MD_SRC ${CNT} SRC_MD_FILE)
            list(GET RONN_BUILD_SRC ${CNT} SRC_RONN_BUILD_FILE)
            list(GET MAN_BUILD_SRC ${CNT} BUILD_MAN_FILE)
            list(GET MAN_BUILD_GZ ${CNT} BUILD_MAN_GZ_FILE)
            add_custom_command(TARGET generate_man PRE_BUILD
                COMMAND ${SED_TOOL} ${SED_COMMAND} ${SRC_MD_FILE}  > ${SRC_RONN_BUILD_FILE}
                COMMAND ${RONN_TOOL} -r ${SRC_RONN_BUILD_FILE})

            if(${SRC_RONN_BUILD_FILE} MATCHES "_conf")
                string(REPLACE ".ronn" "" TEMP_FILE ${SRC_RONN_BUILD_FILE})
                add_custom_command(TARGET rename_man PRE_BUILD
                    COMMAND mv ${TEMP_FILE} ${BUILD_MAN_FILE}
                    COMMAND ${SED_TOOL} -i 's/_CONF/.CONF/\;s/_conf/.conf/' ${BUILD_MAN_FILE})
            endif()

            add_custom_command(TARGET zip_man PRE_BUILD
                COMMAND ${GZIP_TOOL} -c ${BUILD_MAN_FILE} > ${BUILD_MAN_GZ_FILE})

            MATH(EXPR CNT "${CNT}+1")
        endwhile()
    else()
        foreach(FILE ${MD_SRC})
            get_filename_component(FILENAME ${FILE} NAME)
            string(REPLACE ".md" "" MAN_FILENAME ${FILENAME})
            string(REPLACE ".md" ".ronn" RONN_FILENAME ${FILENAME})
            list(APPEND MAN_BUILD_SRC ${MAN_BUILD_DIR}/${MAN_FILENAME})
            list(APPEND RONN_BUILD_SRC ${MAN_BUILD_DIR}/${RONN_FILENAME})
        endforeach()
    
        set(MAN_BUILD_GZ "")
        foreach(FILE ${MAN_BUILD_SRC})
            list(APPEND MAN_BUILD_GZ "${FILE}.gz")
        endforeach()

        add_custom_target(generate_man ALL)

        set(CNT "0")
        set(SED_COMMAND "-e '/^%/d';-e '/^## /{s/^## /**/\;s/$$/**/}';-e 's/^# /## /'")
        list(LENGTH MD_SRC NUMBER_OF_MAN_PAGES)
        while(CNT LESS ${NUMBER_OF_MAN_PAGES})
            list(GET MD_SRC ${CNT} SRC_MD_FILE)
            list(GET RONN_BUILD_SRC ${CNT} SRC_RONN_BUILD_FILE)
            list(GET MAN_BUILD_SRC ${CNT} BUILD_MAN_FILE)
            list(GET MAN_BUILD_GZ ${CNT} BUILD_MAN_GZ_FILE)
            add_custom_command(TARGET generate_man PRE_BUILD
                COMMAND ${SED_TOOL} ${SED_COMMAND} ${SRC_MD_FILE}  > ${SRC_RONN_BUILD_FILE}
                COMMAND ${RONN_TOOL} -r ${SRC_RONN_BUILD_FILE}
                COMMAND ${GZIP_TOOL} -c ${BUILD_MAN_FILE} > ${BUILD_MAN_GZ_FILE})

            MATH(EXPR CNT "${CNT}+1")
        endwhile()
    endif()

    # If user has not set the base dir for man pages, use a default location
    set(MAN_INSTALL_DIR ${CMAKE_INSTALL_PREFIX}/share/man)

    set(MAN5_GZ_FILES "")
    set(MAN1_GZ_FILES "")
    foreach(FILE ${MAN_BUILD_GZ})
        if(${FILE} MATCHES "(\.1\.gz)$")
            list(APPEND MAN1_GZ_FILES ${FILE})
        elseif(${FILE} MATCHES "(\.5\.gz)$")
            list(APPEND MAN5_GZ_FILES ${FILE})
        endif()
    endforeach()

    install(FILES
        ${MAN5_GZ_FILES}
        DESTINATION ${MAN_INSTALL_DIR}/man5
    )

    install(FILES
        ${MAN1_GZ_FILES}
        DESTINATION ${MAN_INSTALL_DIR}/man1
    )
endif(WITH_MAN)