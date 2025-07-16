cmake_minimum_required(VERSION 3.15)

if(${DO_COVERAGE} MATCHES "True")
    message(STATUS "DO_COVERAGE: ${DO_COVERAGE}")
    find_package(Coverage)
endif()

set( UT_SUBDIRS "" )

list(APPEND UT_SUBDIRS
    iam_UT
    grantstore_UT
    grantRequestPIPC_UT
    GrantParserPIPC_UT
    GrantParserSomeIP_UT
    IamFlatcfgReader_UT
    grantCOMSomeIP_UT
    grantCOMPIPC_UT
    grantRequestSomeIP_UT
    IamLogger_UT
    iamerror_UT
    FlatCfgUtils_UT
)

foreach( UT_SUBDIR IN LISTS UT_SUBDIRS )
    add_subdirectory( ${UT_SUBDIR} )
endforeach()


	
if(${DO_COVERAGE} MATCHES "True")
    #For easier debugging add a status message if coverage is enabled
    message(STATUS "ARA_COVERAGE_ENABLED=${ARA_COVERAGE_ENABLED}")
    # Instrument the executable to get codecoverage details.
    # the CMAKE_MODULE_PATH is modified with addition to iceoryx path, so reading the cmake module path directly from cmake cache
    set(CTC_TARGETS)

    foreach( UT_SUBDIR IN LISTS UT_SUBDIRS )
    list(APPEND CTC_TARGETS ${UT_SUBDIR})
    endforeach()

    coverage_instrument_targets(
        TARGETS "${CTC_TARGETS}"
        VERBOSE True
    )

endif()
