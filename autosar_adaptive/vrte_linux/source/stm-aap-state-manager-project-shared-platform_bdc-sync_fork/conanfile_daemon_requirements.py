# Module containing constants that are common for all Conan packages related to a single sw package.
# All related packages shall use the same settings and options so that the same variant data can
# be used for resolving the right variant of the package.

from conans import ConanFile

class ConanFileStm(ConanFile):
    license = "proprietary"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform"

    # Have to mention the file here otherwise the conanfile_daemon_requirements cannot be imported properly
    # in case the package is downloaded from a remote to the local cache
    exports = "conanfile_daemon_requirements.py"

    settings = "os", "arch", "compiler"

    python_requires = "vrte-conan-base/1.2.0@vrte-ci/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {"ARA_VERSION" : ["ar-21-11"] }
    default_options = {"ARA_VERSION" : "ar-21-11"}
# end of class ConanFileStm

# Define global variables for dependencies
core_types                      = "core-types/1.4.6@vrte-ci-prj4/testing"
com_communication_manager       = "com-communication-manager/7.1.1-rc.1@vrte-ci-prj4/testing"
log_framework_if                = "log-framework-if/4.0.9-rc.1@vrte-ci-prj4/testing"
log_dlt_lib                     = "log-dlt-lib/4.0.8-rc.1@vrte-ci-prj4/testing"
dia_diagnostic_manager          = "dia-diagnostic-manager/9.1.6-rc.1@vrte-ci-prj4/testing"
exm_executionclient_lib         = "exm-executionclient-lib/5.0.11-rc.1@vrte-ci-prj4/testing"
exm_stateclient_lib             = "exm-stateclient-lib/5.0.11-rc.1@vrte-ci-prj4/testing"
phm_lib                         = "phm-lib/9.0.1-rc.1@vrte-ci-prj4/testing"
phm_recovery_lib                = "phm-recovery-lib/9.0.1-rc.1@vrte-ci-prj4/testing"
stm_generic_lib                 = "stm-generic-lib/9.0.0-rc.1@vrte-ci-prj4/testing"
stm_project_if                  = "stm-project-if/7.0.2@vrte-ci-prj4/testing"
per_lib                         = "per-lib/5.3.0-rc.1@vrte-ci-prj4/testing"
execution_manager_configuration = "execution-manager-configuration/4.0.2-rc.1@vrte-ci-prj4/testing"
flatcfg_lib                     = "flatcfg-lib/4.0.4@vrte-ci-prj4/testing"
flatbuffers                     = "flatbuffers/4.0.3@vrte-ci-prj4/testing"

# Build requires
smc_generator                   = "smc-generator/4.7.5@vrte-ci/tools"
machine_manifest                = "MachineManifest/4.0.11-rc.1@vrte-ci-prj4/testing"
vrte_docs_conf                  = "vrte-docs-conf/[^1]@vrte-ci/tools"
docs_as_code_theme              = "docs_as_code_theme/[^1]@vrte-ci/tools"
googletest_vrte                 = "googletest-vrte/1.12.3@vrte-ci-prj4/testing"
log_ecucfg_adaptor              = "log-ecucfg-adaptor/3.0.6@vrte-ci-prj4/testing"

# Runtime requirements
exm_daemon            = "exm-daemon/5.0.11-rc.1@vrte-ci-prj4/testing"
phm_daemon            = "phm-daemon/9.0.1-rc.1@vrte-ci-prj4/testing"
log_dlt_daemon        = "log-dlt-daemon/4.0.8-rc.1@vrte-ci-prj4/testing"
stm_test_prp_apps     = "stm-test-prp-apps/9.0.0-rc.1@vrte-ci-prj4/testing"
flatcfg_configuration = "flatcfg-configuration/4.0.11-rc.1@vrte-ci-prj4/testing"
prp_os_addons         = "prp-os-addons/1.1.5@vrte-ci-prj4/stable"
