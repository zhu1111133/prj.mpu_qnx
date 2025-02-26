#
# Connecting Applications to ProcessDataBaseClient and ProcessStateClient CMake config
#
# Exported variables are:
# EXM_PROCESSSTATE_CLIENT_LIB_VERSION   ProcessDataBaseClient and ProcessStateClient library version
# PACKAGE_VERSION_COMPATIBLE    Information if package version is compatible
 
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
