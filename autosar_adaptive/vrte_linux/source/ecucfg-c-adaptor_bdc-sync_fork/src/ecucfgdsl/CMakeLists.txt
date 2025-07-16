#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

install(FILES
        ${CMAKE_CURRENT_SOURCE_DIR}/LOG_MACHINE.ecucfgdsl
        ${CMAKE_CURRENT_SOURCE_DIR}/LOG_SWCL.ecucfgdsl
        DESTINATION ${DSL_INSTALL_DIR}
        COMPONENT library
        )
