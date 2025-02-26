#
# Connecting Applications to exm-aap-execution-manager CMake config
#
# Exported variables are:
# EXM_EXECUTIONCLIENT_LIB_VERSION  exm-aap-execution-manager version
# PACKAGE_VERSION_COMPATIBLE       Information if package version is compatible
 
set (PACKAGE_VERSION "")
 
# Check whether the requested PACKAGE_FIND_VERSION is compatible
if ("${PACKAGE_VERSION}" VERSION_LESS "${PACKAGE_FIND_VERSION}")
    set (PACKAGE_VERSION_COMPATIBLE FALSE)
else ()
    set (PACKAGE_VERSION_COMPATIBLE TRUE)
    if ("${PACKAGE_VERSION}" VERSION_EQUAL "${PACKAGE_FIND_VERSION}")
        set (PACKAGE_VERSION_EXACT TRUE)
    endif ()
endif ()
