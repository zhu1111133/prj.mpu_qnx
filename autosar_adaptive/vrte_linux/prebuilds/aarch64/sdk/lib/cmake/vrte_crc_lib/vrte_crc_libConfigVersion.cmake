#
# Connecting Applications to vrte_crc_lib CMake config
#
# Exported variables are:
# VRTE_CRC_LIB_VERSION      VRTE_CRC_LIB Version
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
