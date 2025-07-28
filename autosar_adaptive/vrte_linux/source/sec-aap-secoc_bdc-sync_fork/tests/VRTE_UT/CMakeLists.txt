cmake_minimum_required(VERSION 3.15)

if(${DO_COVERAGE} MATCHES "True")
    message(STATUS "DO_COVERAGE: ${DO_COVERAGE}")
    find_package(CtcHotaLibrary)
endif()

add_subdirectory( FVMImplStub )

set( UT_SUBDIRS "" )
set( SOURCES "" )

list(APPEND UT_SUBDIRS
    SecOCUtils_UT
    SecOCVerify_UT
    SecOCAuthenticate_UT
    SecOCMac_UT
    SecOCHelper_UT
    SecOCLogger_UT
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
    include(vrteb_instrument_ctc)
    set(CTC_TARGETS)

    foreach( UT_SUBDIR IN LISTS UT_SUBDIRS )
    list(APPEND CTC_TARGETS ${UT_SUBDIR})
    endforeach()

    vrteb_instrument_ctc(
        TARGETS "${CTC_TARGETS}"
        SYM "_allInOne"
        VERBOSE True
    )

endif()