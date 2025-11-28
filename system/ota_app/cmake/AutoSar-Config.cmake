# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************
# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

set(UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR ${PROJ_ROOT}/src/app/arxml/ar-21-11)
message(STATUS "------------use the arxml in the project folder : UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR=${UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR} ---------------")

set(UCM_VPKGMANAGER_INTERFACES_ARXML "${UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR}/ucm-vpkgmanager.arxml")
set(UCM_VDA_INTERFACES_ARXML "${UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR}/sample_ucm_vehicledriver-instance.arxml")
set(UCM_VSM_INTERFACES_ARXML "${UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR}/sample_ucm_vehiclestatemgr-instance.arxml")
set(UCM_PKGMANAGER_ARA_INTERFACES_ARXML "${UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR}/ucm-pkgmanager.arxml")

function(link_and_include_autosar target)

        set(AUTOSAR_INCLUDE_DIR_LIST "")
        set(AUTOSAR_LIB_LIST "")
        set(AUTOSAR_LIB_DIR_LIST "")

        message(STATUS "link_and_include_autosar ${TARGET_PLATFORMS_OS}")
        # import ara::core
        find_package(log-framework-core CONFIG REQUIRED)
        list(APPEND AUTOSAR_INCLUDE_DIR_LIST ${CORE_TYPES_INCLUDE_DIRS})
        list(APPEND AUTOSAR_LIB_LIST ${CORE_TYPES_LIBRARIES})
        list(APPEND AUTOSAR_LIB_DIR_LIST ${CORE_TYPES_LIBRARY_DIRS})


        # import ara::log
        find_package(log-framework-if CONFIG REQUIRED)
        list(APPEND AUTOSAR_INCLUDE_DIR_LIST ${LOG_FRAMEWORK_IF_INCLUDE_DIRS})
        list(APPEND AUTOSAR_LIB_LIST ${LOG_FRAMEWORK_IF_LIBRARIES})
        list(APPEND AUTOSAR_LIB_DIR_LIST ${LOG_FRAMEWORK_IF_LIBRARY_DIRS})


        # import ara::com
        find_package(com-communication-manager REQUIRED)
        list(APPEND AUTOSAR_INCLUDE_DIR_LIST ${com-communication-manager_INCLUDE_DIRS})
        list(APPEND AUTOSAR_LIB_LIST ${com-communication-manager_LIBRARIES})
        list(APPEND AUTOSAR_LIB_DIR_LIST ${com-communication-manager_LIBRARY_DIRS})


        # import ara::per
#        find_package(per-lib CONFIG REQUIRED)
#        list(APPEND AUTOSAR_INCLUDE_DIR_LIST ${PER_LIB_INCLUDE_DIRS})
#        list(APPEND AUTOSAR_LIB_LIST ${PER_LIB_LIBRARIES})
#        list(APPEND AUTOSAR_LIB_DIR_LIST ${PER_LIB_LIBRARY_DIRS})
  

        # import ara::exec
        find_package(exm-executionclient-lib CONFIG REQUIRED)
        list(APPEND AUTOSAR_INCLUDE_DIR_LIST ${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS})
        list(APPEND AUTOSAR_LIB_LIST ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES})
        list(APPEND AUTOSAR_LIB_DIR_LIST ${EXM_EXECUTIONCLIENT_LIB_LIBRARY_DIRS})
  
        # import crypto
        find_package(crypto CONFIG REQUIRED)
        list(APPEND AUTOSAR_INCLUDE_DIR_LIST $${crypto_INCLUDE_DIRS})
        list(APPEND AUTOSAR_LIB_LIST ${crypto_LIBRARIES})
        list(APPEND AUTOSAR_LIB_DIR_LIST ${crypto_LIBRARY_DIR})

        # import diag
        find_package(dia-diagnostic-manager CONFIG REQUIRED)

        list(APPEND AUTOSAR_INCLUDE_DIR_LIST dia-diagnostic-manager::rb-diag)
        list(APPEND AUTOSAR_LIB_LIST dia-diagnostic-manager::rb-diag)
        list(APPEND AUTOSAR_LIB_DIR_LIST dia-diagnostic-manager::rb-diag)

        list(REMOVE_DUPLICATES AUTOSAR_INCLUDE_DIR_LIST)
        list(REMOVE_DUPLICATES AUTOSAR_LIB_LIST)
        list(REMOVE_DUPLICATES AUTOSAR_LIB_DIR_LIST)

        target_include_directories(${target} PRIVATE ${AUTOSAR_INCLUDE_DIR_LIST})
        target_link_directories(${target} PRIVATE ${AUTOSAR_LIB_DIR_LIST})
        target_link_libraries(${target} PRIVATE ${AUTOSAR_LIB_LIST})
        

