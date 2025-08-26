# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

# Set install folder for component tests
set(INSTALL_FOLDER_CT "tests/VRTE_CT")

# Set install folder for component tests libs
set(INSTALL_FOLDER_CT_LIBS "_ct_libs")

# Add a custom target for building and installing CTs
add_custom_target(build_CT)
add_custom_target(install_CT
    COMMAND "${CMAKE_COMMAND}"
    --install .
    --component=VRTE_CT
    DEPENDS build_CT
)

add_subdirectory("common") # for MockPosix

add_subdirectory("apl_apw_CT")
add_subdirectory("cfgldr_CT")
add_subdirectory("em_CT")
add_subdirectory("exclt_CT")
add_subdirectory("fgctrl_CT")
add_subdirectory("fgm_CT")
add_subdirectory("ldr_CT")
add_subdirectory("mfe_CT")
add_subdirectory("processDriver_CT")
add_subdirectory("process_state_client_CT")
add_subdirectory("process_state_notifier_CT")
add_subdirectory("state_client_fgclt_CT")
add_subdirectory("ses_reporter_CT")
add_subdirectory("thclt_CT")

add_subdirectory("dummy_libraries")