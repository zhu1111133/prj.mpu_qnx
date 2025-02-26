# Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
SETTINGS = "os", "arch", "compiler"
# generators maintained in base class

OPTIONS = {
    "ARA_VERSION" : ["ar-21-11"],
    "LOGGER_TYPE" : ["ARALOG", "PRINTF", "SLOGGER", "LOG_STD_OUT_STREAM"],  # based on deliverables/src/CMakeLists.txt
    "EXM_BUILD_SCOPE" : ["executionclient", "daemon", "stateclient", "processstateclient", "ALL"],  # based on deliverables/src/CMakeLists.txt
    "CONFIG_TYPE" : ["ECUCFG", "MANUAL", "FLATBUFFER"] # based on deliverables/src/CMakeLists.txt
}

# Conan channel
CONAN_USER = "vrte-ci"

# Vrte base logic
PYTHON_REQUIRES = f"vrte-conan-base/1.2.0@{CONAN_USER}/tools"
PYTHON_REQUIRES_EXTEND = "vrte-conan-base.VRTEBase"

REVISION = "auto"
AUTHOR = "EXM"
LICENSE = "proprietary"
URL = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-ExecutionManagement/_git/exm-aap-execution-manager"


# Define global variables for dependencies
# For details of the build order, see the following URL:
# https://dev.azure.com/bosch-denso-common/VRTE-Configuration/_wiki/wikis/VRTE-Configuration.wiki/8165/daily-update

## Build order level 1
core_types                  = "core-types/1.4.6@vrte-ci-prj4/testing"
safe_json_parser            = "safe-json-parser-lib/2.2.6@vrte-ci-prj4/testing"

## Build order level 2
flatcfg_lib                 = f"flatcfg-lib/4.0.4@vrte-ci-prj4/testing"
ucms_ipc                     = f"ucms-ipc/1.2.0@vrte-ci-prj4/stable"

# The ExecutionClient library should not be used by the EXM multi-package repository. The local code should be used instead.
# exm_executionclient_lib     = f"exm-executionclient-lib/[^4.0.0]@{CONAN_USER}/stable"

## Build order level 3
log_cfg_adaptor             = "log-ecucfg-adaptor/3.0.6@vrte-ci-prj4/testing"

## Build order level 4
log_framework_if            = "log-framework-if/4.0.9-rc.1@vrte-ci-prj4/testing"
log_dlt_daemon              = "log-dlt-daemon/4.0.8-rc.1@vrte-ci-prj4/testing"

## Build order level 5
#log_framework_if            = f"log-framework-if/[^4.0.0]@{CONAN_USER}/stable"

## Build order level 6
# The StateClient library should not be used by the EXM multi-package repository. The local code should be used instead.
# exm_stateclient_lib         = f"exm-stateclient-lib/[^4.0.0]@{CONAN_USER}/stable"


# Build requires
googletest_vrte         = f"googletest-vrte/1.12.3@vrte-ci-prj4/testing"
flatbuffers             = f"flatbuffers/4.0.3@vrte-ci-prj4/testing"

# probably not needed
#ecu_configuration       = f"ecucfg-configuration/[^2.0.0]@vrte-ci-prj2/stable"
