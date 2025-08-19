#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# Disabled due to not being implemented with state machine approach at the moment.
# Details in feature #63946.

# add_plugin(
#     TARGET          rb-sm-plugin-if-ecureset-request
#     TYPE            SHARED
#     SOURCES         ecuresetrequestimpl.cpp
#                     ecuresetrequestplugin.cpp
#     LIBRARIES       dia-diagnostic-manager::rb-diag

#     FORCE_STATIC                ${BUILD_STATIC_LIBS}
#     FORCE_STATIC_LINK_TARGET    ${DAEMON_BINARY_NAME}
#     GENERATE_MAPFILE            ${GENERATE_MAPFILE}
# )
