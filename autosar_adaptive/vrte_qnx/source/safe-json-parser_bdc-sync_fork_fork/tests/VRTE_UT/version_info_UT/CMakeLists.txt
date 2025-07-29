# @copyright 2021 Robert Bosch GmbH. All rights reserved.

create_ut(
    NAME
        version_info_UT
    SRC
        version_info_UT.cpp
        "${VRTE_JSON_SOURCE_DIR}/source/versioninfo/VersionInfo_LibrbJsonParser.cpp"

    TESTED_FILES
        "${VRTE_JSON_SOURCE_DIR}/source/versioninfo/VersionInfo_LibrbJsonParser.cpp"
)
