#=============================================================================
#  C O P Y R I G H T
#-----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
#=============================================================================
# Maintainer(s): EXTERNAL Vladislav Tsendrovskii (XC-DX/ESW4)
# ----------------------------------------------------------------------------
set(ldCommonFlags ${CMAKE_CURRENT_SOURCE_DIR}/config/T32Simulator/ghs_redirect/char_io_ghs_rel.o
                  ${CMAKE_CURRENT_SOURCE_DIR}/config/T32Simulator/ghs_redirect/retarget_ghs_rel.o)
string(REPLACE ";"
               " "
               ldCommonFlags
               "${ldCommonFlags}")
set(CMAKE_EXE_LINKER_FLAGS
    "${CMAKE_CXX_FLAGS} ${ldCommonFlags}"
    CACHE STRING "" FORCE)
set(GTEST_OS_BARE_METAL True)
