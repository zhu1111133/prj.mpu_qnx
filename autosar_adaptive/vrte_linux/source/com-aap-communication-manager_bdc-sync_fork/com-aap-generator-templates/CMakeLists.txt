
set(COM_FTL_DIR "${CMAKE_CURRENT_SOURCE_DIR}" CACHE INTERNAL "Path to COM FTL directory")

set(COM_FTL_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/HelperMacros.ftl"
    "${CMAKE_CURRENT_SOURCE_DIR}/ServiceCommon.ftl"
    "${CMAKE_CURRENT_SOURCE_DIR}/ServiceE2EConfig_h.ftl"
    "${CMAKE_CURRENT_SOURCE_DIR}/ServiceFactory_cpp.ftl"
    "${CMAKE_CURRENT_SOURCE_DIR}/ServiceFactory_h.ftl"
    "${CMAKE_CURRENT_SOURCE_DIR}/ServiceMapping_h.ftl"
    "${CMAKE_CURRENT_SOURCE_DIR}/ServiceProxy_cpp.ftl"
    "${CMAKE_CURRENT_SOURCE_DIR}/ServiceProxy_h.ftl"
    "${CMAKE_CURRENT_SOURCE_DIR}/ServiceS2SMapping_h.ftl"
    "${CMAKE_CURRENT_SOURCE_DIR}/ServiceS2SSerializer_h.ftl"
    "${CMAKE_CURRENT_SOURCE_DIR}/ServiceSerializer_h.ftl"
    "${CMAKE_CURRENT_SOURCE_DIR}/ServiceSkeleton_cpp.ftl"
    "${CMAKE_CURRENT_SOURCE_DIR}/ServiceSkeleton_h.ftl"
    PARENT_SCOPE
)

# Prepare configuration of VrteComApi.cmake to use either tool provided or COM's own FTL files.
# This is important to ship a version which uses tool provided FTL files on release.
if(COM_USE_CUSTOM_FTLS)
    set(COM_FTL_ARG --ftlpath ${COM_FTL_DIR} CACHE INTERNAL "The argument to include custom ftls for vrte_fs")
    # Wrapper for set command used in the exported lib
    set(COM_FTL_SET_CMD "set(COM_FTL_ARG --ftlpath \${COM_FTL_DIR})" PARENT_SCOPE)
endif()

install(
    DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} DESTINATION templates
    COMPONENT lib.dev
    FILES_MATCHING PATTERN "*.ftl"
)
