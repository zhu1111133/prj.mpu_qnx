# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: 01_qac_create_config.feature
# ----------------------------------------------------------------------------
Feature: CONFIG

  As a sca_tools tester
  I want to create json configurations for all supported qac versions
  combined with the sync types
  and combined with different compilers
  in order to test other features of sca_tools_package.

  @all @2019.2 @2021.1 @2021.2 @2021.3 @2022.1 @2022.2 @2022.3
  Scenario: Generates configuration for combinations of qac versions with synctypes with different compilers with minimal base configuration options

    Given those helix versions and specifications
      | qac_version | coding_rules_version | component_version | rcf_file          |
      | helix2019.2 | 2.2_0373             | qacpp-4.5.0       | default-en_US.rcf |
      | helix2021.1 | 2.2_0373             | qacpp-4.8.0       | default-en_US.rcf |
      | helix2021.2 | 2.3_0373             | qacpp-5.0.0       | default-en_US.rcf |
      | helix2021.3 | 2.4                  | qacpp-5.1.0       | default-en_US.rcf |
      | helix2022.1 | 2.4                  | qacpp-5.2.0       | default-en_US.rcf |
      | helix2022.2 | 2.4                  | qacpp-5.3.0       | default-en_US.rcf |
      | helix2022.3 | 2.4                  | qacpp-5.4.0       | default-en_US.rcf |
    And these synctypes
      | key        | synctype   |
      | json       | JSON       |
      | monitor    | MONITOR    |
      # As steps_utils module are splitting configuration with '_', it's currently impossible to
      # use the synctype name "BUILD_LOG"
      | build_log  | BUILD-LOG  |
    And these options for config generation
      | key                      | value                                                                               |
      | PROJECT_ROOT             | %(project_root)s                                                                    |
      | QAC_BIN_PATH             | C:/TCC/Tools/helix_qac/%(qac_version_min)s_WIN64/common/bin                         |
      | QAC_CONFIG_PATH          | tools/sca/qac/helix_qac_config                                                      |
      | ANALYZE_PARAMS           | --file-based-analysis --force-complete --show-timings --retry 2 |
      | ACF_FILE                 | default.acf                                                                         |
      | VCF_FILE                 | prqavcs.xml                                                                         |
      | QAC_MODULES              | [%(qacpp_version)s]                                                                 |
      | USER_MESSAGES            | helix2021.2_CPP_2.4_component_path.xml                                              |
      | EXPORT_FORMATS           | all                                                                                 |
      | LICENSE_SERVERS          | [5065@rb-lic-rlm-prqa-gl.de.bosch.com,5065@rb-lic-rlm-prqa-cc.de.bosch.com]         |
      | MAXIMUM_PARALLEL_WORKERS | 4                                                                                   |
      | WITH_METRICS             | True                                                                                |
      | WITH_SUMMARY             | True                                                                                |
      | WITH_ANALYSIS            | True                                                                                |
      | USE_VSCODE_INTEGRATION   | True                                                                                |
    Then configurations are generated for those compilers
      | qac_version | compiler | cct                                             | compile_target |
      | helix2019.2 | msvc     | [MS_VC++_CL_19_x64_C++.cct,MS_VC++_CL_19_x64_C.cct] | msvc14     |
      | helix2021.1 | msvc     | [MS_VS_2015_x64_C++.cct,MS_VS_2015_x64_C.cct]   | msvc14         |
      | helix2021.2 | msvc     | [MS_VS_2015_x64_C++.cct,MS_VS_2015_x64_C.cct]   | msvc14         |
      | helix2021.3 | msvc     | [MS_VS_2015_x64_C++.cct,MS_VS_2015_x64_C.cct]   | msvc14         |
      | helix2022.1 | msvc     | [MS_VS_2015_x64_C++.cct,MS_VS_2015_x64_C.cct]   | msvc14         |
      | helix2022.2 | msvc     | [MS_VS_2015_x64_C++.cct,MS_VS_2015_x64_C.cct]   | msvc14         |
      | helix2022.3 | msvc     | [MS_VS_2015_x64_C++.cct,MS_VS_2015_x64_C.cct]   | msvc14         |
      | helix2019.2 | gcc      | [Helix_Generic_C++.cct,Helix_Generic_C.cct]     | gcc            |
      | helix2021.1 | gcc      | [Helix_Generic_C++.cct,Helix_Generic_C.cct]     | gcc            |
      | helix2021.2 | gcc      | [Helix_Generic_C++.cct,Helix_Generic_C.cct]     | gcc            |
      | helix2021.3 | gcc      | [Helix_Generic_C++.cct,Helix_Generic_C.cct]     | gcc            |
      | helix2022.1 | gcc      | [Helix_Generic_C++.cct,Helix_Generic_C.cct]     | gcc            |
      | helix2022.2 | gcc      | [Helix_Generic_C++.cct,Helix_Generic_C.cct]     | gcc            |
      | helix2022.3 | gcc      | [Helix_Generic_C++.cct,Helix_Generic_C.cct]     | gcc            |
