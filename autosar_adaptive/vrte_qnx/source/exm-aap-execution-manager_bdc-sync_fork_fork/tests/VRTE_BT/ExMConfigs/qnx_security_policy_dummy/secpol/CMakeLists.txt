
# ===================================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ===================================================================================
#
#  This configuration has:
#   - the QNX security policy configuration txt
#   - the compiled QNX security policy configuration (secpol.bin)
#
# =============================================================================

install (FILES secpol.bin DESTINATION exm-aap-execution-manager/lib/qnx_security_policy_dummy/secpol/ COMPONENT VRTE_BT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

