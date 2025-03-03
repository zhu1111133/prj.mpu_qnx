# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: 02_qac_full_analysis.feature
# ----------------------------------------------------------------------------

Feature: Full analysis

  As a sca_tools tester
  I want to create a qac project for each config key (combination of qac version, synctype and compiler)
  in order to test whether the files are correctly synced.

  Scenario Outline: create qac project with minimal set of files and no additional filtering.

    Given a clean qac project with defined configuration
    And a json config for <config_key>
      | key                                   | value                                                                                     |
      | QAC_PROJECT_PATH                      | %(test_root)s/test/integration/bin/%(config_key)s_linux_full                              |
      | SYNC_BUILD_COMMAND                    | bash -c "./cmake_build.sh variant1 build"                                                 |
      | SYNC_BUILD_LOG_FILE                   | %(project_root)s/build/variant1_gcc_linux/compile_commands.json                           |
      | QAC_SYNC_PATH_BLACKLIST               | build,test/integration                                                                    |
      | QAC_ANALYSIS_PATH_BLACKLIST           | build,test/integration                                                                    |
      | CODEOWNERS_FILE                       | %(test_root)s/test/integration/generated_config/linux/codeowners.txt                      |
      | THIRDPARTY_PREFIXES                   | vfc_,daddy_,vmc_                                                                          |
      | LOCAL_BASELINE_PATH                   | %(project_root)s/tools/sca/baseline_variant1_gcc                                          |
      | C_FILES_ANALYZED_AS_C                 | True                                                                                      |
      | HELPER_REMOVE_FILE_LIST               | %(test_root)s/test/integration/features/qac/resources/files_to_remove_from_project.txt    |
      | HELPER_SUPPRESS_FILE_LIST_A           | %(test_root)s/test/integration/features/qac/resources/files_to_exclude_from_analysis.txt  |
      | HELPER_SUPPRESS_C_HEADER              | True                                                                                      |
    And the codeowners information
      | component              | team       |
      | **modules/core/src/al* | @test_team |
    Then create, analyze and export a report for config <config_key> using full project analysis

    @2021.1 @all
    Examples: Perform a full analysis and create reports for 2021.1 version
      | config_key                |
      | qac_gcc_json_helix2021.1  |

    @2021.2 @all
    Examples: Perform a full analysis and create reports for 2021.2 version
      | config_key                |
      | qac_gcc_json_helix2021.2  |

    @2021.3 @all
    Examples: Perform a full analysis and create reports for 2021.3 version
      | config_key                |
      | qac_gcc_json_helix2021.3  |

    @2022.1 @all
    Examples: Perform a full analysis and create reports for 2022.1 version
      | config_key                |
      | qac_gcc_json_helix2022.1 |

    @2022.2 @all
    Examples: Perform a full analysis and create reports for 2022.2 version
      | config_key                |
      | qac_gcc_json_helix2022.2 |

    @2022.3 @all
    Examples: Perform a full analysis and create reports for 2022.3 version
      | config_key                |
      | qac_gcc_json_helix2022.3 |
