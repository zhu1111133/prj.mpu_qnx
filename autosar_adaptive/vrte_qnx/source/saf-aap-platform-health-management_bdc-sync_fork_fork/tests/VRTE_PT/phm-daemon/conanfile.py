
import os
import shutil
import sys

from pathlib import Path
from conans import ConanFile

file_path = Path(os.path.realpath(__file__))
repo_root = str(file_path.parent.parent.parent.parent)
sys.path.append(repo_root)

class SafAapPlatformHealthManagementDaemonTestConan(ConanFile):
    CONAN_USER = "vrte-ci"

    name = "phm-daemon-test_PT"
    description = "Test PHM Daemon package"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management"
    revision = "auto"
    author = "VRTESafetyTeam"

    settings = "os", "arch", "compiler"

    python_requires = f"vrte-conan-base/2.0.0@{CONAN_USER}/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    def test(self):
        # The test is successful if building succeeds
        pass

    def build(self):
        # Workaround for vrte-conan-base file
        # variant-options and conanbuildinfo.cmake are expected in the same directory as the entry CMakeLists.txt
        files = ["variant-options.cmake", "conanbuildinfo.cmake"]
        for file in files:
            src = file_path.parent.joinpath("_build", file)
            dst = file_path.parent.joinpath(file)
            shutil.copy(src, dst)

        super().build()