endfunction()



function (vrteb_generate_comapi_ota)
    cmake_parse_arguments(ARGS
        "VERBOSE;MANUAL_DEP;FLATTEN_NAMESPACE;SCHEMA_VALIDATION;DISABLE_ADD_STDTYPES"
        "OUTDIR;PROXY_LIB;SKELETON_LIB;ALL_LIB;FTL_PATH;LIB_TYPE"
        "SERVICE;ARXML;ADD_BOOST_COMP;OTHER_TOOL_OPTIONS;TOOL_OPTIONS;TOOL_CMD_OPTIONS;PROXY_INCLUDES;SKELETON_INCLUDES"
        ${ARGN})
        
    # The FLATTEN_NAMESPACE is there for backward compatibility    
        
    set(verbose ${ARGS_VERBOSE})
    set(manual_dep ${ARGS_MANUAL_DEP})    
    set(schema_validation ${ARGS_SCHEMA_VALIDATION})    
    set(baseoutputdir ${ARGS_OUTDIR})
    set(all_gen_lib_name ${ARGS_ALL_LIB})
    set(serviceFQNs ${ARGS_SERVICE})
    set(proxy_lib_name ${ARGS_PROXY_LIB})
    set(skeleton_lib_name ${ARGS_SKELETON_LIB})
    set(arxml_files ${ARGS_ARXML})
    set(add_boost_comp ${ARGS_ADD_BOOST_COMP})
    set(other_options ${ARGS_OTHER_TOOL_OPTIONS})
    set(disable_add_stdtypes ${ARGS_DISABLE_ADD_STDTYPES})
    set(ftl_path ${ARGS_FTL_PATH})
    set(lib_type ${ARGS_LIB_TYPE})
    set(tool_options ${ARGS_TOOL_OPTIONS})
    set(tool_cmd_options ${ARGS_TOOL_CMD_OPTIONS})
    set(proxy_includes ${ARGS_PROXY_INCLUDES})
    set(skeleton_includes ${ARGS_SKELETON_INCLUDES})
                
    # print the given arguments in verbose mode
    if(${verbose})
        message(STATUS "vrteb_generate_comapi called with the following parameters:")
        message(STATUS "    services=${serviceFQNs}")
        message(STATUS "    outputdir=${baseoutputdir}")
        message(STATUS "    proxy_lib_name=${proxy_lib_name}")
        message(STATUS "    skeleton_lib_name=${skeleton_lib_name}")
        message(STATUS "    all_gen_lib_name=${all_gen_lib_name}")  
        message(STATUS "    arxml_files=${arxml_files}")
        message(STATUS "    manual_dep=${manual_dep}")
        message(STATUS "    schema_validation=${schema_validation}")
        message(STATUS "    other_options=${other_options}")
        message(STATUS "    add_boost_comp=${add_boost_comp}")
        message(STATUS "    disable_add_stdtypes=${disable_add_stdtypes}")
        message(STATUS "    ftl_path=${ftl_path}")
        message(STATUS "    lib_type=${lib_type}")
        message(STATUS "    tool_options=${tool_options}")
        message(STATUS "    tool_cmd_options=${tool_cmd_options}")
        message(STATUS "    proxy_includes=${proxy_includes}")
        message(STATUS "    skeleton_includes=${skeleton_includes}")
    endif(${verbose})   
        
                
    ### validate the arguments given by the client ###
    
    set(argumentsValid TRUE)
    if(NOT DEFINED serviceFQNs)
       message(WARNING "SERVICE needs to be specified when invoking 'vrteb_generate_comapi'")
       set(argumentsValid FALSE)
    endif(NOT DEFINED serviceFQNs)
    
    if(NOT DEFINED arxml_files)
       message(WARNING "ARXML needs to be specified when invoking 'vrteb_generate_comapi'")
       set(argumentsValid FALSE)
    endif(NOT DEFINED arxml_files)
    
    if(NOT DEFINED baseoutputdir)
       message(WARNING "OUTDIR needs to be specified when invoking 'vrteb_generate_comapi'")
       set(argumentsValid FALSE)
    endif(NOT DEFINED baseoutputdir)
    
    if(NOT ${argumentsValid})
       message(FATAL_ERROR "Aborting configuration due to invalid parameters for vrteb_generate_comapi")
    endif(NOT ${argumentsValid})
    # validation end    
    
    # The number of interface
    list(LENGTH serviceFQNs numInterfaces)  


    
        
    #Get the names of the components/services and also the relative directories paths for the outpout
    vrteb_rb_get_service_names_from_fqn(FQN ${serviceFQNs} RESULT componentNames)      
    vrteb_rb_get_output_dir_from_services_fqn(FQN ${serviceFQNs} RESULT subPaths)
        
    # validate return values of function calls
    list(LENGTH componentNames lengthComponentNames)
    list(LENGTH subPaths lengthSubPaths)
    if(NOT(numInterfaces EQUAL lengthComponentNames AND numInterfaces EQUAL lengthSubPaths))
        message(FATAL_ERROR "Equal number of elements expected for internal component names and sub paths")
        set(argumentsValid FALSE)
    endif(NOT(numInterfaces EQUAL lengthComponentNames AND numInterfaces EQUAL lengthSubPaths))
        
    
    #############################################
    # Determine ps paths
    #############################################
        
    # Determine the relative output paths for each proxy and skeleton to be generated
    
    set(count ${numInterfaces}) 
    math(EXPR count "${count}-1")
    foreach(i RANGE ${count})
        list(GET subPaths ${i} subPathTemp)
        list(GET componentNames ${i} componentNameTemp)
        
        set(outputDirTemp ${baseoutputdir}/${subPathTemp})
        
        set(sTempPath ${outputDirTemp}/${componentNameTemp}_skeleton.cpp)
        set(pTempPath ${outputDirTemp}/${componentNameTemp}_proxy.cpp)
        set(fTempPath ${outputDirTemp}/${componentNameTemp}_factory.cpp)
                
        list(APPEND outputDirs ${outputDirTemp})
        list(APPEND skeletonPaths ${sTempPath})
        list(APPEND proxyPaths ${pTempPath})
        list(APPEND factoryPaths ${fTempPath})

        list(APPEND outputFiles ${sTempPath} ${pTempPath} ${factoryPaths})
       
    endforeach()
        
    # Print files expected to be generated in verbose mode
    if(${verbose}) 
        message(STATUS "Files expected to be generated by vrteb_generate_comapi")
        message(STATUS "    outputFiles=${outputFiles}")
    endif(${verbose})
   
    #############################################
    # Add Dependencies
    #############################################
   
    ### Using com-communication-managerConfig.cmake module from midddleware sdks to handle all dependencies for the proxy-/skeleton generator
    if(NOT ${manual_dep})    
       find_package(com-communication-manager REQUIRED)      
    endif()    
   
    ### Add Dependencies - end ###          
    
   # Set the comapi generation templates which are part of SDK as default
   if(NOT DEFINED ftl_path)
        set(ftl_path ${com-communication-manager_FTL_DIR})
   endif()   
   
   #set the default lib type as OBJECT type
   if(DEFINED lib_type)
        string(TOUPPER ${lib_type} ulib_type)
   else()
        set(ulib_type "OBJECT")
   endif()
         
    if(${verbose}) 
        message(STATUS "Generate the options file for the call of the proxy skeleton generator")
        message(STATUS "Parameter CMAKE_CURRENT_BINARY_DIR --- ${CMAKE_CURRENT_BINARY_DIR}")
    endif(${verbose})


    # Create a reproducable unique hash for the target name and intermidate files. 
    # Using the proxy and skeleton lib names in order to support multiple calls with same services
    string(SHA256 hash "${proxy_lib_name}${skeleton_lib_name}")    
    set(targetHashSig ${hash})


    #############################################
    # Name mapping
    #############################################
    
    # For the internal target a name is required. The name must be unique but reproducable for the same input. 
    # Therefore, create a name that is a hash over the given names of the libraries. To have a better readable name
    # that will show up, map the hash name to a better readable name. To keep the mapping constant, store it in
    # a cache file. Calling the function twice with the same library names will create the same hash name that is
    # mapped on the same readable name.
    
    
    set(VRTEB_PS_NAME_CACHE ${CMAKE_BINARY_DIR}/vrte_fs_targetname.cache)

    # Read target name from cache
    set(createTargetName true)
    if(EXISTS ${VRTEB_PS_NAME_CACHE})
        
        # Read the entry for the hash
        file(READ ${VRTEB_PS_NAME_CACHE} psNameCacheContent) 
        string(REGEX MATCH "${targetHashSig}:([^\n]*)" temp "${psNameCacheContent}")
        set(targetNameTemp "${CMAKE_MATCH_1}")
    
        # If an entry has been found use the same name
        if(targetNameTemp) 
            set(createTargetName false)
            set(genTargetName ${targetNameTemp})
           
            if(${verbose}) 
                message(STATUS "Using ps name from cache: ${targetNameTemp}")  
            endif()                  
        endif()
 
    endif()

    # Create target name and update cache if no name mapping is existing. For a unique name just use a count
    if(createTargetName)
       
        get_property(psTargetCountInternal GLOBAL PROPERTY "VRTEB_INTERNAL_PS_TARGET_COUNT")
    
        if(${verbose}) 
            message(STATUS "Creating name for ps target using count:${psTargetCountInternal}")  
        endif()  
    
        # Increment global count
        if(psTargetCountInternal)
            math(EXPR psTargetCountInternal "${psTargetCountInternal}+1") 
        # Init global count
        else()     
            set(psTargetCountInternal "1")
        endif()
    
        # Update count
        set_property(GLOBAL PROPERTY "VRTEB_INTERNAL_PS_TARGET_COUNT" "${psTargetCountInternal}")
      
        # The target name
        set(genTargetName "proxy_skeleton_gen_${psTargetCountInternal}")
        
        # Store the name mapping
        file(APPEND ${VRTEB_PS_NAME_CACHE} "${targetHashSig}:${genTargetName}\n")
    
    endif()

    if(${verbose}) 
        message(STATUS "Generated ps target name: ${genTargetName}")  
    endif()


    #############################################
    # Create target
    #############################################
    
    # Checks whether the custom target already exists or not, so that vrteb_fs_cli can be called multiple times with 
    # the same library names  
    if(NOT TARGET ${genTargetName})
    
        set(paramFile ${CMAKE_CURRENT_BINARY_DIR}/vbtemp/opt_${genTargetName})
 
        if(${verbose}) 
            message(STATUS "Parameter File                     --- ${CMAKE_CURRENT_BINARY_DIR}/${paramFile}")
        endif(${verbose})
        
        
        # Create the options file for vrte_fs generation
        vrteb_rb_generate_options_file(OUTDIR ${baseoutputdir} 
                                       OUTFILE ${paramFile} 
                                       COMMAND "comapi" 
                                       ARXML ${arxml_files} 
                                       SCHEMA ${schema_validation} 
                                       DISABLE_STDTYPES ${disable_add_stdtypes}
                                       FTL_PATH ${ftl_path} 
                                       OTHER_TOOL_OPTIONS ${other_options}
                                       TOOL_OPTIONS ${tool_options}
                                       TOOL_CMD_OPTIONS ${tool_cmd_options}
                                       )
        
           
        # add the command to the build system
        set(VRTE_FS_EXE_COMMAND "${VRTE_FS_PROCESSOR_CLI_EXE}" "@${paramFile}")
        


        # Using 2 stamps will ensure that if gen folder is checked in(without _build) on a first build the ps will be 
        # regenerated and if gen folder isn't checked in it will be generated.
        # - Stamp in _build will ensure that if _build isn't present the ps will be generated (indipendent if gen exists)
        # - Stamp in gen will ensure that if only gen is deleted and not _build the ps will be regenerated. As stamp a 
        #   generated source file is used to avoid any further temp file in gen.
        # 
        set(vrteFsStampBuild ${CMAKE_CURRENT_BINARY_DIR}/vbtemp/${genTargetName}.stamp)
        list(GET outputFiles 0 vrteFsStampGen)

        # Each byproduct file will be marked with the GENERATED source file property automatically.
        add_custom_command(
            OUTPUT ${vrteFsStampBuild} ${vrteFsStampGen}    
            # skip the proxy generation
            COMMAND ${CMAKE_COMMAND} -DNAME_TOOL="vrte_fs_processor_cli" -DCONTINUE_ON_ERROR="${VRTEB_CONTINUE_ON_ERROR}" -P "${VRTEB_FS_CLI_HOME}/../scripts/vrteb_exec_tool.cmake" "${VRTE_FS_EXE_COMMAND}" 
            COMMAND ${CMAKE_COMMAND} -E touch ${vrteFsStampBuild}
            COMMAND ${CMAKE_COMMAND} -E touch ${vrteFsStampGen}
            DEPENDS ${arxml_files}
            BYPRODUCTS ${outputFiles}
            COMMENT "Starting proxy skeleton generation"
            VERBATIM      
         )   
         
         # Extra target to avoid multiple execution of vrte_fs in multithread case
         add_custom_target(${genTargetName} 
            DEPENDS ${vrteFsStampBuild} ${vrteFsStampGen}
            COMMENT "Create proxy skeletons if required"
         )  
             
        ### Add proxy-/skeleton targets ###
            
        # Add targets to be referenced by clients these targets are libraries of type OBJECT, thus, no real library file 
        # will be generated. The libraries simply represent a group of object files and their dependencies required for 
        # compilation targets are only added, if names are specified by the client.
        # The generated proxy-/skeletons have includes in the form A/B/C/<name>_proxy.h 
        # Thefore, the ouput root directory needs to be added to resolve these includes.
         
        if(DEFINED proxy_lib_name)
           add_library(${proxy_lib_name} ${ulib_type} ${proxyPaths} ${factoryPaths})
           target_link_libraries(${proxy_lib_name}
             PUBLIC  
                 ${com-communication-manager_LIBRARIES}
             )
           target_include_directories(${proxy_lib_name} 
             PUBLIC 
                 ${baseoutputdir}
                 ${com-communication-manager_INCLUDE_DIRS}
                 ${proxy_includes}
             )
           target_link_directories(${proxy_lib_name} 
             PUBLIC 
                 ${com-communication-manager_LIBRARY_DIRS}
           )
     
           add_dependencies(${proxy_lib_name} ${genTargetName}) 
        endif(DEFINED proxy_lib_name)
         
        if(DEFINED skeleton_lib_name)
           add_library(${skeleton_lib_name} ${ulib_type} ${skeletonPaths} ${factoryPaths})
           target_link_libraries(${skeleton_lib_name}
             PUBLIC     
                 ${com-communication-manager_LIBRARIES}
           )
           target_include_directories(${skeleton_lib_name} 
             PUBLIC 
                 ${baseoutputdir}
                 ${com-communication-manager_INCLUDE_DIRS}
                 ${skeleton_includes}
           )
           target_link_directories(${skeleton_lib_name} 
             PUBLIC 
                 ${com-communication-manager_LIBRARY_DIRS}
           )
           
           add_dependencies(${skeleton_lib_name} ${genTargetName})
        endif(DEFINED skeleton_lib_name) 
        
        if(DEFINED all_gen_lib_name)
           add_library(${all_gen_lib_name} ${ulib_type} ${skeletonPaths} ${proxyPaths} ${factoryPaths})
           target_link_libraries(${all_gen_lib_name} 
             PUBLIC 
                 ${com-communication-manager_LIBRARIES}
           )
           target_include_directories(${all_gen_lib_name} 
             PUBLIC 
                 ${baseoutputdir}
                 ${com-communication-manager_INCLUDE_DIRS}
                 ${proxy_includes}
                 ${skeleton_includes}
           )
           target_link_directories(${all_gen_lib_name} 
             PUBLIC 
                 ${com-communication-manager_LIBRARY_DIRS}
           )

           add_dependencies(${all_gen_lib_name} ${genTargetName})
        endif(DEFINED all_gen_lib_name)
         
        if(${verbose}) 
            message(STATUS "Adding include directory for proxy-/skeleton headers:'${vrteFsOutputDir}'")
        endif(${verbose})
       
    else()
        message(WARNING "'Skipping proxy/skeleton generation since an internal target for the input parameters already exists. Use different names for the proxy/skeleton libs to create new internal target.'")
    endif(NOT TARGET ${genTargetName})
    
