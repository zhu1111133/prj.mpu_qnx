#######
# SPDX license identifier: MPL-2.0
#
# Copyright (C) 2018 Advanced Driver Information Technology.
#
# This file is part of GENIVI Project DLT - Diagnostic Log and Trace.
#
# This Source Code Form is subject to the terms of the
# Mozilla Public License (MPL), v. 2.0.
# If a copy of the MPL was not distributed with this file,
# You can obtain one at http://mozilla.org/MPL/2.0/.
#
# For further information see http://www.genivi.org/.
#######

if(NOT WITH_DLT_CXX11_EXT)
    message(FATAL_ERROR "DLT_QNX_SYSTEM needs the C++ features of dlt, please enable the WITH_DLT_CXX11_EXT option.")
endif()

set(dlt-qnx-system_SRCS dlt-qnx-system.c dlt-qnx-slogger2-adapter.cpp)
add_executable(dlt-qnx-system ${dlt-qnx-system_SRCS})

# WI 40941
# The compiler flags -Wconversion and -Wformat-truncation 
# are explicitly ignored for dlt-qnx-system.
# dlt-qnx-system provides system logs where the avoidance of conversions 
# and truncations would lead to unjustifiable high programming effort without the gain 
# of additional quality. 
target_compile_options(dlt-qnx-system PRIVATE -Wno-conversion)
target_compile_options(rb-dlt PRIVATE -Wno-conversion -Wno-format-truncation)

target_link_libraries(dlt-qnx-system dlt slog2parse json)

install(TARGETS dlt-qnx-system
        RUNTIME DESTINATION dev-aap-dlt/bin
        COMPONENT base)

install(FILES dlt-qnx-system.conf dlt-slog2ctxt.json
        DESTINATION dev-aap-dlt/${CONFIGURATION_FILES_DIR_CMAKE}
        COMPONENT base)
