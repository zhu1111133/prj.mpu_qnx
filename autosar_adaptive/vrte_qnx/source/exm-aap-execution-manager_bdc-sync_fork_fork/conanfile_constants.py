# Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
SETTINGS = "os", "arch", "compiler"
# generators maintained in base class

OPTIONS = {
    "ARA_VERSION" : ["ar-21-11"],
    "LOGGER_TYPE" : ["ARALOG", "PRINTF", "SLOGGER", "LOG_STD_OUT_STREAM"],  # based on deliverables/src/CMakeLists.txt
    "EXM_BUILD_SCOPE" : ["executionclient", "daemon", "stateclient", "processstateclient", "ALL"],  # based on deliverables/src/CMakeLists.txt
    "CONFIG_TYPE" : ["MANUAL", "FLATBUFFER"], # based on deliverables/src/CMakeLists.txt
    "safety": [True, False]
}

# Conan channel
CONAN_USER = "vrte-ci"

# Vrte base logic
PYTHON_REQUIRES = f"vrte-conan-base/2.0.0@{CONAN_USER}/stable"
PYTHON_REQUIRES_EXTEND = "vrte-conan-base.VRTEBase"

REVISION = "auto"
AUTHOR = "EXM"
LICENSE = "scancode-proprietary-license"
URL = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-ExecutionManagement/_git/exm-aap-execution-manager"


# Define global variables for dependencies
# For details of the build order, see the following URL:
# https://dev.azure.com/bosch-denso-common/VRTE-Configuration/_wiki/wikis/VRTE-Configuration.wiki/8165/daily-update

## Build order level 1
core_types                  = f"core-types/4.1.6@vrte-ci-prj10/stable"
safe_json_parser            = f"safe-json-parser-lib/2.4.4@vrte-ci-prj10/stable"
pipc                        = f"pipc-sa/3.4.3@vrte-ci-prj10/stable"
log_dlt_lib                 = f"log-dlt-lib/5.0.20@vrte-ci-prj10/stable"

## Build order level 2
flatcfg_lib                 = f"flatcfg-lib/5.3.1@vrte-ci-prj10/stable"
ucms_ipc                    = f"ucms-ipc/4.7.2@vrte-ci-prj10/stable"

# The ExecutionClient library should not be used by the EXM multi-package repository. The local code should be used instead.
# exm_executionclient_lib     = f"exm-executionclient-lib/[^4.0.0]@{CONAN_USER}/stable"

## Build order level 3
log_cfg_adaptor             = "log-ecucfg-adaptor/4.1.15@vrte-ci-prj10/stable"

## Build order level 4
log_dlt_daemon              = "log-dlt-daemon/5.0.20@vrte-ci-prj10/stable"

## Build order level 5
log_framework_if            = "log-framework-if/5.2.14@vrte-ci-prj10/stable"

## Build order level 6
# The StateClient library should not be used by the EXM multi-package repository. The local code should be used instead.
# exm_stateclient_lib         = f"exm-stateclient-lib/[^4.0.0]@{CONAN_USER}/stable"
phm_lib                     = f"phm-lib/12.3.2@vrte-ci-prj10/stable"

# Build requires
googletest_vrte             = f"googletest-vrte/1.12.8@vrte-ci-prj10/stable"
flatbuffers                 = f"flatbuffers/4.2.1@vrte-ci-prj10/stable"
prp_os_addons               = f"prp-os-addons/1.1.17@vrte-ci-prj10/stable"
vrte_fs_processor_cli       = f"vrte_fs_processor_cli/10.18.5@vrte-ci/stable"
ctc                         = f"ctc/1.0.4@vrte-ci-prj10/stable"
