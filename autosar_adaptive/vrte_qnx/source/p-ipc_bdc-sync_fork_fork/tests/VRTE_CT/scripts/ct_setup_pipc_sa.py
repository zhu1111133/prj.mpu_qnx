""" Component test setup """
# precondition: primary packages are build with conan
# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH and ETAS GmbH, 2023. All rights reserved.                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

import argparse
import logging
import sys
import os
from pathlib import Path
from typing import List

from pytatoo.target.target_image_builder import TargetImageBuilder
from pytatoo.fs.fs_local import FsLocal
from pytatoo.util import Util
from pytatoo.variants import Variants
from pytatoo import SetupComponentTest

sys.path.append(str(Path(__file__).resolve().parent.parent.parent.parent))
from conanfile_base_pipc import PipcBase  # NOQA


logging.basicConfig(level=logging.DEBUG)
LOGGER: logging.Logger = logging.getLogger(__name__)


# list all conan runtime dependencies needed on the target
conan_runtime_dependencies: List[str] = PipcBase.comptest_runtime_dependencies_pipc_sa


class PipcSetupComponentTests(SetupComponentTest):

    def assemble_test_image_fs_extra_directory(
        self, variants: Variants, test_image_fs_extra_directory: Path
    ):
        """
        Copy all necessary test artifacts to the 'test_image_fs_extra_directory'.
        This includes but is not limited to scripts, binaries, libraries, keystores and so forth.
        """

        cwd = self.paths.cwd

        # copy libs
        FsLocal.copy(
            cwd / "_bin" / "lib", test_image_fs_extra_directory /
            "lib", ["libpipc.so"]
        )

        # copy scripts
        FsLocal.copy(
            cwd
            / "tests"
            / "common"
            / "pytatoo"
            / variants.variant_data.domain,
            test_image_fs_extra_directory / "etc",
            ["startup_test.sh", "shell_settings.sh"],
        )

        # copy test binaries
        FsLocal.copy(
            cwd / "_bin" / "tests" / "VRTE_CT", test_image_fs_extra_directory / "tests"
        )

        # copy daemon binary (i.e. pipcd)
        FsLocal.copy(
            cwd / "_bin" / "pipc" / "bin",
            test_image_fs_extra_directory,
        )

    def execute(self):
        """
        Overload of base execute() with necessary steps.
        """
        cwd = self.paths.cwd

        args: argparse.Namespace = Util.parse_arguments_setup()
        # read variant data
        variants: Variants = Variants()
        variants.load_from_profiles_path(
            profiles_path=cwd.joinpath(args.profiles_path),
            variant=args.variant,
            domain=args.domain,
        )

        # create folder containing extra files that shall be stored on the target
        test_image_fs_extra_directory: Path = cwd / "_ct_fs_extra"
        FsLocal.create_directory(test_image_fs_extra_directory)

        # construct target test image object
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=cwd / "_ct_image",
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=conan_runtime_dependencies,
            tool_base_directory=cwd / "_ct_tools",
        )

        if args.command in ["all", "install"]:
            # install tooling
            LOGGER.info("install tooling")
            target_image_builder.install()

        if args.command in ["all", "image", "image+assembly"]:
            # Build the target test image. Everything which needs to
            # be on the qemu target image has to be copied to the
            # test_image_fs_extra_directory after that target_image_builder.create()
            # can be called.
            LOGGER.info("build target test image")
            self.assemble_test_image_fs_extra_directory(
                variants, test_image_fs_extra_directory)
            target_image_builder.create()

        if args.command in ["all", "assembly", "image+assembly"]:
            # Assemble all artifacts needed for the test execution in test_dir folder.
            # The test_dir folder can be mounted in the bt docker-image for
            # manual execution of tests.
            LOGGER.info("assemble test artifacts")

            test_dir = cwd / "_ct"
            FsLocal.create_directory(test_dir)

            # store variant data for later use
            variants.store(test_dir)

            # extract the images produced by JSPL to bt_dir
            target_image_builder.copy_target_image_files(test_dir)

            # copy qemu_config.json and pytest test file
            FsLocal.copy(
                cwd / "tests" / "VRTE_CT" / "scripts",
                test_dir,
                ["qemu_config_FS1.json", "test_CTs.py"],
            )

            # copy  pytest fixtures
            FsLocal.copy(cwd / "tests", test_dir, ["conftest.py"])


if __name__ == "__main__":
    PipcSetupComponentTests().ara_dev_execute()
