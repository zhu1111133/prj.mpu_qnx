# @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

add_subdirectory(rb_diag_common)
add_subdirectory(rb_diag_eventmanagement)
add_subdirectory(rb_diag_udsservices)

target_sources(${RB_DIAG_UDSSERVICES_OBJ_LIB}
    PRIVATE
        "generic_data_element.cpp"
)
