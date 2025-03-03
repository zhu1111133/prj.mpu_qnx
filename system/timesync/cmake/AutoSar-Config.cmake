# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************


function(link_and_include_autosar target)

        set(AUTOSAR_INCLUDE_DIR_LIST "")
        set(AUTOSAR_LIB_LIST "")
        set(AUTOSAR_LIB_DIR_LIST "")

        message(STATUS "link_and_include_autosar ${TARGET_PLATFORMS_OS}")
        # import ara::core
        find_package(log-framework-core CONFIG)

        if (log-framework-core_FOUND)
            list(APPEND AUTOSAR_INCLUDE_DIR_LIST ${CORE_TYPES_INCLUDE_DIRS})
            list(APPEND AUTOSAR_LIB_LIST ${CORE_TYPES_LIBRARIES})
            list(APPEND AUTOSAR_LIB_DIR_LIST ${CORE_TYPES_LIBRARY_DIRS})
        else()

        endif()
        # import ara::log
        find_package(log-framework-if CONFIG)

        if (log-framework-core_FOUND)
            list(APPEND AUTOSAR_INCLUDE_DIR_LIST ${LOG_FRAMEWORK_IF_INCLUDE_DIRS})
            list(APPEND AUTOSAR_LIB_LIST ${LOG_FRAMEWORK_IF_LIBRARIES})
            list(APPEND AUTOSAR_LIB_DIR_LIST ${LOG_FRAMEWORK_IF_LIBRARY_DIRS})
        else()
        endif()

        # import ara::com
        find_package(com-communication-manager CONFIG)

        if (com-communication-manager_FOUND)
            list(APPEND AUTOSAR_INCLUDE_DIR_LIST ${com-communication-manager_INCLUDE_DIRS})
            list(APPEND AUTOSAR_LIB_LIST ${com-communication-manager_LIBRARIES})
            list(APPEND AUTOSAR_LIB_DIR_LIST ${com-communication-manager_LIBRARY_DIRS})
        else()
        endif()

        # import ara::per
        # find_package(per-lib CONFIG)

        # if (per-lib_FOUND)
        #     list(APPEND AUTOSAR_INCLUDE_DIR_LIST ${PER_LIB_INCLUDE_DIRS})
        #     list(APPEND AUTOSAR_LIB_LIST ${PER_LIB_LIBRARIES})
        #     list(APPEND AUTOSAR_LIB_DIR_LIST ${PER_LIB_LIBRARY_DIRS})
        # else()
        # endif()

        list(REMOVE_DUPLICATES AUTOSAR_INCLUDE_DIR_LIST)
        list(REMOVE_DUPLICATES AUTOSAR_LIB_LIST)
        list(REMOVE_DUPLICATES AUTOSAR_LIB_DIR_LIST)

        target_include_directories(${target} PRIVATE ${AUTOSAR_INCLUDE_DIR_LIST})
        target_link_directories(${target} PRIVATE ${AUTOSAR_LIB_DIR_LIST})
        target_link_libraries(${target} PRIVATE ${AUTOSAR_LIB_LIST})
        

endfunction()

# generate_cpp_from_arxml_proxy(
#        VERBOSE
#        SOFTWARE_COMPONENT_NAME ${SOFTWARE_COMPONENT_NAME}
#        SERVICE ${SERVICE_NAME}
#        ARXML ${ARXML_FILES}
# )
function(generate_cpp_from_arxml_proxy)

    message(STATUS ">>>>>>>>>> generate_cpp_from_arxml_proxy ${ARGS_SERVICE}" )
    # 使用 cmake_parse_arguments 解析参数
    cmake_parse_arguments(ARGS
            "VERBOSE"  # 没有值的选项
            "SOFTWARE_COMPONENT_NAME"  # 单值选项
            "SERVICE;ARXML"  # 多值选项
            ${ARGN})

    set(verbose ${ARGS_VERBOSE})
    set(software_component_name ${ARGS_SOFTWARE_COMPONENT_NAME})

    set(service_fqns ${ARGS_SERVICE})
    set(arxml_files ${ARGS_ARXML})


    include(vrteb_fs_cli)
    # Generate C++ proxy via vrteb module
    vrteb_generate_comapi(
            VERBOSE
            SERVICE ${service_fqns}
            OUTDIR ${CMAKE_BINARY_DIR}/gen/
            PROXY_LIB ${software_component_name}_proxy_lib
            ARXML ${arxml_files}
    )

    # Link libraries to the target
    target_link_libraries(${software_component_name}
            PRIVATE
            ${software_component_name}_proxy_lib
    )

    target_include_directories(${software_component_name}
            PUBLIC
            ${CMAKE_BINARY_DIR}/gen/
    )
    target_compile_options(${software_component_name}_proxy_lib PRIVATE -Wno-interference-size)
