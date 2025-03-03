# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: 06_qac_build_log_analysis.feature
# ----------------------------------------------------------------------------

Feature: Full analysis using compile_commands json

  As a sca_tools tester
  I want to create a qac project for each config key (combination of qac version, synctype and compiler)
  in order to test whether the files are correctly synced.

  Scenario Outline: create qac project with minimal set of files and no additional filtering.

    Given a clean qac project with defined configuration
    And following options to generate BUILD_LOG script
      | key                                   | value                                                                            |
      | BUILD_LOG_ARTIFACTS_PATH              | %(test_root)s/test/integration/bin/generated_build_log                           |
    And a json config for <config_key>
      | key                                   | value                                                                            |
      | QAC_PROJECT_PATH                      | %(test_root)s/test/integration/bin/%(config_key)s_build_log                      |
      | SYNC_BUILD_COMMAND                    | powershell -file .\\cmake_build.ps1 -compiler gcc -build -target all             |
      | SYNC_BUILD_LOG_FILE                   | %(test_root)s/test/integration/bin/generated_build_log/build_log.txt             |
      | QAC_SYNC_PATH_BLACKLIST               | build,test/integration,C:/TCC                                                    |
      | QAC_ANALYSIS_PATH_BLACKLIST           | build,test/integration,C:/TCC                                                    |
      | THIRDPARTY_PREFIXES                   | vfc_,daddy_,vmc_                                                                 |
    Then create, analyze and export a report for config <config_key> using full project analysis

    @2019.2 @all
    Examples: Perform a full analysis and create reports for 2019.2 version using BUILD_LOG sync type
      | config_key                    |
      | qac_gcc_build-log_helix2019.2 |

    @2021.1 @all
    Examples: Perform a full analysis and create reports for 2021.1 version using BUILD_LOG sync type
      | config_key                    |
      | qac_gcc_build-log_helix2021.1 |

    @2021.2 @all
    Examples: Perform a full analysis and create reports for 2021.2 version using BUILD_LOG sync type
      | config_key                    |
      | qac_gcc_build-log_helix2021.2 |

    @2021.3 @all
    Examples: Perform a full analysis and create reports for 2021.3 version using BUILD_LOG sync type
      | config_key                    |
      | qac_gcc_build-log_helix2021.3 |

    @2022.1 @all
    Examples: Perform a full analysis and create reports for 2022.1 version using BUILD_LOG sync type
      | config_key                    |
      | qac_gcc_build-log_helix2022.1 |

    @2022.2 @all
    Examples: Perform a full analysis and create reports for 2022.2 version using BUILD_LOG sync type
      | config_key                    |
      | qac_gcc_build-log_helix2022.2 |

    @2022.3 @all
    Examples: Perform a full analysis and create reports for 2022.3 version using BUILD_LOG sync type
      | config_key                    |
      | qac_gcc_build-log_helix2022.3 |
