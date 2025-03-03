import os

from conans import ConanFile, tools


class WolfsslConan(ConanFile):
    name = "wolfssl"
    description = "wolfssl for the AUTOSAR Adaptive Platform"
    license = "scancode-proprietary-license"
    revision = "auto"
    author = "VRTESecurityTeam"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Security/_git/sec-vrte-wolfsslscripts"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = "vrte-conan-base/1.2.0@vrte-ci/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {"safety": [True, False]}
    default_options = {"safety": False}

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def package(self):
        self.copy("*", src="_bin", symlinks=True)
        self.copy(
            pattern=f"deployment-ruleset-{self.name}.yaml",
            dst="integration",
            src="integration",
            keep_path=False,
        )

    def build(self):
        self.run("rm -rf wolfssl")
        git = tools.Git(folder="wolfssl")

        def get_org():
            if os.environ.get("SYSTEM_COLLECTIONURI"):
                return (
                    os.environ.get("SYSTEM_COLLECTIONURI")
                    .replace("https://dev.azure.com/", "")
                    .replace("/", "")
                )
            return "bosch-denso-common"

        user = (
            f"{get_org()}:{os.environ.get('AZURE_DEVOPS_EXT_PAT')}"
            if os.environ.get("SYSTEM_COLLECTIONURI")
            else get_org()
        )

        git.clone(
            f"https://{user}@dev.azure.com/{get_org()}/VRTE-Security/_git/sec-vrte-wolfssl-commercial_bdc-sync",
            "v5.7.2",
            shallow=True,
        )

        self.run("chmod +x ./do_build.sh")
        target_os = (
            "qnx"
            if self.settings.os == "Neutrino"
            else "linux"
            if self.settings.os == "Linux"
            else "Not supported"
        )
        target_arch = (
            "x86_64"
            if self.settings.arch == "x86_64"
            else "aarch64"
            if self.settings.arch == "armv8"
            else "Not supported"
        )
        self.run(["./do_build.sh", target_os, target_arch])

    def package_info(self):
        super().package_info()
        self.cpp_info.includedirs = ["include"]  # Ordered list of include paths
        self.cpp_info.libdirs = ["lib"]

    def export(self):
        self.copy("spdx/wolfssl.spdx.yaml")
