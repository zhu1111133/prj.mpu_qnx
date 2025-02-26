# =================================================================================
# C O P Y R I G H T
# ---------------------------------------------------------------------------------
# Copyright (c) 2024, by ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =================================================================================

include(vrteb_fs_cli)

# ara-phm_DIR needs to be set to satisfy find_package call in vrteb_generate_phm
set(ara-phm_DIR "${CMAKE_BINARY_DIR}/find_package")

set(phm_model_ftl_dir ${CMAKE_SOURCE_DIR}/studioartifacts/${ARA_VERSION}/ftls/)
set(out_dir ${PROJECT_BINARY_DIR}/phm_generated_code)
# Include static ARXML files for PHM into the list of BT ARXMLs
file(GLOB_RECURSE phm_static_input_arxml "${PROJECT_SOURCE_DIR}/studioartifacts/${ARA_VERSION}/arxml/*.arxml")
file(GLOB_RECURSE bt_framework_flatcfg_input_arxml "${PROJECT_SOURCE_DIR}/tests/framework/phmtest-plugin/model_${ARA_VERSION}/*.arxml")
list(APPEND bt_framework_flatcfg_input_arxml ${bt_framework_flatcfg_input_arxml} ${phm_static_input_arxml})

# Workaround for #68010, arxmls need to be in same base directory, therefore we copy everything to a single directory
foreach(input_file ${bt_framework_flatcfg_input_arxml})
    get_filename_component(filename ${input_file} NAME)
    configure_file(${input_file} ${out_dir}/arxml/${filename} COPYONLY)
endforeach()
# Workaround for #68010
file(GLOB_RECURSE bt_framework_flatcfg_input_arxml "${out_dir}/arxml/*.arxml")

# Generate PHM header for SCA analysis
vrteb_generate_phm(
    OUTDIR ${out_dir}
    PHM_LIB vrteb_gen_phm_header
    MANUAL_DEP
    ARXML ${bt_framework_flatcfg_input_arxml}
    FTL_PATH ${phm_model_ftl_dir}
)

# To enable SCA for the phm generated header, we need to include them in a cpp file
# The cpp file needs to be copied first out of "tests" folder so it will not be ignored by SCA
configure_file(dummy_header_include_for_sca.cpp ${out_dir}/dummy_header_include_for_sca.cpp COPYONLY)
add_library(phm_dummy_header_include_for_sca STATIC
    ${out_dir}/dummy_header_include_for_sca.cpp
    ${out_dir}/ara/phm/supervised_entities/InstanceSpecifiers/se_exm_fake_executable.cpp
    ${out_dir}/ara/phm/supervised_entities/InstanceSpecifiers/se_librb_phmtest_executable_0.cpp
    ${out_dir}/ara/phm/supervised_entities/InstanceSpecifiers/se_stm_fake_executable.cpp
    ${out_dir}/ara/phm/recovery_action/InstanceSpecifiers/sern_stm_fake_executable.cpp
)
target_include_directories(phm_dummy_header_include_for_sca PRIVATE ${out_dir})
set_source_files_properties(${out_dir}/ara/phm/supervised_entities/InstanceSpecifiers/se_exm_fake_executable.cpp PROPERTIES GENERATED 1)
set_source_files_properties(${out_dir}/ara/phm/supervised_entities/InstanceSpecifiers/se_librb_phmtest_executable_0.cpp PROPERTIES GENERATED 1)
set_source_files_properties(${out_dir}/ara/phm/supervised_entities/InstanceSpecifiers/se_stm_fake_executable.cpp PROPERTIES GENERATED 1)
set_source_files_properties(${out_dir}/ara/phm/recovery_action/InstanceSpecifiers/sern_stm_fake_executable.cpp PROPERTIES GENERATED 1)

add_dependencies(phm_dummy_header_include_for_sca vrteb_gen_phm_header)
