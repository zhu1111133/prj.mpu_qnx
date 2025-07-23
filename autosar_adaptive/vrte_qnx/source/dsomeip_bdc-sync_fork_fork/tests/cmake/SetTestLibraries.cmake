
# Helper macro to get all lib dependencies of the given test
# and create a list of libraries they depend on
# The list will be returned via variable THIS_TEST_LIBRARIES in the parent scope
#
# TODO:
# Once the VRTE's cmake files are exported in a modernized way, this function makes more sense.
# For now it just gets all its information from pre-defined libs via EXM & ara-log.
function(set_test_libraries test_name)
    set(THIS_TEST_LIBRARIES "")
    # We want to check all executables of the test
    # For each executable we want to collect dependent libs
    # message(STATUS "DEPENDENCIES: ${dependencies}")
    get_target_property(dependencies ${test_name} MANUALLY_ADDED_DEPENDENCIES)
    foreach(dependency ${dependencies})
        get_target_property(dependency_type ${dependency} TYPE)
        if(dependency_type STREQUAL "EXECUTABLE")
            message(STATUS "EXECUTABLE: ${dependency}")
            get_target_property(interface_link_libraries ${dependency} INTERFACE_LINK_LIBRARIES)
            # message(STATUS "LIBS: ${interface_link_libraries}")
            # Each lib can either be a real target or a path to a .so file (legacy way without metadata)
            # For now we support only the legacy option, need to implement the rest later
            foreach(lib ${interface_link_libraries})
                message(STATUS "LIB: ${lib}")
                if(TARGET ${lib})
                    get_target_property(lib_type ${lib} TYPE)
                    if(lib_type STREQUAL "SHARED_LIBRARY")
                        message(FATAL_ERROR "IMPLEMENT ME: Get the path of a shared lib.")
                    endif()
                # TODO: Could this also be a .so.x?
                elseif(${lib} MATCHES "\.so$")
                    # message(STATUS "SHARED LIB: ${lib}")
                    list(APPEND THIS_TEST_LIBRARIES ${lib})
                endif()
            endforeach()
        endif()
    endforeach()
    # LEGACY WORKAROUND:
    # All dependent libraries are added without our knowledge through the conan toolchain
    # somewhere. Even if we don't use them, some need to be always available somehow.
    # As there are no real targets defined for imported libraries, transitive dependencies
    # are also not resolved properly...
    list(APPEND THIS_TEST_LIBRARIES ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES})
    list(APPEND THIS_TEST_LIBRARIES ${LOG_FRAMEWORK_IF_LIBRARIES})
    # message(STATUS "EXM LIBS ADDED: ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}")
    get_target_property(tmp someip_log INTERFACE_LINK_LIBRARIES)
    message(STATUS "someip_log INTERFACE LINK LIBS: ${tmp}")
    # Postprocessing of all collected lib files:
    # - Remove duplicates
    # - Build the required json string to include it the test json file
    list(REMOVE_DUPLICATES THIS_TEST_LIBRARIES)
    # message(STATUS "COLLECTED LIBS: ${THIS_TEST_LIBRARIES}")
    list(TRANSFORM THIS_TEST_LIBRARIES PREPEND "                {\"srcPath\": \"")
    list(TRANSFORM THIS_TEST_LIBRARIES APPEND "\", \"tgtPath\": \"/opt/vrte/lib\"}")
    list(JOIN THIS_TEST_LIBRARIES ",\n" THIS_TEST_LIBRARIES)
    # message(STATUS "COLLECTED LIBS STRING: ${THIS_TEST_LIBRARIES}")
    set(THIS_TEST_LIBRARIES ${THIS_TEST_LIBRARIES} PARENT_SCOPE)
endfunction()
