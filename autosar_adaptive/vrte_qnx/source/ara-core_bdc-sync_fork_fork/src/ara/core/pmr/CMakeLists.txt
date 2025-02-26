#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# (c) [2024-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

# source files
# this is required for compilation
target_sources(${target_name} PRIVATE
    memory_resource.cpp
    tlsf.cpp
)
