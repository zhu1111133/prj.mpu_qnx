add_library(prd_xml2 INTERFACE)

message(STATUS "TARGET_ARCH:${TARGET_ARCH}")
# if target is arm, then use qnx self xml2
if (TARGET_ARCH STREQUAL "arm")
    print_env(QNX_TARGET)
    set(LIBXML2_INCLUDE_DIR ${QNX_TARGET}/usr/include/)
else()
    find_package(LibXml2 REQUIRED)
    if (LibXml2_FOUND)
        message(STATUS "FIND LIBXML:${LIBXML2_INCLUDE_DIR}")
    else()
        message(WARNING  "pls install libxml2 : apt-get install libxml2-dev")
    endif(LibXml2_FOUND)
endif()

target_link_libraries(prd_xml2 INTERFACE xml2)
target_include_directories(prd_xml2 INTERFACE ${LIBXML2_INCLUDE_DIR})

add_library(PRD::XML2 ALIAS prd_xml2)