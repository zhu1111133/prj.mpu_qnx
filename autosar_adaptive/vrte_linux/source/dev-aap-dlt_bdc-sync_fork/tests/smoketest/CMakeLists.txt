#######
# Dlt - Diagnostic Log and Trace
# @licence make begin@
#
# Copyright (C) 2011-2012, BMW AG - Alexander Wenzel <alexander.aw.wenzel@bmw.de>
#
# Contributions are licensed to the GENIVI Alliance under one or more
# Contribution License Agreements.
#
# This Source Code Form is subject to the terms of the
# Mozilla Public License, v. 2.0. If a  copy of the MPL was not distributed with
# this file, You can obtain one at http://mozilla.org/MPL/2.0/.
#
# @licence end@
########

if(WITH_DLT_SMOKETEST)

message( STATUS )
message( STATUS "Building smoketest for DLT logging functionality" )

set(dlt-smoketest_SRCS dlt-smoketest.c)
add_executable(dlt-smoketest ${dlt-smoketest_SRCS})
target_link_libraries(dlt-smoketest rb-dlt)
set_target_properties(dlt-smoketest PROPERTIES LINKER_LANGUAGE C)

install(TARGETS dlt-smoketest
	RUNTIME DESTINATION dev-aap-dlt/bin
	COMPONENT base)

 set(SMOKETEST_FILES_DIR "/opt/platform" )
    install(DIRECTORY ${CMAKE_SOURCE_DIR}/smoketest/ DESTINATION ${SMOKETEST_FILES_DIR} FILES_MATCHING PATTERN "*.sh" PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE  WORLD_READ WORLD_EXECUTE PATTERN "CMakeFiles" EXCLUDE )
    install(DIRECTORY ${CMAKE_SOURCE_DIR}/smoketest/ DESTINATION ${SMOKETEST_FILES_DIR} FILES_MATCHING PATTERN "*.bat" PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE  WORLD_READ WORLD_EXECUTE PATTERN "CMakeFiles" EXCLUDE )
	message(STATUS "smoke tests will be installed to ${SMOKETEST_FILES_DIR} after make install" )

message( STATUS "DLT smoketest built successfully" )
message( STATUS )

endif(WITH_DLT_SMOKETEST)


















