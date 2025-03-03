# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2023 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

add_library(psn src/ProcessDataBaseProvider.cpp src/ProcessStateNotifier.cpp)
add_library(EXM::PSN ALIAS psn)
target_link_libraries(psn
    EXM::LOG
    EXM::UTILS
    EXM_PHM::PIPC)
target_include_directories(psn PUBLIC ./inc/ ../process_state_client/inc/ ../app_launcher/inc ${CMAKE_SOURCE_DIR}/deliverables/inc/R2111)
