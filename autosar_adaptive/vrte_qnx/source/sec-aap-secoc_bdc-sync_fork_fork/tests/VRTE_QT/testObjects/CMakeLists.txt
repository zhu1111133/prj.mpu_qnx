# @copyright 2022 Robert Bosch GmbH. All rights reserved.

cmake_minimum_required(VERSION 3.15)


include(vrteb_fs_cli)
set(ECUCFG_ENV_VAR "sec-aap-secoc/etc/ecu-cfg")
set(BT_CONFIG_OUTDIR "${CMAKE_SOURCE_DIR}/_build/${ECUCFG_ENV_VAR}")
set(BT_CONFIG_ARXML ${CMAKE_SOURCE_DIR}/tests/VRTE_QT/testObjects/config/manifests)
file(GLOB ARXML_FILES ${BT_CONFIG_ARXML}/*.arxml)

vrteb_generate_ecucfg(
    GENERATE_CPP TRUE
    VERBOSE    
    OUTDIR ${BT_CONFIG_OUTDIR}
    ARXML  ${ARXML_FILES}
    ECUCFG_LIB bt_config_lib_crypto
    ECUCFG_COMMAND flatbuffers
    DSL ${CRYPTO_DSLS}
    HEADER_SCHEMA "${BT_CONFIG_OUTDIR}/crypto_flatcfg.fbs"        
    BINARY_SCHEMA "${BT_CONFIG_OUTDIR}/crypto_flatcfg.fbs"
    BINARY_JSON_DATA "${BT_CONFIG_OUTDIR}/prp_class1_swcl/crypto__prp_class1_SWCL_flatcfg.json"
)

#please change the target name according to qt
add_custom_target(
    testObjectsBT ALL
    DEPENDS
    bt_config_lib_crypto
)

  

install(
    DIRECTORY ${BT_CONFIG_OUTDIR}/flatc/
    DESTINATION ${ECUCFG_ENV_VAR}
    FILES_MATCHING PATTERN "*.bin"
)




install(
    DIRECTORY ${BT_CONFIG_OUTDIR}/flatc/
    DESTINATION share/test/testObjects/config
    FILES_MATCHING PATTERN "*.bin"
)

install(
    DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/keyfiles/
    DESTINATION share/test/testObjects/keyfiles
    FILES_MATCHING PATTERN "*.bin"
)

