#
# Connecting Applications to ARA_PHM CMake config
#
# Exported variables are:
# ARA_PHM_VERSION             VRTE release version of ara-phm libraries and binaries
# PACKAGE_VERSION_COMPATIBLE  Information if package version is compatible

set(ARA_PHM_VERSION 21.03)
set(PACKAGE_VERSION ${ARA_PHM_VERSION})

# Check whether the requested PACKAGE_FIND_VERSION is compatible
if("${PACKAGE_VERSION}" VERSION_LESS "${PACKAGE_FIND_VERSION}")
    set(PACKAGE_VERSION_COMPATIBLE FALSE)
else()
    set(PACKAGE_VERSION_COMPATIBLE TRUE)
    if("${PACKAGE_VERSION}" VERSION_EQUAL "${PACKAGE_FIND_VERSION}")
        set(PACKAGE_VERSION_EXACT TRUE)
    endif()
endif()