endfunction (vrteb_generate_comapi)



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

    message("${Green}-- find package ucm-vpkgmanager -- ")

    include(vrteb_fs_cli)
    # Generate C++ proxy via vrteb module
    #vrteb_generate_comapi_ota(
    vrteb_generate_comapi(
            VERBOSE
            SERVICE ${service_fqns}
            OUTDIR ${CMAKE_BINARY_DIR}/gen/
            PROXY_LIB ${software_component_name}_proxy_lib
            ARXML ${arxml_files}
            FTL_PATH ${VRTE_SDK_ROOT}/templates/com-aap-generator-templates
    )
    message("${Green}-- Proxy/Skeleton Generation -- ")
    message("Command: ${VRTE_FS_PROCESSOR_CLI_EXE} -b ${UCMMREQ_INTERFACES_CONFIG_DIR} -fp **.arxml comapi -a  -o ${CMAKE_BINARY_DIR}/gen ${ColourReset}")

    # Link libraries to the target
    target_link_libraries(${software_component_name}
            PRIVATE
            ${software_component_name}_proxy_lib
    )

    target_include_directories(${software_component_name}
            PUBLIC
            ${CMAKE_BINARY_DIR}/gen/
    )

    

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
    #vrteb_generate_comapi_ota(
    vrteb_generate_comapi(
            VERBOSE
            SERVICE ${service_fqns}
            OUTDIR ${CMAKE_BINARY_DIR}/gen/
            SKELETON_LIB ${software_component_name}_skeleton_lib
            ARXML ${arxml_files}
            FTL_PATH ${VRTE_SDK_ROOT}/templates/com-aap-generator-templates
    )
    #target_compile_options(${software_component_name}_skeleton_lib PRIVATE -Wno-interference-size)

    # Link libraries to the target
    target_link_libraries(${software_component_name}
            PRIVATE
            ${software_component_name}_skeleton_lib
    )
    target_include_directories(${software_component_name}
            PUBLIC
            ${CMAKE_BINARY_DIR}/gen/
    )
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
    target_compile_options(${software_component_name}_skeleton_lib PRIVATE -Wno-interference-size)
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
    include_directories(${CMAKE_BINARY_DIR}/gen/${software_component_name})
endfunction()
