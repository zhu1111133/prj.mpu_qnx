cmake_minimum_required(VERSION 3.15)

add_subdirectory( FVMImplStub )

set( UT_SUBDIRS "" )
set( SOURCES "" )

list(APPEND UT_SUBDIRS
    SecOCUtils_UT
    SecOCVerify_UT
    SecOCAuthenticate_UT
    SecOCMac_UT
    SecOCHelper_UT
)

if(USE_DUMMY_FVM_LIB)
    list(APPEND UT_SUBDIRS
        FVMImpl_UT
    )
endif()
	
foreach( UT_SUBDIR IN LISTS UT_SUBDIRS )
    add_subdirectory( ${UT_SUBDIR} )
endforeach()
	
if(${DO_COVERAGE} MATCHES "True")
    # Instrument the executable to get codecoverage details.
    # the CMAKE_MODULE_PATH is modified with addition to iceoryx path, so reading the cmake module path directly from cmake cache
    message(STATUS "ARA_COVERAGE_ENABLED=${ARA_COVERAGE_ENABLED}")
    #include(coverage_instrument_targets)
    set(CTC_TARGETS)

    foreach( UT_SUBDIR IN LISTS UT_SUBDIRS )
    list(APPEND CTC_TARGETS ${UT_SUBDIR})
    endforeach()

    coverage_instrument_targets(
        TARGETS "${CTC_TARGETS}"
        VERBOSE True
    )
endif()
