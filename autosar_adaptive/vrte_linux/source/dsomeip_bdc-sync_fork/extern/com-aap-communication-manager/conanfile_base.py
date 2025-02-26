# Module containing constants that are common for all Conan packages related to a single sw package.
# All related packages shall use the same settings and options so that the same variant data can
# be used for resolving the right variant of the package.

from typing import List, Dict
from conans import CMake, ConanFile, tools # pylint: disable=import-error
import os
import shutil

CONAN_USER="vrte-ci"







class ComCommunicationManagerBase(ConanFile):
    license = "Dummy"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/com-aap-communication-manager"

    

    # Have to mention the file here otherwise the conanfile_constants cannot be imported properly
    # in case the package is downloaded from a remote to the local cache
    exports = "conanfile_base.py"

    settings = "os", "arch", "compiler"
    

    # Add vrte base logic
    python_requires = f"vrte-conan-base/1.2.0@{CONAN_USER}/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"


    options = {
        "COM_ENABLE_COVERAGE_CTC": ["ON", "OFF"],
        "ARA_VERSION" : ["ar-20-11", "ar-21-11"],
        "COM_USE_CUSTOM_DSL": ["ON", "OFF"],
        "COM_USE_CUSTOM_FTLS": ["ON", "OFF"]  #Needs to be set to OFF manually for external releases at end of PI (SemVer cannotdistinguish between "internal" and "external" releases).
        }

    default_options = {
        "COM_ENABLE_COVERAGE_CTC": "ON",
        "ARA_VERSION" : "ar-21-11",
        "COM_USE_CUSTOM_DSL": "ON",
        "COM_USE_CUSTOM_FTLS": "ON"
    }

    package_version: Dict[str, str] = {
        "core-types" : "core-types/1.4.6@vrte-ci-prj4/stable", 
        "log-framework-if": "log-framework-if/4.0.9-rc.1@vrte-ci-prj4/prerelease",
        "com-someip": "com-someip/7.3.0-rc.1@vrte-ci-prj4/prerelease",
        "exm-executionclient-lib" : "exm-executionclient-lib/5.0.11-rc.1@vrte-ci-prj4/prerelease",
        "secoc-lib": "secoc-lib/5.1.0-rc.1@vrte-ci-prj4/prerelease",
        "flatcfg-lib" : "flatcfg-lib/4.0.4@vrte-ci-prj4/stable",
 
        # Build requires
        "googletest-vrte" : "googletest-vrte/1.11.1@vrte-ci-prj4/baselines",
        "flatbuffers" : "flatbuffers/4.0.3@vrte-ci-prj4/stable"
    }

    dev_requirements: List[str] = [
        package_version["core-types"],
        package_version["log-framework-if"],
        package_version["com-someip"],
        package_version["exm-executionclient-lib"],
        package_version["flatcfg-lib"]
    ]

    unittest_requirements: List[str] = [
        package_version["core-types"],
        package_version["log-framework-if"],
        package_version["com-someip"]
    ]

    utsetup_requirements: List[str] = [
        package_version["log-framework-if"],
        package_version["flatcfg-lib"]
    ]
    
    comptest_requirements: List[str] = [
        package_version["core-types"],
        package_version["log-framework-if"],
        package_version["com-someip"],
        package_version["exm-executionclient-lib"],
        package_version["flatcfg-lib"],
        package_version["secoc-lib"]
    ]

    binarytest_requirements: List[str] =[
        package_version["core-types"],
        package_version["log-framework-if"],
        package_version["com-someip"],
        package_version["exm-executionclient-lib"],
        package_version["flatcfg-lib"],
        package_version["secoc-lib"]
    ]

    runtime_requirements:List[str] =[
        package_version["core-types"],
        package_version["log-framework-if"],
        package_version["com-someip"],
        package_version["exm-executionclient-lib"],
        package_version["flatcfg-lib"],
        package_version["secoc-lib"]
    ]

    
    commonbt_requirements:List[str]=[
        package_version["core-types"],
        package_version["log-framework-if"],
        package_version["com-someip"],
        package_version["exm-executionclient-lib"],
        package_version["flatcfg-lib"]
    ]

    conan_requirements:List[str]=[
        package_version["core-types"],
        package_version["log-framework-if"],
        package_version["com-someip"],
        package_version["exm-executionclient-lib"],
        package_version["secoc-lib"],
        package_version["flatcfg-lib"]
    ]

    def build_requirements(self):
        self.build_requires(self.package_version["googletest-vrte"], force_host_context=True)
        self.build_requires(self.package_version["flatbuffers"], force_host_context=True)
