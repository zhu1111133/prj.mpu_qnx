# Module containing constants that are common for all Conan packages related to a single sw package.
# All related packages shall use the same settings and options so that the same variant data can
# be used for resolving the right variant of the package.

import os
import subprocess
from conans import CMake, ConanFile

class ConanFileStm(ConanFile):
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform"

    # Have to mention the file here otherwise the conanfile_daemon_requirements cannot be imported properly
    # in case the package is downloaded from a remote to the local cache
    exports = "conanfile_daemon_requirements.py"

    settings = "os", "arch", "compiler"

    python_requires = "vrte-conan-base/1.8.1@vrte-ci/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {
        "ARA_VERSION" : ["ar-21-11"],
        "CM_ACTIVATED": ["true", "false"],
        "STM_PRODUCTION_BUILD":["true", "false"],
        "STM_SAFE_MEMORY_ALLOCATOR": ["true", "false"],
        "safety": [True, False]
        }
    default_options = {"ARA_VERSION" : "ar-21-11",
                       "CM_ACTIVATED" : "false",
                       "STM_PRODUCTION_BUILD":"false",
                       "STM_SAFE_MEMORY_ALLOCATOR":"true",
                       "safety": False}

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def _is_pipeline_build(self):
        """
        Check if the variable  environment `AZURE_DEVOPS_EXT_PAT` isn't empty.
        In that case the build environment is on Azure pipeline.
        Otherwise the build environment is locally.
        """

        return os.getenv('AZURE_DEVOPS_EXT_PAT') != None

    def _configure_cmake(self, definitions:dict={}):
        cmake = CMake(self)
        cmake.definitions.update(definitions)
        self.output.info(cmake.definitions)
        cmake.verbose = False
        cmake.configure(source_folder=os.path.dirname(__file__), build_folder=self._build_dir)
        return cmake
# end of class ConanFileStm

# Define global variables for dependencies
core_types                      = "core-types/4.1.6@vrte-ci-prj10/stable"
com_communication_manager       = "com-communication-manager/11.3.3@vrte-ci-prj10/stable"
log_framework_if                = "log-framework-if/5.2.14@vrte-ci-prj10/stable"
log_dlt_lib                     = "log-dlt-lib/5.0.20@vrte-ci-prj10/stable"
dia_diagnostic_manager          = "dia-diagnostic-manager/13.1.1@vrte-ci-prj10/stable"
exm_executionclient_lib         = "exm-executionclient-lib/8.2.2@vrte-ci-prj10/stable"
exm_stateclient_lib             = "exm-stateclient-lib/8.2.2@vrte-ci-prj10/stable"
phm_lib                         = "phm-lib/12.3.2@vrte-ci-prj10/stable"
phm_recovery_lib                = "phm-recovery-lib/12.3.2@vrte-ci-prj10/stable"
stm_project_if                  = "stm-project-if/10.0.3@vrte-ci-prj10/stable"
per_lib                         = "per-lib/6.4.4@vrte-ci-prj10/stable"
execution_manager_configuration = "execution-manager-configuration/7.1.3@vrte-ci-prj10/stable"
flatcfg_lib                     = "flatcfg-lib/5.3.1@vrte-ci-prj10/stable"
flatbuffers                     = "flatbuffers/4.2.1@vrte-ci-prj10/stable"
nm_network_manager              = "nm-network-manager/5.14.4@vrte-ci-prj10/stable"

# Build requires
smc_generator                   = "smc-generator/4.7.5@vrte-ci/tools"
machine_manifest                = "MachineManifest/4.5.19@vrte-ci-prj10/stable"
googletest_vrte                 = "googletest-vrte/1.12.8@vrte-ci-prj10/stable"
log_ecucfg_adaptor              = "log-ecucfg-adaptor/4.1.15@vrte-ci-prj10/stable"
vrte_fs_processor_cli           = "vrte_fs_processor_cli/10.18.5@vrte-ci/stable"
ctc                             = "ctc/1.0.4@vrte-ci-prj10/stable"

# Runtime requirements
exm_daemon            = "exm-daemon/8.2.2@vrte-ci-prj10/stable"
phm_daemon            = "phm-daemon/12.3.2@vrte-ci-prj10/stable"
log_dlt_daemon        = "log-dlt-daemon/5.0.20@vrte-ci-prj10/stable"
stm_test_prp_apps     = "stm-test-prp-apps/14.1.4@vrte-ci-prj10/stable"
