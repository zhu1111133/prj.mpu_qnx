# Module containing constants that are common for all Conan packages related to a single sw package.
# All related packages shall use the same settings and options so that the same variant data can
# be used for resolving the right variant of the package.
import os
import sys

from typing import List, Dict
from conans import ConanFile
import conanfile_phm_constants

class PhmBaseConan(ConanFile):
    description = "Central recipe file that includes dependencies for all PHM packages"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management"
    revision = "auto"
    author = "VRTESafetyTeam"
    # Have to mention the file here otherwise the conanfile_constants cannot be imported properly
    # in case the package is downloaded from a remote to the local cache
    exports = "conanfile_phm_constants.py","conanfile_phm_base.py"

    settings = "os", "arch", "compiler"

    python_requires = f"vrte-conan-base/2.0.0@{conanfile_phm_constants.CONAN_USER}/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {
        "ARA_VERSION" : ["ar-21-11"],
        "safety": [True, False]
        }

    default_options = {
        "ARA_VERSION" : "ar-21-11",
        "safety": False
        }

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    package_version = conanfile_phm_constants.package_version
    daemon_requirements = conanfile_phm_constants.daemon_requirements
    lib_requirements = conanfile_phm_constants.lib_requirements
    recovery_lib_requirements = conanfile_phm_constants.recovery_lib_requirements
    unittest_requirements = conanfile_phm_constants.unittest_requirements
    comptest_requirements = conanfile_phm_constants.comptest_requirements
    binarytest_requirements = conanfile_phm_constants.binarytest_requirements
    sw_build_requirements = conanfile_phm_constants.sw_build_requirements
    build_ut_test_requirements = conanfile_phm_constants.build_ut_test_requirements
    build_ct_bt_test_requirements = conanfile_phm_constants.build_ct_bt_test_requirements
