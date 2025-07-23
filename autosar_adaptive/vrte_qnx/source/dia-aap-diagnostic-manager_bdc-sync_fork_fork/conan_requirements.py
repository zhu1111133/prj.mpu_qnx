# @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

CONAN_USER = 'vrte-ci'

# conan base class requirement
vrte_conan_base_requirement           = f'vrte-conan-base/2.0.0@vrte-ci/stable'

# conan requirements
com_communication_manager_requirement = f'com-communication-manager/11.3.3@vrte-ci-prj10/stable'
core_types_requirement                = f'core-types/4.1.6@vrte-ci-prj10/stable'
exm_executionclient_lib_requirement   = f'exm-executionclient-lib/8.2.2@vrte-ci-prj10/stable'
flatcfg_lib_requirement               = f'flatcfg-lib/5.3.1@vrte-ci-prj10/stable'
log_ecucfg_adaptor_requirement        = f'log-ecucfg-adaptor/4.1.15@vrte-ci-prj10/stable'
log_framework_if_requirement          = f'log-framework-if/5.2.14@vrte-ci-prj10/stable'
per_lib_requirement                   = f'per-lib/6.4.4@vrte-ci-prj10/stable'
vrte_fs_processor_cli_requirement     = f'vrte_fs_processor_cli/10.18.5@vrte-ci/stable'

# conan build requirements
ctc_requirement                       = f'ctc/1.0.4@vrte-ci-prj10/stable'
flatbuffers_requirement               = f'flatbuffers/4.2.1@vrte-ci-prj10/stable'
gitversion_dotnet_requirement         = f'gitversion-dotnet/[^5.0.0]@vrte-ci/stable'
googletest_vrte_requirement           = f'googletest-vrte/1.12.8@vrte-ci-prj10/stable'
smc_generator_requirement             = f'smc-generator/5.1.0@vrte-ci/stable'
