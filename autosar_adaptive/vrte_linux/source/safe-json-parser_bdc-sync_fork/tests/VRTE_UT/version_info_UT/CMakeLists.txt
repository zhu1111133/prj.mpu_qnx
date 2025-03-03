# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        VersionInfo_LibrbPer_UT
    SRC
        version_info_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/versioninfo/VersionInfo_LibrbJsonParser.cpp

    TESTED_FILES
        # use of relative path because it is also relative in safe-json-parser.cmake
        ${PROJECT_SOURCE_DIR}/source/bosch/versioninfo/VersionInfo_LibrbJsonParser.cpp
)
