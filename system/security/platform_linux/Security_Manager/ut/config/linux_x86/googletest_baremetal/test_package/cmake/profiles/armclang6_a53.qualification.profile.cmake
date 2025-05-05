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
set(ldCommonFlags
    --entry=start64
    --unresolved=SendSGI
    --scatter=${CMAKE_CURRENT_SOURCE_DIR}/config/T32Simulator/armclang6/scatter_a53_sim.scat
    ${CMAKE_CURRENT_SOURCE_DIR}/config/T32Simulator/armclang6/startup_ac6_a53.a
    ${CMAKE_CURRENT_SOURCE_DIR}/config/T32Simulator/armclang6/startup_ac6_a53.o)
string(REPLACE ";"
               " "
               ldCommonFlags
               "${ldCommonFlags}")
set(CMAKE_EXE_LINKER_FLAGS
    "${ldCommonFlags}"
    CACHE STRING "" FORCE)
set(GTEST_OS_BARE_METAL True)
