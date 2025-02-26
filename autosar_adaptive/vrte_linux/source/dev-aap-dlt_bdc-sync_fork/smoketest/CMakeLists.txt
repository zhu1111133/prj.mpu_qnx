#######
# Dlt - Diagnostic Log and Trace
#
# Copyright (C) 2011-2019, ADIT GmbH
#
# Contributions are licensed to the GENIVI Alliance under one or more
# Contribution License Agreements.
#
# This Source Code Form is subject to the terms of the
# Mozilla Public License, v. 2.0. If a  copy of the MPL was not distributed with
# this file, You can obtain one at http://mozilla.org/MPL/2.0/.
########

if(WITH_SMOKETEST)
    set(SMOKETEST_FILES_DIR "/opt/platform" )
    install(DIRECTORY ${CMAKE_SOURCE_DIR}/smoketest/ DESTINATION ${SMOKETEST_FILES_DIR}
            FILES_MATCHING PATTERN "*.sh" PERMISSIONS OWNER_READ OWNER_WRITE
            OWNER_EXECUTE GROUP_READ GROUP_EXECUTE  WORLD_READ WORLD_EXECUTE PATTERN "CMakeFiles" EXCLUDE )

    install(FILES ${CMAKE_SOURCE_DIR}/smoketest/dlt_logstorage.conf DESTINATION ${SMOKETEST_FILES_DIR}
            PERMISSIONS OWNER_READ OWNER_WRITE GROUP_READ GROUP_WRITE WORLD_READ WORLD_WRITE )

    message(STATUS "smoke tests will be installed to ${SMOKETEST_FILES_DIR} after make install" )
endif(WITH_SMOKETEST)
