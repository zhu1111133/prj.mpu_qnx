# ============================================================================
#  C O P Y R I G H T
# ----------------------------------------------------------------------------
#  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# ============================================================================

from os import environ
from conans import ConanFile


class TsyncPtpLibConan(ConanFile):
    name = "tsync-ptp-lib"
    description = "Adaptor Library, bridging the shared timebases with the lower-layer PTPD module."
    license = "Proprietary"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-TimeManagement/_git/tsync-ptp-lib"
    revision = "auto"
    author = "FUN"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = "vrte-conan-base/1.2.0@vrte-ci/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {}

    default_options = {}

    def build_requirements(self):
        self.build_requires(
            "googletest-vrte/1.12.3@vrte-ci-prj4/testing", force_host_context=True)

    def build(self):
        super().build({
            "TSYNC_ENABLE_PTP_DEMO": environ.get('TSYNC_ENABLE_PTP_DEMO', default="OFF"),
            "DO_COVERAGE": environ.get('DO_COVERAGE', default="ON"),
            "TREAT_WARNINGS_AS_ERRORS": environ.get('TREAT_WARNINGS_AS_ERRORS', default="ON"),
        }
        )

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml",
                  dst="integration", src="integration", keep_path=False)