endfunction()


function(generate_cpp_from_arxml_skeleton)

    message(STATUS "generate_cpp_from_arxml_skeleton ${ARGS_SERVICE}" )
    # 使用 cmake_parse_arguments 解析参数
    cmake_parse_arguments(ARGS
            "VERBOSE"  # 没有值的选项
            "SOFTWARE_COMPONENT_NAME"  # 单值选项
            "SERVICE;ARXML"  # 多值选项
            ${ARGN})

    set(verbose ${ARGS_VERBOSE})
    set(software_component_name ${ARGS_SOFTWARE_COMPONENT_NAME})

    set(service_fqns ${ARGS_SERVICE})
    set(arxml_files ${ARGS_ARXML})

    # Include the vrteb_fs_cli module
    include(vrteb_fs_cli)

    # Generate C++ proxy via vrteb module
    vrteb_generate_comapi(
            VERBOSE
            SERVICE ${service_fqns}
            OUTDIR ${CMAKE_BINARY_DIR}/gen/
            SKELETON_LIB ${software_component_name}_skeleton_lib
            ARXML ${arxml_files}
    )

    # Link libraries to the target
    target_link_libraries(${software_component_name}
            PRIVATE
            ${software_component_name}_skeleton_lib
    )
    target_include_directories(${software_component_name}
            PUBLIC
            ${CMAKE_BINARY_DIR}/gen/
    )
    target_compile_options(${software_component_name}_skeleton_lib PRIVATE -Wno-interference-size)

endfunction()


function(generate_cpp_from_arxml)

    message(STATUS "generate_cpp_from_arxml ${ARGS_SERVICE}" )
    # 使用 cmake_parse_arguments 解析参数
    cmake_parse_arguments(ARGS
            "VERBOSE"  # 没有值的选项
            "SOFTWARE_COMPONENT_NAME"  # 单值选项
            "SERVICE;ARXML"  # 多值选项
            ${ARGN})

    set(verbose ${ARGS_VERBOSE})
    set(software_component_name ${ARGS_SOFTWARE_COMPONENT_NAME})

    set(service_fqns ${ARGS_SERVICE})
    set(arxml_files ${ARGS_ARXML})

    # Include the vrteb_fs_cli module
    include(vrteb_fs_cli)

    # Generate C++ proxy via vrteb module
    vrteb_generate_comapi(
            VERBOSE
            SERVICE ${service_fqns}
            OUTDIR ${CMAKE_BINARY_DIR}/gen/
            PROXY_LIB ${software_component_name}_proxy_lib
            SKELETON_LIB ${software_component_name}_skeleton_lib
            ARXML ${arxml_files}
    )

    # Link libraries to the target
    target_link_libraries(${software_component_name}
            PRIVATE
            ${software_component_name}_proxy_lib
            ${software_component_name}_skeleton_lib
    )
    target_include_directories(${software_component_name}
            PRIVATE
            ${CMAKE_BINARY_DIR}/gen/
    )
    target_compile_options(${software_component_name}_proxy_lib PRIVATE -Wno-interference-size)
    target_compile_options(${software_component_name}_skeleton_lib PRIVATE -Wno-interference-size)
    include_directories(${CMAKE_BINARY_DIR}/gen/${software_component_name})
endfunction()


