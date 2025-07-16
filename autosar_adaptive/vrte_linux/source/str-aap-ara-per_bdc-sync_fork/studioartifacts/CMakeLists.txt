# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# install DSL files relative to install prefix
install(
    FILES       "dsls/STR.ecucfgdsl"
    DESTINATION "${ARA_PER_INSTALL_STUDIODIR}/dsls"
    COMPONENT   ${package_name}-studioartifacts
)

# install FTL files relative to install prefix
# no FTL files current present in project - if any are added, also update cmake/in/InstallConfig.in
# install(
#     FILES       "???"
#     DESTINATION "{ARA_PER_INSTALL_STUDIODIR}/ftls"
#     COMPONENT   ${package_name}-studioartifacts
# )
