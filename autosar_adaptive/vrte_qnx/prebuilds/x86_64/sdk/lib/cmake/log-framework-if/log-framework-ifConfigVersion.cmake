#
# Connecting Applications to log-framework-if CMake config
#
# Exported variables are:
# LOG_FRAMEWORK_IF_VERSION       log-framework-if Version info
# PACKAGE_VERSION_COMPATIBLE     Information if package version is compatible
 
set (PACKAGE_VERSION "ar-21-11")
 
# Check whether the requested PACKAGE_FIND_VERSION is compatible
 
if ("${PACKAGE_VERSION}" VERSION_LESS "${PACKAGE_FIND_VERSION}")
    set (PACKAGE_VERSION_COMPATIBLE FALSE)
else ()
    set (PACKAGE_VERSION_COMPATIBLE TRUE)
    if ("${PACKAGE_VERSION}" VERSION_EQUAL "${PACKAGE_FIND_VERSION}")
        set (PACKAGE_VERSION_EXACT TRUE)
    endif ()
endif ()
