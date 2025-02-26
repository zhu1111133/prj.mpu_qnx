#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_subdirectory(rb_diag_common)
add_subdirectory(rb_diag_eventmanagement)
add_subdirectory(rb_diag_udsservices)

target_sources(${RB_DIAG_UDSSERVICES_OBJ_LIB}
    PRIVATE
        "generic_data_element.cpp"
)
