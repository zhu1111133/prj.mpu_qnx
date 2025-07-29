#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library (rb-exm-config
                src/Loader.cpp
            )

add_library (EXM::CONFIGURATION ALIAS rb-exm-config)
target_link_libraries(rb-exm-config
                        EXM::UTILS
                        EXM::LDR
                        EXM::CFGLDR
                        EXM::PSN)

target_include_directories(rb-exm-config PUBLIC ./inc/)
target_include_directories(rb-exm-config PRIVATE .)
