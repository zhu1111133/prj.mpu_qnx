""" swe test framework setup """
# precondition: primary packages are build with conan
# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

from config import conan_runtime_dependencies
from asyncio.log import logger
from pathlib import Path
from asyncio.log import logging
from pytatoo.variants import Variants
from config import ct_config
from pytatoo import FsLocal, SetupComponentTest, TargetImageBuilder

LOGGER: logging.Logger = logging.getLogger(__name__)

# libraries which shall be ignored
LIBS_TO_REMOVE = [
    "lib_to_remove.so",
]
CONAN_RUNTIME_DEPENDENCIES = conan_runtime_dependencies


class cryptoSetupComponentTests(SetupComponentTest):
    def assemble_test_image_fs_extra_directory(
        self, test_config, variants, test_image_fs_extra_directory
    ):
        # dont know the purpose of this startup script!
        startup_test_sh_source = (
            test_config.PRJDIR
            / "tests"
            / "SweTestFramework"
            / variants.variant_data.domain
            / "startup_test.sh"
        )
        FsLocal.copy(
            startup_test_sh_source, test_image_fs_extra_directory / "share" / "etc"
        )

        assert isinstance(test_config, ct_config)
        for source_path, target_path in test_config.files_for_image_assembly.items():
            FsLocal.copy(source_path, target_path)

    def execute(self):
        test_config = None
        test_config = ct_config()

        # read variant data
        variants: Variants = Variants()
        variants.load_from_profiles_path(
            Path(self.arguments.get_argument("profiles_path")),
            variant=self.arguments.get_argument("variant"),
            domain=self.arguments.get_argument("domain"),
        )

        FsLocal.create_directory(test_config.OUTDIR, True)

        # create folder containing extra files that shall be stored on the target
        test_image_fs_extra_directory: Path = test_config.FSEDIR

        # construct target test image object
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=Path(test_config.OUTDIR / "_image"),
            filesystem_extra_directory=test_image_fs_extra_directory,
            additional_packages=test_config.conan_runtime_dependencies,
            tool_base_directory=Path(test_config.OUTDIR / "_tools"),
        )

        if self.arguments.get_argument("command") in ["all", "install"]:
            # Use pytatoo to install tooling, i.e. run conan install command.
            LOGGER.info("Install tooling")
            target_image_builder.install()

        if self.arguments.get_argument("command") in ["all", "image", "image+assembly"]:
            # Build the target test image. Everything which needs to
            # be on the qemu target image has to be copied to the
            # test_image_fs_extra_directory after that target_image_builder.create()
            # can be called.
            logger.info("build target test image")
            self.assemble_test_image_fs_extra_directory(
                test_config, variants, test_image_fs_extra_directory
            )
            target_image_builder.create()

        if self.arguments.get_argument("command") in [
            "all",
            "assembly",
            "image+assembly",
        ]:
            # Assemble all artifacts needed for the test execution in SHRDIR folder.
            # The SHRDIR folder can be mounted in the bt docker-image for
            # manual execution of tests.
            logger.info("assemble test artifacts")

            FsLocal.create_directory(test_config.SHRDIR)

            # store variant data for later use in swe_run.py
            variants.store(test_config.SHRDIR)

            # extract the images produced by JSPL to SHRDIR
            target_image_builder.copy_target_image_files(test_config.SHRDIR)

            ##########################################
            # Alternative 1: Pytest (without fixtures)
            # Simpler approach
            ##########################################
            # qemu_config.json for QEMU startup
            # pytest test files
            for source_path, target_path in test_config.files_for_script_prep.items():
                FsLocal.copy(source_path, target_path)

            # target info not used here, added for demo purposes
            target_info = variants.variant_data.target_info
            logger.info(
                "os: %s v%s",
                target_info.operating_system.name,
                target_info.operating_system.version,
            )
            logger.info("architecture: %s", target_info.architecture)


if __name__ == "__main__":
    cryptoSetupComponentTests().ara_dev_execute()
