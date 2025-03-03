# ============================================================================
#  C O P Y R I G H T
# ----------------------------------------------------------------------------
#  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# ============================================================================

from conans import ConanFile, tools

CONAN_USER = "vrte-ci"

class LogDltLibConan(ConanFile):
    name = "log-dlt-lib"
    description = "DLT/LT library containing user APIs"
    license = "MPL-2.0: Mozilla Public License version 2"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-DevelopmentSupport/_git/dev-aap-dlt"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = f"vrte-conan-base/1.2.0@{CONAN_USER}/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {}
    default_options = {}

    def build_requirements(self):
        self.build_requires(
            "googletest-vrte/1.12.3@vrte-ci-prj4/testing", force_host_context=True)

    def build(self):
        super().build(definitions={
            "DLT_IPC": "FIFO",
            "WITH_ARA_EXEC_REPORT": "OFF",
            "WITH_BOSCH_CFG": "OFF",
            "WITH_DLT_CONSOLE": "OFF",
            "WITH_DLT_DAEMON": "OFF",
            "WITH_DLT_LIB": "ON",
            "WITH_DLT_PKGCONFIG": "ON",
            "WITH_DLT_UNIT_TESTS": "OFF",
        })

    def package(self):
        self.copy("*", src=self._bin_dir,
                  excludes=('**/lib/*', '**/include/*'))
        self.copy("dlt_user_shared_cfg.h", dst="include/dlt", src=("src/shared"))
        self.copy("dlt_user_shared.h", dst="include/dlt", src=("src/shared"))
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml",
                  dst="integration", src="integration", keep_path=False)

    def source(self):
        git = tools.Git()
        git.clone(self.url)
