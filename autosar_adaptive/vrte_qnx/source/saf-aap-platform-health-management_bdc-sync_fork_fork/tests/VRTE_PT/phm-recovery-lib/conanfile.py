
import os
import shutil
import sys

from pathlib import Path
from conans import ConanFile
from junit_xml import TestSuite, TestCase

file_path = Path(os.path.realpath(__file__))
repo_root = str(file_path.parent.parent.parent.parent)
sys.path.append(repo_root)
from conanfile_phm_constants import package_version

class SafAapPlatformHealthManagementLibTestConan(ConanFile):
    CONAN_USER = "vrte-ci"

    name = "phm-recovery-lib-test_PT"
    description = "Test PHM libraries"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management"
    revision = "auto"
    author = "VRTESafetyTeam"

    settings = "os", "arch", "compiler"

    python_requires = f"vrte-conan-base/2.0.0@{CONAN_USER}/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    def build_requirements(self):
        self.build_requires(package_version["googletest-vrte"], force_host_context=True)

    def test(self):
        test_report_path = f"{repo_root}/data/phm-recovery-lib-test_PT.xml"
        print(f"Writing build test result: {test_report_path}")
        test_cases = [TestCase('Build test', 'phm-recovery-lib-test_PT')]
        test_suite = TestSuite("phm-recovery-lib-test_PT", test_cases)
        with open(f"{test_report_path}", 'w') as test_report:
            TestSuite.to_file(test_report, [test_suite], prettyprint=False)

    def build(self):
        # Workaround for vrte-conan-base file
        # variant-options and conanbuildinfo.cmake are expected in the same directory as the entry CMakeLists.txt
        files = ["variant-options.cmake", "conanbuildinfo.cmake"]
        for file in files:
            src = file_path.parent.joinpath("_build", file)
            dst = file_path.parent.joinpath(file)
            shutil.copy(src, dst)
            
        super().build()
