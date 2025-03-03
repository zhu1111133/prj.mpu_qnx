#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

set_source_files_properties(${STM_GEN_DIR}/ara/phm/recovery_action/InstanceSpecifiers/sern_rb_stm.cpp PROPERTIES GENERATED TRUE)
set_source_files_properties(${STM_GEN_DIR}/ara/phm/recovery_action/InstanceSpecifiers/sern_rb_stm.h PROPERTIES GENERATED TRUE)

# Build plugin
add_plugin(
    TARGET          rb-sm-plugin-phmrecoveryaction
    TYPE            MODULE
    SOURCES         phmrecoveryaction.cpp
                    phmrecoveryactionplugin.cpp
                    ${STM_GEN_DIR}/ara/phm/recovery_action/InstanceSpecifiers/sern_rb_stm.cpp
    LIBRARIES       phm_supervised_entity_lib
                    ara-phm-recovery-notification

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${PLUGINS_STATIC_LINK_PROXY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)
