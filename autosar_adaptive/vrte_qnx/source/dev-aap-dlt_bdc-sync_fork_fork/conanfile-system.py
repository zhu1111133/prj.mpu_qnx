# ============================================================================
#  C O P Y R I G H T
# ----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# ============================================================================

from conans import ConanFile, tools

CONAN_USER = "vrte-ci"

class LogDltSystemConan(ConanFile):
    name = "log-dlt-system"
    description = "Linux syslog to DLT Adaptor module from COVESA DLT"
    license = "MPL-2.0"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-DevelopmentSupport/_git/dev-aap-dlt"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = f"vrte-conan-base/1.8.1@{CONAN_USER}/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {
        "safety": [True, False]
    }

    default_options = {
        "safety": False
    }

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def build(self):
        super().build(definitions={
            "DLT_IPC": "FIFO",
            "WITH_ARA_EXEC_REPORT": "OFF",
            "WITH_BOSCH_CFG": "OFF",
            "WITH_DLT_CONSOLE": "OFF",
            "WITH_DLT_DAEMON": "OFF",
            "WITH_DLT_DISABLE_MACRO": "OFF",
            "WITH_DLT_LIB": "ON",
            "WITH_DLT_PKGCONFIG": "OFF",
            "WITH_DLT_SYSTEM": "ON",
            "WITH_DLT_UNIT_TESTS": "OFF",
            "WITH_SYSTEMD_JOURNAL": "ON",
        })

    def package(self):
        self.copy("*", src=self._bin_dir, excludes=('lib', 'include'))
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml",
                  dst="integration", src="integration", keep_path=False)

    def export(self):
        self.copy("spdx/dlt-daemon.spdx.yaml")

    def source(self):
        git = tools.Git()
        git.clone(self.url)
