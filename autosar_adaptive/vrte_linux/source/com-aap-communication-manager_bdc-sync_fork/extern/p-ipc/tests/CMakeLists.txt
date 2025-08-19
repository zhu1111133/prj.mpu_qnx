
include(common/cmake/Helpers.cmake)
include(common/cmake/LibraryApi.cmake)

# Workaround:
# Set CTC_HOTA_TARGET_LINK to TRUE so we don't unconditionally link against that library.
set(CTC_HOTA_TARGET_LINK TRUE)
if(PIPC_ENABLE_COVERAGE_CTC)
    find_package(CtcHotaLibrary QUIET)
    # If the package is not available and we are building locally, get it internally
    # TODO: CtcHotaLibrary_FOUND not set for some reason
    if(NOT(TARGET ctchota))
        if(NOT PIPC_ENABLE_VRTE_PIPELINE_BUILD)
            set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${PROJECT_SOURCE_DIR}/cmake")
            find_package(CtcHotaLibrary)
            if(NOT(TARGET ctchota))
                message(FATAL_ERROR "ctchota lib not available")
            endif()
        else()
            message(WARNING "ctchota lib not available")
        endif()
    endif()
    # If the target is there, remove ALL.sym when cleaning to remove symbol conflicts
    if(TARGET ctchota)
        set_property(
            TARGET ctchota
            APPEND
            PROPERTY ADDITIONAL_CLEAN_FILES ALL.sym
        )
    endif()
endif()

# Workaround: Don't warn about undefined preprocessor macros
# This is currently required as the tests are built by VRTEB with '-Wundef' and GTest bloats up the console
add_compile_options(-Wno-undef)
# Workaround: -faligned-new required for some tests. We can remove this if we replace all unique_ptr test units
# with utils::Optional classes later
add_compile_options($<$<COMPILE_LANGUAGE:CXX>:-faligned-new>)

add_subdirectory(common)

link_libraries(pipc pipc_tests_common)

# Template, only for a "HowTo" test, test itself not active
# add_subdirectory(template)
if (${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
    add_subdirectory(linux_uds)
endif()

add_subdirectory(BTs)
add_subdirectory(CTs)
add_subdirectory(pimp_multiproducer)
add_subdirectory(UTs)
