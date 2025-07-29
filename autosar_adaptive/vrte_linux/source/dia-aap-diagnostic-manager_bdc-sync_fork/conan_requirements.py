CONAN_USER = 'vrte-ci-prj4'

# conan base class requirement
vrte_conan_base_requirement           = f'vrte-conan-base/1.2.0@vrte-ci/tools'

# conan requirements
com_communication_manager_requirement = f'com-communication-manager/7.1.1-rc.1@{CONAN_USER}/testing'
core_types_requirement                = f'core-types/1.4.6@{CONAN_USER}/testing'
exm_executionclient_lib_requirement   = f'exm-executionclient-lib/5.0.11-rc.1@{CONAN_USER}/testing'
flatcfg_lib_requirement               = f'flatcfg-lib/4.0.4@{CONAN_USER}/testing'
log_ecucfg_adaptor_requirement        = f'log-ecucfg-adaptor/3.0.6@{CONAN_USER}/testing'
log_framework_if_requirement          = f'log-framework-if/4.0.9-rc.1@{CONAN_USER}/testing'
per_lib_requirement                   = f'per-lib/5.3.0-rc.1@{CONAN_USER}/testing'

# conan build requirements
flatbuffers_requirement               = f'flatbuffers/4.0.3@{CONAN_USER}/testing'
gitversion_dotnet_requirement         = f'gitversion-dotnet/[^5.10.0]@vrte-ci/stable'
googletest_vrte_requirement           = f'googletest-vrte/1.12.3@{CONAN_USER}/testing'
